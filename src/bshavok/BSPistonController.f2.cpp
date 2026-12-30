// Functions of bshavok/BSPistonController in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include <xmmintrin.h>
#include "NiTransform.h"
#include "BSFixedString.h"
#include "types/NiUpdateData.h"

// @f4 0x141dce550  bshavok/BSPistonController.cpp:54
namespace ns_BSPistonController_ctor_NiAVObject {
struct NiPoint4 {
  float x, y, z, w;
  void Set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
  NiPoint4 &operator=(const NiPoint4 &rhs) {
    Set(rhs.x, rhs.y, rhs.z, rhs.w);
    return *this;
  }
};
struct __declspec(align(16)) NiMatrix3 {
  NiPoint4 entry[3];
};
struct NiTransform {
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
};

extern const NiTransform NiTransform_IDENTITY;

struct NiNode;
struct NiAVObject {
  virtual ~NiAVObject();
  virtual void DeleteThis();
  virtual const void *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual const NiNode *IsNode() const;
  char objectData[0x20];
  NiNode *parent;
  NiTransform local;
};
struct NiNode : NiAVObject {
  char worldAndBounds[0x128 - 0x70];
  NiAVObject **children;
};

struct PistonDispatch;
extern const PistonDispatch BSPistonController_vftable;
struct NiCollisionObject {
  const PistonDispatch *dispatch;
  unsigned refCount;
  NiAVObject *attachedObject;
  void NiCollisionObject_ctor_NiAVObject(NiAVObject *object);
};
struct PistonTarget;
struct PistonContext;

// src: RTTI for BSPistonController and the NiCollisionObject constructor
struct BSPistonController : NiCollisionObject {
  PistonTarget *target;
  PistonContext *context;
  float firstLength, secondLength;
  bool hasLengths;

  BSPistonController(NiAVObject *object, PistonTarget *target,
                     PistonContext *context);
};

BSPistonController::BSPistonController(NiAVObject *apPiston, PistonTarget *apTargetAV,
                                       PistonContext *arTargetCP) {
  NiCollisionObject_ctor_NiAVObject(apPiston);
  dispatch = &BSPistonController_vftable;
  this->target = apTargetAV;
  this->context = arTargetCP;
  firstLength = secondLength = 0.0f;
  hasLengths = false;
  if (!apPiston)
    return;
  NiNode *node = apPiston->IsNode();
  if (!node)
    return;
  if (NiNode *parent = apPiston->parent) {
    parent->local.rotate = apPiston->local.rotate;
    parent->local.translate = apPiston->local.translate;
    parent->local.scale = apPiston->local.scale;
    apPiston->local = NiTransform_IDENTITY;
  }
  NiAVObject *first = node->children[0];
  if (!first)
    return;
  NiNode *firstNode = first->IsNode();
  if (!firstNode)
    return;
  NiAVObject *second = firstNode->children[0];
  if (second) {
    secondLength = fabsf(second->local.translate.x);
    firstLength = fabsf(first->local.translate.x);
    hasLengths = true;
  }
}
}   // namespace ns_BSPistonController_ctor_NiAVObject

