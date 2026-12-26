// src/f4staging/f4blk_1401f0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "NiTransform.h"
#include "hkPlanarPrelude.h"

// @f4 0x1401fe310
namespace f4m_1401fe310 {
// addr: 0x1401fe310
// src: reasoned from the shipped code layout

// The low half of refAndLock is the reference count, the high half a lock count.
struct RefCountFields_1401fe310 {
    uint16_t refCount;
    uint16_t lockCount;
};

// A reference-counted engine object.  Slot 3 of its vtable destroys it.
class RefObject_1401fe310 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void DeleteThis();

    union {
        long refAndLock;
        RefCountFields_1401fe310 counts;
    };
};

// One workshop entry: 128 bytes with a reference-counted object at 0x50.
struct WorkshopEntry_1401fe310 {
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
    RefObject_1401fe310* object;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};

struct WorkshopEntryArray_1401fe310 {
    WorkshopEntry_1401fe310* data;
    int32_t count;
};

// Remove the entry at the given index, releasing its object and moving the last
// entry into the hole.  src: PC_PDB_2019 0x1401fe310
int FUN_1401fe310(WorkshopEntryArray_1401fe310** capture, int removeIndex)
{
    WorkshopEntryArray_1401fe310* array = *capture;
    int index = removeIndex;
    WorkshopEntry_1401fe310* entry = &array->data[index];
    RefObject_1401fe310* object = entry->object;
    if (object != 0 && object->counts.lockCount != 0) {
        for (;;) {
            uint32_t old = (uint32_t)object->refAndLock;
            uint32_t next = (old & 0xffff0000u) | ((old - 1) & 0xffffu);
            if (_InterlockedCompareExchange(&object->refAndLock, (long)next, (long)old) == (long)old) {
                if ((next & 0xffffu) == 0)
                    object->DeleteThis();
                break;
            }
        }
    }
    entry->object = 0;
    if (--array->count != index) {
        const uint64_t* src = reinterpret_cast<const uint64_t*>(&array->data[array->count]);
        uint64_t* dst = reinterpret_cast<uint64_t*>(&array->data[index]);
        for (int n = 0; n < 16; ++n)
            dst[n] = src[n];
    }
    return 1;
}
}   // namespace f4m_1401fe310

// @f4 0x1401fe920
namespace f4m_1401fe920 {
extern __declspec(align(16)) const float DAT_142c48f50[4];
extern const __m128 DAT_142c48f60;
extern const __m128 DAT_142c49380;
extern const __m128 DAT_142c49390;

struct PackedRotation
{
    __m128 row[3];

    __m128 rotate(__m128 v) const
    {
        // Q14: Broadcast the lanes and weight the basis in XYZ order.
        PackedRotation lanes;
        lanes.row[0] = _mm_shuffle_ps(v, v, 0x0);
        lanes.row[1] = _mm_shuffle_ps(v, v, 0x55);
        lanes.row[2] = _mm_shuffle_ps(v, v, 0xaa);
        PackedRotation weighted;
        weighted.row[0] = _mm_mul_ps(lanes.row[0], row[0]);
        weighted.row[1] = _mm_mul_ps(lanes.row[1], row[1]);
        weighted.row[2] = _mm_mul_ps(lanes.row[2], row[2]);
        return _mm_add_ps(_mm_add_ps(weighted.row[1], weighted.row[0]), weighted.row[2]);
    }
};

struct AffineMatrix
{
    PackedRotation rotation;
    __m128 origin;
};

static inline __m128 Rotate(const NiMatrix3 &rotation, __m128 v)
{
    __m128 y = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[1].m_pt), _mm_shuffle_ps(v, v, 0x55));
    __m128 x = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[0].m_pt), _mm_shuffle_ps(v, v, 0));
    __m128 z = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[2].m_pt), _mm_shuffle_ps(v, v, 0xaa));
    return _mm_add_ps(_mm_add_ps(x, y), z);
}

static inline __m128 InverseRotate(const NiMatrix3 &rotation, __m128 v)
{
    __m128 x = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[0].m_pt), _mm_shuffle_ps(v, v, 0));
    // Q14: Keep the Y product by reference so the inverse translation accumulates X first.
    const __m128 &y = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[1].m_pt), _mm_shuffle_ps(v, v, 0x55));
    __m128 z = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[2].m_pt), _mm_shuffle_ps(v, v, 0xaa));
    return _mm_add_ps(_mm_add_ps(x, y), z);
}

