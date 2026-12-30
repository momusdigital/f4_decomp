#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "NiAVObject.h"
#include "NiTransform.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include "types/TESObjectCELL.h"
#include "types/NiCamera.h"
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
class hknpBSWorld;
class bhkWorld {
  public:
    char worldState[0x60];
    hknpBSWorld *world;
};

extern void hknpBSWorld_markForWrite(hknpBSWorld const *self);
extern void hknpBSWorld_unmarkForRead(hknpBSWorld const *self);
extern void hknpBSWorld_unmarkForWrite(hknpBSWorld const *self);

struct WorldLock {
    enum Mode { Read, Write, None };
    hknpBSWorld *world;
    Mode mode;
    WorldLock(bhkWorld *owner) : mode(Write) {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            world = owner ? owner->world : 0;
            if (world)
                hknpBSWorld_markForWrite(world);
        } else {
            mode = None;
            world = 0;
        }
    }
    ~WorldLock() {
        if (world) {
            if (mode == Read)
                hknpBSWorld_unmarkForRead(world);
            else
                hknpBSWorld_unmarkForWrite(world);
        }
    }
};

class BGSProjectile {
  public:
    char formState[192];
    struct {
        unsigned char flagsAndType[8];
        float speed;
    } Data;
};
class NiUpdateData {
  public:
    float fTime;
    NiCamera* pCamera;
    unsigned Flags, RenderObjects, FadeNodeDepth;
    NiUpdateData() : fTime(0), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}
};
class Projectile;
struct RenderDispatch {
    void (*slots[140])();
    NiAVObject *(*Get3D)(Projectile *);
};
struct ImpactData {
    NiPoint3 kLocation, kNormal;
};
struct ImpactArray : BSTArrayHeapAllocator, BSTArrayBase {};
class Projectile : public TESObjectREFR {
  public:
    ImpactArray ImpactsA;
    NiAVObject *Get3D() {
        // The primary virtual table has the scene getter at slot 140.
        return (*reinterpret_cast<RenderDispatch **>(this))->Get3D(this);
    }
};
class GrenadeProjectile : public Projectile {
  public:
    bool ProcessBounce();
};
extern bool bhkWorld_UpdatePosition(NiAVObject *, bool, bool);
extern void NiAVObject_Update(NiAVObject *, NiUpdateData &);

extern const unsigned *NiPoint3_ms_pSqrtTable;

static __forceinline float InverseLength(const NiPoint3 &v) {
    union FloatBits { float value; unsigned bits; } length;
    length.value = v.Dot(v);
    if (!length.bits)
        return 0.0f;
    short exponent = static_cast<short>((length.bits >> 23) - 127);
    unsigned mantissa = length.bits & 0x7fffff;
    if (exponent & 1)
        mantissa |= 0x800000;
    unsigned index = mantissa >> 16;
    int half = exponent >> 1;
    unsigned rootExponent = static_cast<unsigned>((half + 127) << 23);
    length.bits = NiPoint3_ms_pSqrtTable[index] | rootExponent;
    return 1.0f / length.value;
}

// @f4-second-body 0x140df4090
void NiPoint3_UnitizeVector(NiPoint3 &v) {
    v *= InverseLength(v);
}

extern BGSProjectile *Projectile_GetProjectileBase(const Projectile *);
extern bhkWorld *TESObjectCELL_GetbhkWorld(const TESObjectCELL *);
extern void bhkUtilFunctions_AddVelocity_NiPoint3(NiAVObject *, const NiPoint3 &, bool);
// src: PC_PDB_2019 0x140fb9600
bool GrenadeProjectile::ProcessBounce() {
    if (ImpactsA.size) {
        NiAVObject *object = Get3D();
        ImpactData &impact = *static_cast<ImpactData *>(ImpactsA.data);
        bhkWorld_UpdatePosition(object, true, false);
        object->m_kLocal.m_Translate = impact.kLocation + impact.kNormal * object->m_kWorldBound.m_fRadius;
        NiUpdateData UpdateData;
        NiAVObject_Update(object, UpdateData);
        NiPoint3 reflectedVelocity = NiPoint3::ZERO;
        const NiPoint4::NiPoint4Struct &col = object->m_kWorld.m_Rotate.m_pEntry[1].v;
        const NiPoint3 axis(col.x, col.y, col.z);
        NiPoint3 accum = axis * -1.0f;
        NiPoint3_UnitizeVector(accum);
        NiPoint3_UnitizeVector(impact.kNormal);
        reflectedVelocity = (impact.kNormal * impact.kNormal.Dot(accum) - accum) * 2.0f + accum;
        reflectedVelocity *= Projectile_GetProjectileBase(this)->Data.speed;
        WorldLock lock(TESObjectCELL_GetbhkWorld(pParentCell));
        bhkUtilFunctions_AddVelocity_NiPoint3(object, reflectedVelocity, true);
    }
    return true;
}
