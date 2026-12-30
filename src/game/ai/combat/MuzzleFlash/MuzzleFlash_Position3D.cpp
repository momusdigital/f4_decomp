#include <xmmintrin.h>
#define NIPOINT3_SPECIAL_MEMBERS
#include "NiTransform.h"
#include "TESObjectREFR.h"
#include "types/TESObjectCELL.h"
#include "types/TaskQueueInterface.h"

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

static inline void CopyTransform(NiTransform &dest, const NiTransform &src) {
    for (int i = 0; i < 3; ++i) {
        NiPoint4 &out = dest.m_Rotate.m_pEntry[i];
        const NiPoint4 &in = src.m_Rotate.m_pEntry[i];
        out.v.x = in.v.x;
        out.v.y = in.v.y;
        out.v.z = in.v.z;
        out.v.w = in.v.w;
    }
    dest.m_Translate = src.m_Translate;
    dest.m_fScale = src.m_fScale;
}

class NiCamera;
struct NiUpdateData {
    float time;
    NiCamera* camera;
    unsigned flags, renderObjects, fadeNodeDepth;
    NiUpdateData() : time(0.0f), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
};
class NiNode;
class NiAVObject {
  public:
    struct Methods {
        void *base[54];
        void (*UpdateTransforms)(NiAVObject *, NiUpdateData &);
    } *methods;
    char objectData[0x20];
    NiNode *parent;
    NiTransform local, world;
};
class NiNode : public NiAVObject {};
// The primary table holds the two view queries and the visibility test.
struct ReferenceMethods {
    void *base[139];
    NiNode *(*GetView3D)(TESObjectREFR *, bool);
    NiNode *(*Get3D)(TESObjectREFR *);
    void *currentNode;
    bool (*Is3rdPersonVisible)(TESObjectREFR *);
};
static inline const ReferenceMethods *MethodsOf(TESObjectREFR *ref) {
    return *reinterpret_cast<const ReferenceMethods *const *>(ref);
}
extern TaskQueueInterface *TaskQueueInterface_pInstance;
namespace BSPrecomputedVisibility {
class MultiCellVisibilityData {
  public:
    void RegisterDynamicObject(NiAVObject *ap3D);
    void UnregisterDynamicObject(NiAVObject *ap3D);
};
}
extern BSPrecomputedVisibility::MultiCellVisibilityData *BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
extern TESObjectREFR *pPlayer_2;
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    MemoryContext() : previous(etMemContextS) { etMemContextS = 92; }
    ~MemoryContext() { etMemContextS = previous; }
};
class MuzzleFlash {
  public:
    bool bEnabled, bMPSEnabled, bUpdateLight;
    float fEnableTimer, fDurationTimer;
    // Both references are borrowed throughout the update.
    NiAVObject *spAVObject, *spFireNode;
    void Position3D(TESObjectREFR *, bool);
};
// src: PC_PDB_2019 0x140fc7460
void MuzzleFlash::Position3D(TESObjectREFR *apParentRef, bool abUpdateWorld) {
    if (!spAVObject || !apParentRef || !apParentRef->pParentCell || !MethodsOf(apParentRef)->Get3D(apParentRef))
        return;
    MemoryContext context;
    if (spFireNode) {
        NiTransform transform;
        if (apParentRef == pPlayer_2 && !MethodsOf(pPlayer_2)->Is3rdPersonVisible(pPlayer_2)) {
            NiNode *root = MethodsOf(pPlayer_2)->GetView3D(pPlayer_2, true);
            NiTransform kplayerInvTransform;
            kplayerInvTransform.m_fScale = 1.0f;
            if (root) {
                TransposePairs pairs = TransposePairs::Load(root->world);
                NiNode *parent = spAVObject->parent;
                InvertTransform(kplayerInvTransform, pairs);
                if (root != parent) {
                    if (parent)
                        BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData->UnregisterDynamicObject(spAVObject);
                    TaskQueueInterface_pInstance->QueueNodeAttach(spAVObject, root, true, false);
                }
            }
            CopyTransform(transform, kplayerInvTransform * spFireNode->world);
        } else {
            CopyTransform(transform, spFireNode->world);
            NiNode *node = apParentRef->pParentCell->DynamicNode();
            if (node && node != spAVObject->parent) {
                BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData->RegisterDynamicObject(spAVObject);
                TaskQueueInterface_pInstance->QueueNodeAttach(spAVObject, node, true, false);
            }
        }
        NiAVObject *object = spAVObject;
        CopyTransform(object->local, transform);
        if (abUpdateWorld) {
            NiUpdateData UpdateData;
            object->methods->UpdateTransforms(object, UpdateData);
        }
    }
}
