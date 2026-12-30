// Functions of shared/water/BGSWaterCollisionManager in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_BGSWaterCollisionManager
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpThreadSafetyCheck.h"
extern "C" { extern const __declspec(align(16)) int hkVector4fComparison_maskToComparison_BGSWaterCollisionManager[16 * 4]; }

// @f4 0x1407d6ce0  shared/water/BGSWaterCollisionManager.cpp:225
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_BGSWaterCollisionManager_ShouldProcessBody {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_BGSWaterCollisionManager

#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf



struct hknpBody {
    hkTransformf m_transform;
    unsigned m_flags;
    char pad44[0x90 - 0x44];
    bool isValid() const { return (m_flags & 3) != 0; }
};

class hknpBSWorld {
public:
    char pad000[0x20];
    hkArray<hknpBody> m_bodies;
    char pad030[0x690 - 0x30];
    mutable hknpThreadSafetyCheck m_check;

    struct ReadAccess {
        hknpThreadSafetyCheck* check;
        __forceinline ReadAccess(hknpThreadSafetyCheck* c) throw() : check(c) { check->acquireReadAccess(); }
        __forceinline void Release() throw() { check->releaseReadAccess(); }
    };
    __forceinline unsigned isBodyValid(hknpBodyId aId) const throw() {
        ReadAccess access(&m_check);
        unsigned valid = aId.isValid() && aId.value() < (unsigned)m_bodies.getCapacity() && m_bodies[(int)aId.value()].isValid();
        access.Release();
        return valid;
    }
    __forceinline const hknpBody& getBody(hknpBodyId aId) const throw() {
        ReadAccess access(&m_check);
        const hknpBody& body = m_bodies[(int)aId.value()];
        access.Release();
        return body;
    }
};

struct BodyIdSet {
    struct Entry {
        hknpBodyId key;
        Entry* next;
    };
    unsigned pad00;
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    Entry* sentinel;
    void* allocator;
    Entry* entries;
};

extern void BSCRC32_GenerateCRC_2(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue) throw();
extern bool BSTSetBase_GetIsElement_hknpBodyId(void* self, const hknpBodyId& arElem) throw();

extern BodyIdSet BGSWaterCollisionManager_FrameProcessedBodySet_at_8;
extern unsigned char BGSWaterCollisionManager_UnderwaterBodySet[];
extern hkVector4f PlayerPosition;
extern float fDistanceLODSquared;
extern float fSubmergedMaxWaterDistance_uValue_str;
extern float fBS2HkScaleSC_BGSWaterCollisionManager;

static __forceinline bool Contains(const BodyIdSet& set, const hknpBodyId& key) throw() {
    unsigned hash;
    BSCRC32_GenerateCRC_2(hash, key.value(), 0);
    if (set.entries) {
        const BodyIdSet::Entry* cursor = set.entries + ((set.capacity - 1) & size_t(hash));
        if (cursor && cursor->next) {
            do {
                if (cursor->key.value() == key.value())
                    return true;
                cursor = cursor->next;
            } while (cursor && cursor != set.sentinel);
        }
    }
    return false;
}

namespace BGSWaterCollisionManager {
// src: PC_PDB_2019 0x1407d6ce0
bool ShouldProcessBody(hknpBodyId aBodyId, hknpBSWorld* apPhysicsWorld, float afWaterHeight) {
    if (apPhysicsWorld) {
        if (!apPhysicsWorld->isBodyValid(aBodyId))
            return false;
        if (Contains(BGSWaterCollisionManager_FrameProcessedBodySet_at_8, aBodyId))
            return false;
        hkVector4f position = apPhysicsWorld->getBody(aBodyId).m_transform.getTranslation();
        hkVector4f offset;
        offset.setSub(position, PlayerPosition);
        if (!(fDistanceLODSquared >= offset.lengthSquared<3>().getReal())) {
            BSTSetBase_GetIsElement_hknpBodyId(BGSWaterCollisionManager_UnderwaterBodySet, aBodyId);
            return false;
        }
        if (!(fBS2HkScaleSC_BGSWaterCollisionManager * fSubmergedMaxWaterDistance_uValue_str + afWaterHeight >= position.getComponent(2).getReal()))
            return BSTSetBase_GetIsElement_hknpBodyId(BGSWaterCollisionManager_UnderwaterBodySet, aBodyId);
        return true;
    }
    return false;
}
}
}   // namespace ns_BGSWaterCollisionManager_ShouldProcessBody
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
