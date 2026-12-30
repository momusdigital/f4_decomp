// Functions of bshavok/bhkNPCollisionObject in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"
#include <math.h>
#include <xmmintrin.h>
#include "shared/RecordTable.h"
#include "types/NiNode.h"
#include "NiAVObject.h"
#include "types/NiCollisionObject.h"

// @f4 0x141d7e3e0  bshavok/bhkNPCollisionObject.cpp:1202
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern __declspec(align(16)) const float DirectX_g_XMIdentityR3[4];
extern const __m128 DirectX_g_XMOne;

static inline __m128 Rotate(const NiMatrix3 &rotation, __m128 v)
{
    __m128 y = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[1].m_pt), _mm_shuffle_ps(v, v, 0x55));
    __m128 x = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[0].m_pt), _mm_shuffle_ps(v, v, 0));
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
        const __m128 fourth = _mm_load_ps(DirectX_g_XMIdentityR3);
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
    __m128 reciprocal = _mm_div_ps(DirectX_g_XMOne, _mm_shuffle_ps(pairs.translation, pairs.translation, 0xff));
    __m128 offset = Rotate(rotation, negative);
    offset = _mm_mul_ps(offset, reciprocal);
    // Exchange x and w to insert the inverse scale in the low lane.
    offset = _mm_shuffle_ps(offset, offset, 0x27);
    offset = _mm_move_ss(offset, reciprocal);
    _mm_store_ps(&dest.m_Translate.x, _mm_shuffle_ps(offset, offset, 0x27));
}

class bhkNPCollisionObjectBase : public NiCollisionObject
{
  protected:
    // The two flag tests read bits in the low byte of the 16-bit flag field.
    unsigned short m_uFlags;
    bool GetFlagBit(unsigned bit) const
    {
        return ((m_uFlags >> bit) & 1) != 0;
    }
    void SetSceneGraphTransformAndNotify(const NiTransform &arTransf);
};

extern void (*bhkNPCollisionObjectBase_pTransChangeFunc)(bhkNPCollisionObjectBase *, unsigned);
extern bool bhkNPCollisionObjectBase_bAlwaysReportTransform;

static inline void SetRow(NiPoint4 &row, float x, float y, float z, float w)
{
    row.v.x = x;
    row.v.y = y;
    row.v.z = z;
    row.v.w = w;
}
static inline void CopyRow(NiPoint4 &row, const NiPoint4 &src)
{
    SetRow(row, src.v.x, src.v.y, src.v.z, src.v.w);
}
// Copy the pose one row at a time, preserving the destination scale.
static __forceinline void SetPose(NiTransform &dest, const NiTransform &src)
{
    for (int i = 0; i < 3; ++i)
        CopyRow(dest.m_Rotate.m_pEntry[i], src.m_Rotate.m_pEntry[i]);
    dest.m_Translate = src.m_Translate;
}

// src: PC_PDB_2019 0x141d7e3e0
void bhkNPCollisionObjectBase::SetSceneGraphTransformAndNotify(const NiTransform &arTransf)
{
    NiAVObject *object = m_pkSceneObject;
    if (!object)
        return;
    if (GetFlagBit(3))
    {
        NiTransform local;
        // Q14: Capture the parent once before initializing its inverse.
        if (const NiAVObject *parent = object->m_pkParent)
        {
            NiTransform parentInvTransf;
            parentInvTransf.m_fScale = 1.0f;
            InvertTransform(parentInvTransf, TransposePairs::Load(parent->m_kWorld));
            SetPose(local, parentInvTransf * arTransf);
        }
        else
        {
            SetPose(local, arTransf);
        }
        SetPose(object->m_kLocal, local);
    }
    unsigned changes = 0;
    // Report translation and rotation independently unless every change is requested.
    if (bhkNPCollisionObjectBase_bAlwaysReportTransform)
    {
        changes = 3;
    }
    else
    {
        const float epsilon = 0.01f;
        if (!object->m_kWorld.m_Rotate.CloseEnough(arTransf.m_Rotate, epsilon))
            changes |= 2;
        const NiPoint3 &current = object->m_kWorld.m_Translate;
        const NiPoint3 &next = arTransf.m_Translate;
        if (fabsf(current.x - next.x) >= epsilon || fabsf(current.y - next.y) >= epsilon ||
            fabsf(current.z - next.z) >= epsilon)
            changes |= 1;
    }
    if (changes)
    {
        SetPose(object->m_kWorld, arTransf);
        if (GetFlagBit(2) && bhkNPCollisionObjectBase_pTransChangeFunc)
            bhkNPCollisionObjectBase_pTransChangeFunc(this, changes);
    }
}
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x141d805c0  bshavok/bhkNPCollisionObject.cpp:953
// The entry selected by the owner's current cursor carries the index of a record.
struct hknpBodyCinfo {
    uint32_t unused0;
    uint32_t unused1;
    uint32_t m_reservedBodyId;
    uint32_t m_motionId;
    uint8_t remainder[0x50];
};

// Records hold a value used as the divisor.
struct hknpMotionCinfo {
    float unused;
    float m_inverseMass;
    uint8_t remainder[0x68];
};


struct bhkNPCollisionObject {
    uint8_t padding[0x20];
    RecordTable* spSystem;
    uint32_t uiSystemBodyIdx;
    float GetMassFromSystemData();
};

extern "C" {
hknpBodyCinfo* bhkPhysicsSystem_GetBodyCinfo(RecordTable* table, uint32_t index);
hknpMotionCinfo* bhkPhysicsSystem_GetMotionCinfo(RecordTable* table, uint32_t index);

// Returns the reciprocal of the selected record's value, or zero when the
// cursor, the record or the value is not usable.
float bhkNPCollisionObject::GetMassFromSystemData()
{
    float result = 0.0f;
    uint32_t cursor = uiSystemBodyIdx;
    hknpBodyCinfo* entry = bhkPhysicsSystem_GetBodyCinfo(spSystem, cursor);
    uint32_t recordIndex = entry->m_motionId;
    if (recordIndex != 0x7fffffffu) {
        hknpMotionCinfo* record = bhkPhysicsSystem_GetMotionCinfo(spSystem, recordIndex);
        if (record->m_inverseMass > 0.0f) {
            record = bhkPhysicsSystem_GetMotionCinfo(spSystem, entry->m_motionId);
            result = 1.0f / record->m_inverseMass;
        }
    }
    return result;
}
}
