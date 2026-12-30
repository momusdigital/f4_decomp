// Functions of shared/tesforms/objects/BGSDebris in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include "BSSimpleList.h"
#include <xmmintrin.h>
#include <math.h>
#include "TESObjectREFR.h"
#include "NiAVObject.h"
#include "MemoryManager.h"
#include "types/TESObjectCELL.h"
#include "types/BSTempEffectParticle.h"
#include "types/BSTempEffectDebris.h"

// @f4 0x1402eadf0  shared/tesforms/objects/BGSDebris.cpp:245
namespace ns_BGSDebris_SpawnDebris {
class NiPoint3 {
public:
    float x, y, z;
    void Normalize() {
        float v = x*x + y*y + z*z;
        float length = sqrtf(v);
        if (length > 0.000001f) {
            float scale = 1.0f / length;
            x *= scale;
            y *= scale;
            z *= scale;
        } else {
            x = 0; y = 0; z = 0;
        }
    }
};
struct BGSDebrisData {
    char modelData[72];
    const char *filename;
    char modelState, percentage;
    unsigned char flags;
};
class BGSDebris {
public:
    char formAndPreloadable[40];
    BSSimpleList<BGSDebrisData *> DataList;
    void SpawnDebris(TESObjectCELL *, const NiPoint3 &, unsigned, float, TESObjectREFR *) const;
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern const NiPoint3 NiPoint3_ZERO;
extern void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);
extern float BSRandom_FloatTwoPi();
extern void NiMatrix3_FromEulerAnglesZXY(NiMatrix3 *, float, float, float);
extern void BSTempEffectDebris_ctor_TESObjectCELL(void *, TESObjectCELL *, float, const char *, TESObjectREFR *,
    const NiPoint3 &, const NiMatrix3 &, const NiPoint3 &, const NiPoint3 &, float, bool, bool, bool);
extern float BSRandom_Float(float, float);
extern BSTempEffectParticle *BSTempEffectParticle_Spawn(TESObjectCELL *, float, const char *, const NiPoint3 &,
    const NiPoint3 &, float, unsigned, NiAVObject *);

// src: PC_PDB_2019 0x1402eadf0
void BGSDebris::SpawnDebris(TESObjectCELL *apCell, const NiPoint3 &arLocation,
    unsigned auiNumParticles, float afScale, TESObjectREFR *apSourceRef) const
{
    if (!apCell)
        return;
    unsigned spawned = 0;
    for (const BSSimpleList<BGSDebrisData *> *node = &DataList; node; node = node->m_pkNext) {
        BGSDebrisData *data = node->m_item;
        if (!data || !data->filename || !data->percentage)
            continue;
        unsigned count = (data->percentage * auiNumParticles) / 100;
        if (!count) {
            if (spawned >= auiNumParticles)
                continue;
            count = 1;
        }
        for (unsigned i = 0; i < count; ++i) {
            if (data->flags & 1) {
                NiMatrix3 debrisRot;
                NiMatrix3_FromEulerAnglesZXY(&debrisRot, BSRandom_FloatTwoPi(), BSRandom_FloatTwoPi(), BSRandom_FloatTwoPi());
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                void *storage = MemoryManager_Instance_cbuffer.Allocate(72, 0, false);
                if (storage)
                    BSTempEffectDebris_ctor_TESObjectCELL(storage, apCell, 90.0f, data->filename, apSourceRef, arLocation,
                        debrisRot, NiPoint3_ZERO, NiPoint3_ZERO, afScale, false, false, false);
            } else {
                NiPoint3 debrisVector;
                debrisVector.x = BSRandom_Float(-1.0f, 1.0f);
                debrisVector.y = BSRandom_Float(-1.0f, 1.0f);
                debrisVector.z = BSRandom_Float(-1.0f, 1.0f);
                debrisVector.Normalize();
                BSTempEffectParticle_Spawn(apCell, 10.0f, data->filename, debrisVector, arLocation, 10.0f * afScale, 7, 0);
            }
            ++spawned;
        }
    }
}
}   // namespace ns_BGSDebris_SpawnDebris