// The last lane of the translation vector holds the uniform scale.
struct TransposePairs
{
    __m128 abLow;
    __m128 abHigh;
    __m128 cdLow;
    __m128 cdHigh;
    __m128 translation;
    static TransposePairs Load(const NiTransform &world)
    {
        TransposePairs pairs;
        const __m128 fourth = _mm_load_ps(DAT_142c48f50);
        __m128 a = _mm_load_ps(world.m_Rotate.m_pEntry[0].m_pt);
        __m128 b = _mm_load_ps(world.m_Rotate.m_pEntry[1].m_pt);
        __m128 c = _mm_load_ps(world.m_Rotate.m_pEntry[2].m_pt);
        pairs.abLow = _mm_shuffle_ps(a, b, 0x44);
        pairs.abHigh = _mm_shuffle_ps(a, b, 0xee);
        pairs.cdLow = _mm_shuffle_ps(c, fourth, 0x44);
        pairs.translation = _mm_load_ps(&world.m_Translate.x);
        pairs.cdHigh = _mm_shuffle_ps(c, fourth, 0xee);
        return pairs;
    }
};

static inline void InvertTransform(NiTransform &dest, const TransposePairs &pairs)
{
    NiMatrix3 &rotation = dest.m_Rotate;
    __m128 negative = _mm_sub_ps(_mm_setzero_ps(), pairs.translation);
    _mm_store_ps(rotation.m_pEntry[0].m_pt, _mm_shuffle_ps(pairs.abLow, pairs.cdLow, 0x88));
    _mm_store_ps(rotation.m_pEntry[1].m_pt, _mm_shuffle_ps(pairs.abLow, pairs.cdLow, 0xdd));
    _mm_store_ps(rotation.m_pEntry[2].m_pt, _mm_shuffle_ps(pairs.abHigh, pairs.cdHigh, 0x88));
    __m128 reciprocal = _mm_div_ps(DAT_142c48f60, _mm_shuffle_ps(pairs.translation, pairs.translation, 0xff));
    __m128 offset = InverseRotate(rotation, negative);
    offset = _mm_mul_ps(offset, reciprocal);
    // Exchange x and w to insert the inverse scale in the low lane.
    offset = _mm_shuffle_ps(offset, offset, 0x27);
    offset = _mm_move_ss(offset, reciprocal);
    _mm_store_ps(&dest.m_Translate.x, _mm_shuffle_ps(offset, offset, 0x27));
}

static inline PackedRotation loadRotation(const NiTransform &src)
{
    PackedRotation value;
    value.row[0] = _mm_load_ps(src.m_Rotate.m_pEntry[0].m_pt);
    value.row[1] = _mm_load_ps(src.m_Rotate.m_pEntry[1].m_pt);
    value.row[2] = _mm_load_ps(src.m_Rotate.m_pEntry[2].m_pt);
    return value;
}

static inline void storeTransform(NiTransform &dest, const AffineMatrix &src)
{
    _mm_store_ps(dest.m_Rotate.m_pEntry[0].m_pt, src.rotation.row[0]);
    _mm_store_ps(dest.m_Rotate.m_pEntry[1].m_pt, src.rotation.row[1]);
    _mm_store_ps(dest.m_Rotate.m_pEntry[2].m_pt, src.rotation.row[2]);
    _mm_store_ps(&dest.m_Translate.x, src.origin);
}

static inline void Compose(NiTransform &result, const NiTransform &left, const NiTransform &right)
{
    AffineMatrix product;
    PackedRotation basis = loadRotation(left);
    PackedRotation input;
    input.row[0] = _mm_load_ps(right.m_Rotate.m_pEntry[0].m_pt);
    input.row[1] = _mm_load_ps(right.m_Rotate.m_pEntry[1].m_pt);
    product.rotation.row[0] = basis.rotate(input.row[0]);
    input.row[2] = _mm_load_ps(right.m_Rotate.m_pEntry[2].m_pt);
    product.rotation.row[1] = basis.rotate(input.row[1]);
    product.rotation.row[2] = basis.rotate(input.row[2]);
    __m128 origin = _mm_load_ps(&left.m_Translate.x);
    __m128 position = _mm_load_ps(&right.m_Translate.x);
    __m128 rotated = Rotate(left.m_Rotate, position);
    __m128 factor = _mm_shuffle_ps(origin, origin, 0xff);
    __m128 translation = _mm_and_ps(origin, DAT_142c49380);
    __m128 w = _mm_and_ps(position, DAT_142c49390);
    __m128 xyz = _mm_and_ps(rotated, DAT_142c49380);
    __m128 composed = _mm_or_ps(w, xyz);
    product.origin = _mm_add_ps(_mm_mul_ps(composed, factor), translation);
    result.m_fScale = 1.0f;
    storeTransform(result, product);
}