// @f4 0x141dce7b0  bshavok/BSPistonController.cpp:221
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSPistonController_UpdateWorldData {
#define NIPOINT3_SPECIAL_MEMBERS


namespace DirectX {
struct XMVECTORI32 {
    union { int i[4]; __m128 v; };
    operator __m128() const { return v; }
};
extern const XMVECTORI32 g_XMMask3;
extern const XMVECTORI32 g_XMMaskW;
}

struct RotationRows {
    __m128 x, y, z;

    __forceinline __m128 rotate(__m128 point) const {
        RotationRows weighted;
        weighted.x = _mm_mul_ps(_mm_shuffle_ps(point, point, 0), x);
        weighted.y = _mm_mul_ps(_mm_shuffle_ps(point, point, 0x55), y);
        weighted.z = _mm_mul_ps(_mm_shuffle_ps(point, point, 0xaa), z);
        return _mm_add_ps(_mm_add_ps(weighted.y, weighted.x), weighted.z);
    }

    // Read a packed translation while the independent row products are in flight.
    __forceinline __m128 rotateAndLoad(__m128 point, const float* translation, __m128& offset) const {
        RotationRows weighted;
        weighted.x = _mm_mul_ps(_mm_shuffle_ps(point, point, 0), x);
        offset = _mm_load_ps(translation);
        weighted.y = _mm_mul_ps(_mm_shuffle_ps(point, point, 0x55), y);
        weighted.z = _mm_mul_ps(_mm_shuffle_ps(point, point, 0xaa), z);
        return _mm_add_ps(_mm_add_ps(weighted.y, weighted.x), weighted.z);
    }
};

// The member receives the result address between the two operands and returns it.
// @f4-second-body 0x1401a0d00
NiTransform* NiTransform_operator_mul_BGSInteractionUtils(const NiTransform* self, NiTransform* result, const NiTransform& arxform) {
    RotationRows rotation;
    __m128 origin;
    RotationRows rhs;
    __m128 offsetPoint;
    rotation.x = _mm_load_ps(self->m_Rotate.m_pEntry[0].m_pt);
    rotation.z = _mm_load_ps(self->m_Rotate.m_pEntry[2].m_pt);
    rotation.y = _mm_load_ps(self->m_Rotate.m_pEntry[1].m_pt);
    rhs.x = _mm_load_ps(arxform.m_Rotate.m_pEntry[0].m_pt);
    rhs.y = _mm_load_ps(arxform.m_Rotate.m_pEntry[1].m_pt);
    RotationRows out;
    out.x = rotation.rotateAndLoad(rhs.x, &self->m_Translate.x, origin);
    out.y = rotation.rotate(rhs.y);
    rhs.z = _mm_load_ps(arxform.m_Rotate.m_pEntry[2].m_pt);
    out.z = rotation.rotateAndLoad(rhs.z, &arxform.m_Translate.x, offsetPoint);
    __m128 dx = _mm_mul_ps(rotation.x, _mm_shuffle_ps(offsetPoint, offsetPoint, 0));
    __m128 dy = _mm_mul_ps(rotation.y, _mm_shuffle_ps(offsetPoint, offsetPoint, 0x55));
    __m128 dz = _mm_mul_ps(rotation.z, _mm_shuffle_ps(offsetPoint, offsetPoint, 0xaa));
    __m128 shifted = _mm_add_ps(_mm_add_ps(dy, dx), dz);
    __m128 xyz = _mm_and_ps(shifted, DirectX::g_XMMask3);
    __m128 w = _mm_and_ps(DirectX::g_XMMaskW, offsetPoint);
    __m128 scale = _mm_shuffle_ps(origin, origin, 0xff);
    __m128 translation = _mm_and_ps(DirectX::g_XMMask3, origin);
    __m128 composed = _mm_add_ps(_mm_mul_ps(_mm_or_ps(xyz, w), scale), translation);
    _mm_store_ps(result->m_Rotate.m_pEntry[0].m_pt, out.x);
    _mm_store_ps(result->m_Rotate.m_pEntry[1].m_pt, out.y);
    _mm_store_ps(result->m_Rotate.m_pEntry[2].m_pt, out.z);
    result->m_fScale = 1.0f;
    _mm_store_ps(&result->m_Translate.x, composed);
    return result;
}

extern __declspec(align(16)) const float DirectX_g_XMIdentityR3[4];
extern const __m128 DirectX_g_XMOne;

struct __declspec(align(16)) PackedVector {
    float cells[4];
    PackedVector() {}
    PackedVector(__m128 v) { _mm_store_ps(cells, v); }
    operator __m128() const { return _mm_load_ps(cells); }
};

static inline PackedVector Rotate(const NiMatrix3 &rotation, __m128 v) {
    NiMatrix3 weighted;
    _mm_store_ps(weighted.m_pEntry[1].m_pt,
                 _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[1].m_pt), _mm_shuffle_ps(v, v, 0x55)));
    _mm_store_ps(weighted.m_pEntry[0].m_pt,
                 _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[0].m_pt), _mm_shuffle_ps(v, v, 0)));
    _mm_store_ps(weighted.m_pEntry[2].m_pt,
                 _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[2].m_pt), _mm_shuffle_ps(v, v, 0xaa)));
    return _mm_add_ps(_mm_add_ps(_mm_load_ps(weighted.m_pEntry[0].m_pt), _mm_load_ps(weighted.m_pEntry[1].m_pt)),
                      _mm_load_ps(weighted.m_pEntry[2].m_pt));
}

