// Functions of bshavok/bhkNPCollisionObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "types/NiCollisionObject.h"
#include "types/bhkNPCollisionObjectBase.h"

// @f4 0x141d815a0  bshavok/bhkNPCollisionObject.cpp:478





// src: PC_PDB_2019 (struct name; reasoned layout for the fields used here)
struct __declspec(align(16)) hknpBodyCinfo {
    hknpBodyCinfo();

    const hknpShape* m_shape;
    char pad08[0x20 - 0x08];
    hkStringPtr m_name;
    char pad28[0x30 - 0x28];
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    char pad50[0x58 - 0x50];
    hkRefPtr<hkReferencedObject> m_localFrame;
};

// src: PC_PDB_2019 (struct and member names; reasoned size)
struct __declspec(align(16)) hknpMotionCinfo {
    hknpMotionCinfo();
    void initializeWithMass(const hknpBodyCinfo* apBodyCinfo, int aiQuality, float afMass);
    void initializeWithDensity(const hknpBodyCinfo* apBodyCinfo, int aiQuality, float afDensity);
    void initializeAsKeyFramed(const hknpBodyCinfo* apBodyCinfo, int aiQuality);

    char pad00[0x70];
};



// Reasoned RAII scope for hknpThreadSafetyCheck read access.
class hknpReadAccessScope {
public:
    hknpReadAccessScope(hknpThreadSafetyCheck& kCheck) : m_kCheck(kCheck) { m_kCheck.acquireReadAccess(); }
    ~hknpReadAccessScope() { m_kCheck.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_kCheck;
};

// src: PC_PDB_2019 (class name; reasoned layout for the members used here)
class hknpWorld {
public:
    enum RebuildCachesMode {
        REBUILD_CACHES = 0
    };

    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpReadAccessScope kScope(m_threadSafetyCheck);
        return m_bodies[bodyId.value()];
    }

    char pad00[0x20];
    hkArray<hknpBody> m_bodies;
    char pad30[0x690 - 0x30];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019 (class and member names)
class hknpBSWorld : public hknpWorld {
public:
    hknpMotionId createMotion(const hknpMotionCinfo& arCinfo);
    void setBodyMotion(hknpBodyId aBodyId, hknpMotionId aMotionId, hknpWorld::RebuildCachesMode aeRebuildCaches);
};

// src: PC_PDB_2019 (class and member names)
class bhkPhysicsSystem {
public:
    hknpBodyId GetBodyId(unsigned int uiIndex) const;
    hknpBSWorld* accessWorld();
    const hknpBSWorld* getWorld() const;
};



// src: PC_PDB_2019 (class and member names; reasoned layout)
class bhkNPCollisionObject : public bhkNPCollisionObjectBase {
public:
    hknpBodyId GetBodyId() const
    {
        return spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId(0x7fffffff);
    }

    void ForceNewDynamicMotion(float afMassOrDensity);

    NiPointer<bhkPhysicsSystem> spSystem;
    unsigned int uiSystemBodyIdx;
};

// src: PC_PDB_2019 0x141d815a0
void bhkNPCollisionObject::ForceNewDynamicMotion(float afMass)
{
    if (!spSystem || !spSystem->GetBodyId(uiSystemBodyIdx).isValid()) {
        return;
    }

    const hknpBody& kBody = spSystem->getWorld()->getBody(GetBodyId());

    hknpMotionCinfo motionCInfo;
    {
        hknpBodyCinfo kBodyCinfo;
        kBodyCinfo.m_shape = kBody.m_shape;
        kBodyCinfo.m_position = kBody.m_transform.getTranslation();
        kBodyCinfo.m_orientation.set(kBody.m_transform.getRotation());

        if (afMass > 0.0f) {
            motionCInfo.initializeWithMass(&kBodyCinfo, 1, afMass);
        } else if (afMass < 0.0f) {
            motionCInfo.initializeWithDensity(&kBodyCinfo, 1, -afMass);
        } else {
            motionCInfo.initializeAsKeyFramed(&kBodyCinfo, 1);
        }
    }

    hknpMotionId newMotionId = spSystem->accessWorld()->createMotion(motionCInfo);
    spSystem->accessWorld()->setBodyMotion(GetBodyId(), newMotionId, hknpWorld::REBUILD_CACHES);
}