extern const __m128 DAT_1458e0a00, DAT_1458e0a10;
class bhkNPCollisionObject
{
  public:
    bool GetTransform(hkTransformf &arTransf) const;
};
class NiAVObject
{
  public:
    char objectNet[0x28];
    NiAVObject *m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

static inline void FromPhysics(NiTransform &dest, const hkTransformf &body)
{
    _mm_store_ps(dest.m_Rotate.m_pEntry[0].m_pt, _mm_and_ps(body.getColumn(0).m_quad, DAT_142c49380));
    _mm_store_ps(dest.m_Rotate.m_pEntry[1].m_pt, _mm_and_ps(body.getColumn(1).m_quad, DAT_142c49380));
    _mm_store_ps(dest.m_Rotate.m_pEntry[2].m_pt, _mm_and_ps(body.getColumn(2).m_quad, DAT_142c49380));
    __m128 scale = _mm_and_ps(_mm_load_ps(&dest.m_Translate.x), DAT_142c49390);
    __m128 pos = _mm_mul_ps(body.getTranslation().m_quad, DAT_1458e0a00);
    _mm_store_ps(&dest.m_Translate.x,
                 _mm_castsi128_ps(_mm_or_si128(_mm_castps_si128(scale), _mm_castps_si128(pos))));
    dest.m_fScale = 1.f;
}

static inline void ToPhysics(hkTransformf &out, const NiTransform &src)
{
    out.getColumn(0).m_quad = _mm_and_ps(_mm_load_ps(src.m_Rotate.m_pEntry[0].m_pt), DAT_142c49380);
    out.getColumn(1).m_quad = _mm_and_ps(_mm_load_ps(src.m_Rotate.m_pEntry[1].m_pt), DAT_142c49380);
    out.getColumn(2).m_quad = _mm_and_ps(_mm_load_ps(src.m_Rotate.m_pEntry[2].m_pt), DAT_142c49380);
    __m128 scaled = _mm_mul_ps(_mm_load_ps(&src.m_Translate.x), DAT_1458e0a10);
    out.getTranslation().m_quad = _mm_castsi128_ps(
        _mm_or_si128(_mm_castps_si128(scaled), _mm_castps_si128(_mm_load_ps(DAT_142c48f50))));
}

// src: PC_PDB_2019 0x1401fe920
void ComputeBodyTransf(NiAVObject *ap3D, const NiTransform &arCurTransf, const bhkNPCollisionObject &arBody,
                       hkTransformf &arBodyTransfOUT)
{
    if (!ap3D)
        return;
    hkTransformf bodyTransf;
    arBody.GetTransform(bodyTransf);
    NiTransform worldTransformCol;
    worldTransformCol.m_fScale = 1.f;
    {
        NiTransform worldTransfInv;
        worldTransfInv.m_fScale = 1.f;
        FromPhysics(worldTransformCol, bodyTransf);
        InvertTransform(worldTransfInv, TransposePairs::Load(ap3D->m_kWorld));
        Compose(worldTransformCol, worldTransfInv, worldTransformCol);
    }
    {
        const NiTransform &collisionOffsetTransf = worldTransformCol;
        NiTransform curColTransf = arCurTransf * collisionOffsetTransf;
        ToPhysics(arBodyTransfOUT, curColTransf);
    }
}
}   // namespace f4m_1401fe920