// The last lane of the translation vector holds the uniform scale.
struct TransposePairs {
    PackedVector abLow;
    PackedVector abHigh;
    PackedVector cdLow;
    PackedVector cdHigh;
    PackedVector translation;
    static TransposePairs Load(const NiTransform &world) {
        TransposePairs pairs;
        const __m128 fourth = _mm_load_ps(DirectX_g_XMIdentityR3);
        __m128 a = _mm_load_ps(world.m_Rotate.m_pEntry[0].m_pt);
        __m128 b = _mm_load_ps(world.m_Rotate.m_pEntry[1].m_pt);
        __m128 c = _mm_load_ps(world.m_Rotate.m_pEntry[2].m_pt);
        pairs.abLow = _mm_shuffle_ps(a, b, 0x44);
        pairs.abHigh = _mm_shuffle_ps(a, b, 0xee);
        pairs.cdLow = _mm_shuffle_ps(c, fourth, 0x44);
        pairs.cdHigh = _mm_shuffle_ps(c, fourth, 0xee);
        pairs.translation = _mm_load_ps(&world.m_Translate.x);
        return pairs;
    }
};

static inline void InvertTransform(NiTransform &dest, const TransposePairs &pairs) {
    NiMatrix3 rotation;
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
    dest.m_Rotate = rotation;
    _mm_store_ps(&dest.m_Translate.x, _mm_shuffle_ps(offset, offset, 0x27));
}

static inline void CopyRotation(NiMatrix3 &dest, const NiMatrix3 &src) {
    for (int i = 0; i < 3; ++i) {
        NiPoint4 &out = dest.m_pEntry[i];
        const NiPoint4 &in = src.m_pEntry[i];
        out.v.x = in.v.x;
        out.v.y = in.v.y;
        out.v.z = in.v.z;
        out.v.w = in.v.w;
    }
}

extern const __m128 DirectX_g_XMIdentityR1, DirectX_g_XMNegateZ;
extern void DirectX_XMScalarSinCos(float *pSin, float *pCos, float Value);

static inline NiMatrix3 RotationY(float angle) {
    float sine, cosine;
    DirectX_XMScalarSinCos(&sine, &cosine, angle);
    __m128 z = _mm_shuffle_ps(_mm_set_ss(sine), _mm_set_ss(cosine), 0xcc);
    NiMatrix3 out;
    _mm_store_ps(out.m_pEntry[0].m_pt, _mm_mul_ps(_mm_shuffle_ps(z, z, 0xc6), DirectX_g_XMNegateZ));
    _mm_store_ps(out.m_pEntry[1].m_pt, DirectX_g_XMIdentityR1);
    _mm_store_ps(out.m_pEntry[2].m_pt, z);
    return out;
}

class NiQuaternion {
  public:
    float m_fW, m_fX, m_fY, m_fZ;
};
static inline void SetPoint(NiPoint4 &pt, float x, float y, float z, float w) {
    pt.v.x = x;
    pt.v.y = y;
    pt.v.z = z;
    pt.v.w = w;
}

static inline void SetCol(NiMatrix3 &rot, unsigned int column, float x, float y, float z) {
    SetPoint(rot.m_pEntry[column], x, y, z, 0.0f);
}

// The quaternion receiver precedes the output matrix.
// @f4-second-body 0x1401a27b0
void NiQuaternion_ToRotation(const NiQuaternion *self, NiMatrix3& rot)
{
    float tx = 2.0f * self->m_fX;
    float ty = 2.0f * self->m_fY;
    float tz = 2.0f * self->m_fZ;
    float twx = tx * self->m_fW;
    float twy = ty * self->m_fW;
    float twz = tz * self->m_fW;
    float txx = tx * self->m_fX;
    float txy = ty * self->m_fX;
    float txz = tz * self->m_fX;
    float tyy = ty * self->m_fY;
    float tyz = tz * self->m_fY;
    float tzz = tz * self->m_fZ;

    SetCol(rot, 0, 1.0f-(tyy+tzz), txy+twz, txz-twy);
    SetCol(rot, 1, txy-twz, 1.0f-(txx+tzz), tyz+twx);
    SetCol(rot, 2, txz+twy, tyz-twx, 1.0f-(txx+tyy));
}

namespace BSConnectPoint {
class Parent {
  public:
    unsigned long long refs;
    BSFixedString ParentName, Name;
    NiQuaternion Rot;
    NiPoint3 Pos;
    float fScale;
};
}