// @f4 0x1401fec30
namespace f4m_1401fec30 {
struct NiTransform;
struct NiAVObject;
struct hkTransformf;

struct bhkNPCollisionObject  // src: PDB 1.10.155
{
    unsigned char pad0[0x10];
    void* m_pkSceneObject;  // src: PDB 1.10.155
};

struct TESObjectREFR  // src: PDB 1.10.155
{
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void v6() {}
    virtual void v7() {}
    virtual void v8() {}
    virtual void v9() {}
    virtual void v10() {}
    virtual void v11() {}
    virtual void v12() {}
    virtual void v13() {}
    virtual void v14() {}
    virtual void v15() {}
    virtual void v16() {}
    virtual void v17() {}
    virtual void v18() {}
    virtual void v19() {}
    virtual void v20() {}
    virtual void v21() {}
    virtual void v22() {}
    virtual void v23() {}
    virtual void v24() {}
    virtual void v25() {}
    virtual void v26() {}
    virtual void v27() {}
    virtual void v28() {}
    virtual void v29() {}
    virtual void v30() {}
    virtual void v31() {}
    virtual void v32() {}
    virtual void v33() {}
    virtual void v34() {}
    virtual void v35() {}
    virtual void v36() {}
    virtual void v37() {}
    virtual void v38() {}
    virtual void v39() {}
    virtual void v40() {}
    virtual void v41() {}
    virtual void v42() {}
    virtual void v43() {}
    virtual void v44() {}
    virtual void v45() {}
    virtual void v46() {}
    virtual void v47() {}
    virtual void v48() {}
    virtual void v49() {}
    virtual void v50() {}
    virtual void v51() {}
    virtual void v52() {}
    virtual void v53() {}
    virtual void v54() {}
    virtual void v55() {}
    virtual void v56() {}
    virtual void v57() {}
    virtual void v58() {}
    virtual void v59() {}
    virtual void v60() {}
    virtual void v61() {}
    virtual void v62() {}
    virtual void v63() {}
    virtual void v64() {}
    virtual void v65() {}
    virtual void v66() {}
    virtual void v67() {}
    virtual void v68() {}
    virtual void v69() {}
    virtual void v70() {}
    virtual void v71() {}
    virtual void v72() {}
    virtual void v73() {}
    virtual void v74() {}
    virtual void v75() {}
    virtual void v76() {}
    virtual void v77() {}
    virtual void v78() {}
    virtual void v79() {}
    virtual void v80() {}
    virtual void v81() {}
    virtual void v82() {}
    virtual void v83() {}
    virtual void v84() {}
    virtual void v85() {}
    virtual void v86() {}
    virtual void v87() {}
    virtual void v88() {}
    virtual void v89() {}
    virtual void v90() {}
    virtual void v91() {}
    virtual void v92() {}
    virtual void v93() {}
    virtual void v94() {}
    virtual void v95() {}
    virtual void v96() {}
    virtual void v97() {}
    virtual void v98() {}
    virtual void v99() {}
    virtual void v100() {}
    virtual void v101() {}
    virtual void v102() {}
    virtual void v103() {}
    virtual void v104() {}
    virtual void v105() {}
    virtual void v106() {}
    virtual void v107() {}
    virtual void v108() {}
    virtual void v109() {}
    virtual void v110() {}
    virtual void v111() {}
    virtual void v112() {}
    virtual void v113() {}
    virtual void v114() {}
    virtual void v115() {}
    virtual void v116() {}
    virtual void v117() {}
    virtual void v118() {}
    virtual void v119() {}
    virtual void v120() {}
    virtual void v121() {}
    virtual void v122() {}
    virtual void v123() {}
    virtual void v124() {}
    virtual void v125() {}
    virtual void v126() {}
    virtual void v127() {}
    virtual void v128() {}
    virtual void v129() {}
    virtual void v130() {}
    virtual void v131() {}
    virtual void v132() {}
    virtual void v133() {}
    virtual void v134() {}
    virtual void v135() {}
    virtual void v136() {}
    virtual void v137() {}
    virtual void v138() {}
    virtual void v139() {}
    virtual NiAVObject* Get3D() {}  // src: PDB 1.10.155
};

TESObjectREFR* FUN_140408580(void* aSceneObject);  // src: PDB 1.10.155 TESObjectREFR::FindReferenceFor3D
void FUN_1401fe920(NiAVObject* aObj, const NiTransform* aCurTransf,
                   const bhkNPCollisionObject* aBody,
                   hkTransformf* aOut);  // src: PDB 1.10.155

void __fastcall FUN_1401fec30(const NiTransform* arCurTransf,
                              const bhkNPCollisionObject* arBody,
                              hkTransformf* arBodyTransfOUT)  // src: PDB 1.10.155 `anonymous namespace'::ComputeBodyTransf
{
    TESObjectREFR* reference = FUN_140408580(arBody->m_pkSceneObject);
    if (reference != nullptr)
    {
        NiAVObject* body3D = reference->Get3D();
        FUN_1401fe920(body3D, arCurTransf, arBody, arBodyTransfOUT);
    }
}
}   // namespace f4m_1401fec30

// @f4 0x1401fec90
namespace f4m_1401fec90 {
// FUN_ placeholder not needed: real name is in an anonymous namespace.
class BSStringPoolEntry;
extern const char DAT_142c639c8[];
extern const char DAT_142c639c0[];
const char* BSstristr(const char* a, const char* b);

namespace {

// src: PC_PDB_2019 0x1401fec90
bool ConnectPointNamesMatch(const BSFixedString* apParentName, const BSFixedString* apChildName)
{
    if (!apParentName || !apChildName)
        return false;
    const char* parent = apParentName->QString();
    const char* child = apChildName->QString();
    const char* parentDif = BSstristr(parent, DAT_142c639c8);
    const char* childDif = BSstristr(child, DAT_142c639c8);
    if (!parentDif)
        parentDif = BSstristr(parent, DAT_142c639c0);
    if (!childDif)
        childDif = BSstristr(child, DAT_142c639c0);
    if (!parentDif && !childDif)
        return strcmp(parent, child) == 0 ? true : false;
    unsigned int parentLen = parentDif ? (unsigned int)(parentDif - parent) : (unsigned int)strlen(parent);
    unsigned int childLen = childDif ? (unsigned int)(childDif - child) : (unsigned int)strlen(child);
    if (strcmp(parent, child) != 0) {
        int diff = parentDif ? strncmp(parent, child, parentLen) : strncmp(child, parent, childLen);
        if (diff == 0 && parentLen == childLen)
            return true;
    }
    return false;
}

}
}   // namespace f4m_1401fec90