class NiNode;
class NiAVObject {
  public:
    struct Methods {
        void *sceneMethods[52];
        void (*UpdateWorldData)(NiAVObject *, NiUpdateData *);
    } *methods;
    char objectNet[0x20];
    NiNode *m_pkParent;
    NiTransform m_kLocal, m_kWorld;
    NiPoint3 GetTranslate() const {
        return NiPoint3(m_kLocal.m_Translate.x, m_kLocal.m_Translate.y, m_kLocal.m_Translate.z);
    }
    void SetTranslate(NiPoint3 value) {
        m_kLocal.m_Translate.x = value.x;
        m_kLocal.m_Translate.y = value.y;
        m_kLocal.m_Translate.z = value.z;
    }
    char boundsAndState[0x70];
};
class NiNode : public NiAVObject {
  public:
    struct Children {
        void *methods;
        NiNode **data;
    } m_kChildren;
};
class NiCollisionObject {
  public:
    virtual void UpdateWorldData(NiUpdateData &);
    unsigned long long referenceState;
    // This controller accesses the child array on the attached scene object.
    NiNode *m_pkSceneObject;
};
class BSPistonController : public NiCollisionObject {
  public:
    virtual void UpdateWorldData(NiUpdateData &arUpdateData);
    NiAVObject *pUpperMountTarget;
    const BSConnectPoint::Parent *pUpperMountPoint;
    float fShaftLength, fPistonLength;
    bool bEnabled;
};

static inline void CopyTransform(NiTransform &dest, const NiTransform &src) {
    CopyRotation(dest.m_Rotate, src.m_Rotate);
    dest.m_Translate = src.m_Translate;
    dest.m_fScale = src.m_fScale;
}

static inline void GetPosition(const NiTransform &src, float &x, float &z) {
    x = src.m_Translate.x;
    z = src.m_Translate.z;
}

// src: PC_PDB_2019 0x141dce7b0
void BSPistonController::UpdateWorldData(NiUpdateData &arUpdateData) {
    if (!m_pkSceneObject || !bEnabled)
        return;
    NiNode *parent = m_pkSceneObject->m_pkParent;
    if (parent) {
        NiTransform targetTrans;
        targetTrans.m_fScale = 1.0f;
        const NiTransform& world = pUpperMountTarget->m_kWorld;
        targetTrans.m_Rotate = world.m_Rotate;
        _mm_store_ps(&targetTrans.m_Translate.x, _mm_load_ps(&world.m_Translate.x));
        {
            NiTransform pointTrans;
            pointTrans.m_fScale = 1.0f;
            NiQuaternion_ToRotation(&pUpperMountPoint->Rot, pointTrans.m_Rotate);
            pointTrans.m_Translate = pUpperMountPoint->Pos;
            pointTrans.m_fScale = pUpperMountPoint->fScale;
            NiTransform product;
            CopyTransform(targetTrans, *NiTransform_operator_mul_BGSInteractionUtils(&targetTrans, &product, pointTrans));
        }
        float x, z;
        {
            NiTransform lmInvTrans;
            lmInvTrans.m_fScale = 1.0f;
            InvertTransform(lmInvTrans, TransposePairs::Load(parent->m_kWorld));
            NiTransform product;
            GetPosition(*NiTransform_operator_mul_BGSInteractionUtils(&lmInvTrans, &product, targetTrans), x, z);
        }
        float angle = -atan2f(z, x);
        CopyRotation(m_pkSceneObject->m_kLocal.m_Rotate, RotationY(angle));
        float distance = fabsf(x);
        float length = distance - fPistonLength * 0.5f;
        float maxTravel = fShaftLength + fPistonLength;
        if (length > maxTravel)
            length = maxTravel;
        else if (length < fShaftLength)
            length = fShaftLength;
        NiNode *child = m_pkSceneObject->m_kChildren.data[0];
        if (child) {
            const NiPoint3& start = child->GetTranslate();
            child->SetTranslate(NiPoint3(length, start.y, start.z));
            NiNode *end = child->m_kChildren.data[0];
            if (end) {
                const NiPoint3& tip = end->GetTranslate();
                end->SetTranslate(NiPoint3(distance - (length + fPistonLength), tip.y, tip.z));
            }
        }
        m_pkSceneObject->methods->UpdateWorldData(m_pkSceneObject, 0);
    } else
        bEnabled = false;
}
}   // namespace ns_BSPistonController_UpdateWorldData
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
