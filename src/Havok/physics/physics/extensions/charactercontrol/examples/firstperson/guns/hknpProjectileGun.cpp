// Functions of Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpProjectileGun in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <new>
#include "shared/hkObj.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "hknpCollisionTypes.h"
#include "shared/hkBitFieldBase.h"
#include "shared/hkBitFieldStorage.h"
#include "shared/hkPtrAndInt.h"
#include "shared/hkSignal2.h"
#include "hkAabb16.h"
#include "shared/hkSignal.h"
#include "shared/hkSlot.h"
#include "shared/hknpBroadPhase.h"
#include "shared/hknpCollisionQueryContext.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpDeactivationState.h"
#include "shared/hknpQueryFilterData.h"
#include "shared/hknpShapeQueryInfo.h"
#include "shared/hknpSimulation.h"
#include "hknpSolverInfo.h"
#include "shared/hknpStepInput.h"
#include "fields/hknpProjectileGun.h"
#include "types/hknpEventHandlerInput.h"
#include "types/_LIST_ENTRY.h"
#include "types/_RTL_CRITICAL_SECTION.h"
#include "types/_RTL_CRITICAL_SECTION_DEBUG.h"
#include "types/hkBlockStreamAllocator.h"
#include "types/hkBlockStreamCommandWriter.h"
#include "types/hkCommand.h"
#include "types/hkCriticalSection.h"
#include "types/hkLocalFrame.h"
#include "types/hkPrimaryCommandDispatcher.h"
#include "types/hkRefCountedProperties.h"
#include "types/hkSecondaryCommandDispatcher.h"
#include "types/hkSignal0.h"
#include "types/hkTask.h"
#include "types/hkTaskGraph.h"
#include "types/hkThreadLocalBlockStreamAllocator.h"
#include "types/hknpAction.h"
#include "types/hknpActionManager.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpBodyIdPair.h"
#include "types/hknpBodyQualityIdBaseDiscriminant.h"
#include "types/hknpBroadPhaseConfig.h"
#include "types/hknpClosestPointsQuery.h"
#include "types/hknpCollisionCacheManager.h"
#include "types/hknpCollisionDetector.h"
#include "types/hknpCollisionDispatcher.h"
#include "types/hknpCollisionQueryDispatcherBase.h"
#include "types/hknpConstraint.h"
#include "types/hknpConstraintAtomSolver.h"
#include "types/hknpConstraintCinfo.h"
#include "types/hknpConstraintSolver.h"
#include "types/hknpContactConstraintSolver.h"
#include "types/hknpDeactivationManager.h"
#include "types/hknpDeactivationStepInfo.h"
#include "types/hknpEventDispatcher.h"
#include "types/hknpFirstPersonGunBulletListener.h"
#include "types/hknpIdxRange.h"
#include "types/hknpImmediateConstraintIdDiscriminant.h"
#include "types/hknpInternalCommandProcessor.h"
#include "types/hknpIslandIdDiscriminant.h"
#include "types/hknpMaterialIdBaseDiscriminant.h"
#include "types/hknpMaterialLibrary.h"
#include "types/hknpMotionIdBaseDiscriminant.h"
#include "types/hknpMotionPropertiesIdBaseDiscriminant.h"
#include "types/hknpMotionPropertiesLibrary.h"
#include "types/hknpNullShapeTagCodec.h"
#include "types/hknpPostCollideTask.h"
#include "types/hknpPostSolveTask.h"
#include "types/hknpShapeCastQuery.h"
#include "types/hknpShapeSignals.h"
#include "types/hknpShapeTagCodec.h"
#include "types/hknpSimulationContext.h"
#include "types/hknpSolverIdDiscriminant.h"
#include "types/hknpSpaceSplitter.h"
#include "types/hknpSpaceSplitterData.h"
#include "types/hknpSurfaceVelocity.h"
#include "types/hknpWorldSignals.h"
#include "types/hkpConstraintAtom.h"
#include "types/hkpConstraintData.h"
#include "types/hknpActivationMode.h"
#include "types/hknpEventType.h"

// @f4 0x141f8c690  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpProjectileGun.cpp:28
namespace ns_hknpGunProjectile_dtor {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char hkBaseObject_vftable[];
}

void hknpGunProjectile_dtor(void* self)
{
    *(void**)self = hkBaseObject_vftable;
}
}   // namespace ns_hknpGunProjectile_dtor

// @f4 0x141f8c6b0  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpProjectileGun.cpp:34
namespace ns_hknpGunProjectile_destroy {
struct hknpGunProjectile {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Activate();
    void destroy();
};

// Activates the operator once: calls its fifth virtual function unless bit 0 of +0x10 is set, then sets the bit.
void hknpGunProjectile::destroy()
{
    char* bytes = reinterpret_cast<char*>(this);
    if (!(bytes[0x10] & 1)) {
        Activate();
        bytes[0x10] |= 1;
    }
}
}   // namespace ns_hknpGunProjectile_destroy

// @f4 0x141f8c6e0  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpProjectileGun.cpp:85
namespace ns_hknpGunProjectile_setHitListening {
class hknpWorld;
void hknpWorld_enableBodyFlags(void* context, uint32_t id, uint32_t mask, uint32_t extra);
void hknpWorld_disableBodyFlags(void* context, uint32_t id, uint32_t mask, uint32_t extra);

struct hknpGunProjectile
{
    bool IsEnabled() const { return (m_flags >> 2) & 1; }

    void hknpGunProjectile_setHitListening(hknpWorld* context, bool enable);

    char pad00[0x10];
    uint8_t m_flags;      // 0x10
    char pad11[3];
    uint32_t m_bodyId;        // 0x14
};

void hknpGunProjectile::hknpGunProjectile_setHitListening(hknpWorld* npWorld, bool enable)
{
    if (enable != IsEnabled())
    {
        if (enable)
        {
            hknpWorld_enableBodyFlags(npWorld, m_bodyId, 0x80, 0);
            m_flags |= 4;
        }
        else
        {
            hknpWorld_disableBodyFlags(npWorld, m_bodyId, 0x80, 0);
            m_flags &= ~4;
        }
    }
}
}   // namespace ns_hknpGunProjectile_setHitListening

// @f4 0x141f8c740  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpProjectileGun.cpp:43
void* hknpWorld_enableBodyFlags(void* block, uint32_t size, uint32_t alignment, uint32_t flags);

// When bit 2 of the flags at +0x10 is set, runs hknpWorld_enableBodyFlags on the block (the object's size at +0x14, alignment
// 0x80) and returns its result; otherwise returns the block.
void* hknpGunProjectile_addToWorld(const char* object, void* block)
{
    if (object[0x10] & 4) {
        return hknpWorld_enableBodyFlags(block, *reinterpret_cast<const uint32_t*>(object + 0x14), 0x80, 0);
    }
    return block;
}

// @f4 0x141f8c770  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpProjectileGun.cpp:53
namespace ns_hknpGunProjectile_removeFromWorld {
class hknpWorld;
void hknpWorld_removeBodies(void* registry, uint32_t* handle, int first, int second);

// Releases the operator's handle (+0x14) in the registry with hknpWorld_removeBodies when it is set, and marks it unset.
void hknpGunProjectile_removeFromWorld(char* object, hknpWorld* npWorld)
{
    uint32_t* handle = reinterpret_cast<uint32_t*>(object + 0x14);
    if (*handle != 0x7FFFFFFF) {
        hknpWorld_removeBodies(npWorld, handle, 1, hknpActivationMode::ACTIVATE);
        *handle = 0x7FFFFFFF;
    }
}
}   // namespace ns_hknpGunProjectile_removeFromWorld

// @f4 0x141f8c7b0  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpProjectileGun.cpp:76
namespace ns_hknpGunProjectile_update {
class hknpWorld;
struct hknpGunProjectile {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Step(void* first, float delta);
    void update(hknpWorld* first, float delta);
};

// Unless the operator is disabled (bit 0 of +0x10), advances its time (+0x18) by the step and runs its seventh
// virtual function with the same arguments.
void hknpGunProjectile::update(hknpWorld* npWorld, float timeStep)
{
    char* bytes = reinterpret_cast<char*>(this);
    if (!(bytes[0x10] & 1)) {
        *reinterpret_cast<float*>(bytes + 0x18) = timeStep + *reinterpret_cast<float*>(bytes + 0x18);
        Step(npWorld, timeStep);
    }
}
}   // namespace ns_hknpGunProjectile_update

// @f4 0x141f8c7e0  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpProjectileGun.cpp:104
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hknpGunProjectile_flyTrue {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
struct hknpActivationBehavior {
  enum Enum { ACTIVATE, DO_NOT_ACTIVATE };
};
class hknpWorld {
  char managerHeader[32];
  hkArray<hknpBody> m_bodies;
  char managersAndSignals[1632];
  hknpThreadSafetyCheck m_threadSafetyCheck;

public:
  const hkTransformf &getBodyTransform(hknpBodyId id) {
    m_threadSafetyCheck.acquireReadAccess();
    m_threadSafetyCheck.acquireReadAccess();
    const hknpBody &body = m_bodies[id.m_value];
    m_threadSafetyCheck.releaseReadAccess();
    m_threadSafetyCheck.releaseReadAccess();
    return body.m_transform;
  }
  const hkVector4f &getBodyLinearVelocity(hknpBodyId) const;
  void setBodyTransform(hknpBodyId, const hkTransformf &,
                        hknpActivationBehavior::Enum);
};
extern void hkRotationf_setAxisAngle_float(hkRotationf *, const hkVector4f &, float);
class hknpGunProjectile {
public:
  static void flyTrue(hknpWorld *, hknpBodyId, float, float);
};
// src: PC_PDB_2019 0x141f8c7e0
void hknpGunProjectile::flyTrue(hknpWorld *npWorld, hknpBodyId bodyId,
                                float minVelocity, float timeStep) {
  hkTransformf trans;
  trans = npWorld->getBodyTransform(bodyId);
  const hkVector4f &velocity = npWorld->getBodyLinearVelocity(bodyId);
  if (velocity.lengthSquared<3>().isGreater(
          hkSimdFloat32::fromFloat(minVelocity * minVelocity))) {
    hkVector4f direction;
    direction.load<4, HK_IO_SIMD_ALIGNED>(&velocity(0));
    direction.normalize<3>();
    hkVector4f cross;
    cross.setCross(direction, trans.getColumn(0));
    hkSimdFloat32 length = cross.length<3>();
    if (length.isGreater(hkSimdFloat32::fromFloat(0.00001f))) {
      cross.normalize<3>();
      hkRotationf rot, finalRot;
      hkRotationf_setAxisAngle_float(&rot, cross, length.getReal() * timeStep * -5.0f);
      finalRot.setMul(rot, trans.getRotation());
      trans.setRotation(finalRot);
      npWorld->setBodyTransform(bodyId, trans,
                                hknpActivationBehavior::DO_NOT_ACTIVATE);
    }
  }
}
}   // namespace ns_hknpGunProjectile_flyTrue
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141f8ca90  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpProjectileGun.cpp:62
namespace ns_hknpGunProjectile_onDestroy {
class hknpWorld;

// src: PC_PDB_2019 0x141f8ca90
class hknpGunProjectile
{
public:
    virtual void onDestroy(hknpWorld* npWorld);

private:
    void _destroyBody(hknpWorld* npWorld);
};

// src: PC_PDB_2019 0x141f8ca90
void hknpGunProjectile::onDestroy(hknpWorld* npWorld)
{
    _destroyBody(npWorld);
}
}   // namespace ns_hknpGunProjectile_onDestroy

// @f4 0x141f8caa0  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpProjectileGun.cpp:67
namespace ns_hknpGunProjectile_destroyBody {
struct hknpGunProjectile;

struct hknpGunProjectile
{
    uint8_t pad0[0x14];
    int m_bodyId; // +0x14
};

void hknpGunProjectile_removeFromWorld(hknpGunProjectile*);

void hknpGunProjectile_destroyBody(hknpGunProjectile* apArg1)
{
    if (apArg1->m_bodyId != 0x7fffffff)
    {
        hknpGunProjectile_removeFromWorld(apArg1);
        apArg1->m_bodyId = 0x7fffffff;
    }
}
}   // namespace ns_hknpGunProjectile_destroyBody

// @f4 0x141f8cad0  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpProjectileGun.cpp:141
namespace ns_hknpProjectileGun_ctor_hknpWorld {
extern const void* const hknpProjectileGun_vftable[];
extern const char str_ProjectileGun[];

void hknpFirstPersonGun_ctor(void* object);
void* hknpWorld_getEventSignal(void* context, uint32_t index);
void hkSignal2_subscribe_hknpProjectileGun(void* signal, void* object, void* callback, const char* name);
void hknpProjectileGun_onContactImpulseEvent();

struct hknpFirstPersonGun
{
    const void* vtable;
    uint8_t pad08[0x38];
};

struct hknpWorld;

struct ProjectileArray
{
    void* data;
    uint32_t size;
    uint32_t capacity;
};

struct hknpProjectileGun : hknpFirstPersonGun
{
    int m_maxProjectiles;
    float m_reloadTime;
    float m_reload;
    uint8_t pad4c[4];
    ProjectileArray m_projectiles;
    hknpWorld* m_npWorld;

    hknpProjectileGun(hknpWorld* npWorld);
};

// src: PC_PDB_2019 0x141f8cad0
hknpProjectileGun::hknpProjectileGun(hknpWorld* npWorld)
{
    hknpFirstPersonGun_ctor(this);
    m_maxProjectiles = 5;
    m_reloadTime = 0.3f;
    vtable = hknpProjectileGun_vftable;
    m_reload = 0.0f;
    (&m_projectiles.capacity)[0] = 0x80000000u;
    m_projectiles.data = nullptr;
    (&m_projectiles.size)[0] = 0;
    m_npWorld = npWorld;
    void* signal = hknpWorld_getEventSignal(npWorld, hknpEventType::CONTACT_IMPULSE);
    hkSignal2_subscribe_hknpProjectileGun(signal, this, hknpProjectileGun_onContactImpulseEvent, str_ProjectileGun);
}
}   // namespace ns_hknpProjectileGun_ctor_hknpWorld

// @f4 0x141f8cb50  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpProjectileGun.cpp:150
namespace ns_hknpProjectileGun_ctor_hkFinishLoadedObjectFlag {
struct hknpProjectileGun;

struct hknpProjectileGun
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    void* m_projectiles_m_data; // +0x50
    int m_projectiles_m_size; // +0x58
    unsigned int m_projectiles_m_capacityAndFlags; // +0x5c
};

extern unsigned char hknpProjectileGun_vftable[];
void hknpFirstPersonGun_ctor_hkFinishLoadedObjectFlag(void*);

void* hknpProjectileGun_ctor(hknpProjectileGun* apArg1)
{
    hknpFirstPersonGun_ctor_hkFinishLoadedObjectFlag(apArg1);
    apArg1->m0 = hknpProjectileGun_vftable;
    apArg1->m_projectiles_m_capacityAndFlags = 0x80000000;
    apArg1->m_projectiles_m_data = 0;
    apArg1->m_projectiles_m_size = 0;
    return apArg1;
}
}   // namespace ns_hknpProjectileGun_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f8cb90  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpProjectileGun.cpp:156
namespace ns_hknpProjectileGun_dtor {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern void* hknpProjectileGun_vftable;

void hknpProjectileGun_clearProjectiles(void* self);
void* hknpWorld_getEventSignal(void* handle, int type);
void hkSignal_unsubscribeAll(void* target, void* value);
void hknpFirstPersonGun_dtor(void* self);

struct hknpProjectileGun {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t m_name;
    uint64_t unk20;
    uint64_t m_listeners_m_data;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* m_projectiles_m_data;
    uint32_t m_projectiles_m_size;
    int32_t m_projectiles_m_capacityAndFlags;
    uint64_t m_npWorld;
};

void hknpProjectileGun_dtor(hknpProjectileGun* self)
{
    self->vtable = &hknpProjectileGun_vftable;
    hknpProjectileGun_clearProjectiles(self);

    void* handle = reinterpret_cast<void*>(self->m_npWorld);
    void* result = hknpWorld_getEventSignal(handle, hknpEventType::CONTACT_IMPULSE);
    hkSignal_unsubscribeAll(result, self);

    int32_t count = self->m_projectiles_m_capacityAndFlags;
    self->m_projectiles_m_size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(self->m_projectiles_m_data, bytes);
    }
    self->m_projectiles_m_data = 0;
    self->m_projectiles_m_capacityAndFlags = static_cast<int32_t>(0x80000000u);

    hknpFirstPersonGun_dtor(self);
}
}   // namespace ns_hknpProjectileGun_dtor

// @f4 0x141f8cc20  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpProjectileGun.cpp:252
namespace ns_hknpProjectileGun_stepGun {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hknpWorld;


class hknpProjectileGun
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void initGun();
    virtual void fireGun();
    virtual void stepGun();
    virtual void quitGun();
    virtual void getName();
    virtual void reset();
    virtual void onGunFired();
    virtual void onUpdate(float, hknpWorld*, hknpBodyId, const hkTransformf&, bool, bool);

    struct Data
    {
        uint8_t unknown008[0x40];
        float timeRemaining;
    };
    Data data;
};

void hknpProjectileGun_stepGun(hknpProjectileGun* object, float timeStep, hknpWorld* world, hknpBodyId characterBody, const hkTransformf& viewTransform, bool fire, bool fireRmb)
{
    if (object->data.timeRemaining > 0.0f)
        object->data.timeRemaining -= timeStep;
    object->onUpdate(timeStep, world, characterBody, viewTransform, fire, fireRmb);
}
}   // namespace ns_hknpProjectileGun_stepGun

// @f4 0x141f8cc70  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpProjectileGun.cpp:237
typedef void (*Callback0V)(void);

void hknpProjectileGun_fireGun(int64_t *self)
{
  if (*(float *)(self + 9) <= 0.0) {
    *(uint32_t *)(self + 9) = *(uint32_t *)&((fields::hknpProjectileGun *)self)->m_reloadTime;
                     ((Callback0V)(*(uint64_t *)(*self + 0x50)))();
    return;
  }
  return;
}

// @f4 0x141f8cc90  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpProjectileGun.cpp:283
void hknpProjectileGun_clearProjectiles();

void hknpProjectileGun_reset(void)
{
    hknpProjectileGun_clearProjectiles();
    return;
}

// @f4 0x141f8cca0  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpProjectileGun.cpp:262
namespace ns_hknpProjectileGun_onUpdate {
// src: PC_PDB_2019 0x141f8cca0
// hknpProjectileGun::onUpdate - Havok FirstPerson example gun update hook.
// The projectile gun is a subclass of hknpFirstPersonGun; only the three
// per-frame projectile passes are performed here.

class hknpWorld {
    unsigned __int64 m_unk00;
};


class hknpProjectileGun {
protected:
    void updateProjectiles(float timeStep);
    void clearHitProjectiles();
    void removeDestroyedProjectiles();

public:
    virtual void onUpdate(float timeStep, hknpWorld* world, hknpBodyId characterBody,
                          const hkTransformf& viewTransform, bool fire, bool fireRmb);
};

void hknpProjectileGun::onUpdate(float timeStep, hknpWorld*, hknpBodyId,
                                 const hkTransformf&, bool, bool)
{
    updateProjectiles(timeStep);
    clearHitProjectiles();
    removeDestroyedProjectiles();
}
}   // namespace ns_hknpProjectileGun_onUpdate

// @f4 0x141f8ccd0  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpProjectileGun.cpp:291
namespace ns_hknpProjectileGun_onContactImpulseEvent {
struct hknpBodyId { unsigned int m_serialAndIndex; };

struct hknpEvent
{
	uint8_t unk00[8];
	hknpBodyId m_bodyIds[2];  // 08
};

class hknpWorld;

template <class T> struct hkArray { T* m_data; int m_size; int m_capacityAndFlags; };

class hknpGunProjectile
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void getClassType();
	virtual void deleteThisReferencedObject();
	virtual void onDestroy();
	virtual void onHit(hknpWorld* world, const hknpEvent& event);  // 28
	uint8_t unk08[8];
	unsigned char m_flags;   // 10
	uint8_t pad11[3];
	hknpBodyId m_bodyId;     // 14
};

class hknpProjectileGun
{
public:
	void onContactImpulseEvent(const hknpEventHandlerInput& input, const hknpEvent& event);
	uint8_t unk00[0x50];
	hkArray<hknpGunProjectile*> m_projectiles;  // 50
	hknpWorld* m_world;                      // 60
};

// src: PC_PDB_2019 0x141f8ccd0
void hknpProjectileGun::onContactImpulseEvent(const hknpEventHandlerInput&, const hknpEvent& event)
{
	const hknpBodyId bodyIdA = event.m_bodyIds[0];
	const hknpBodyId bodyIdB = event.m_bodyIds[1];
	for (int i = m_projectiles.m_size - 1; i >= 0; i--) {
		hknpGunProjectile* projectile = m_projectiles.m_data[i];
		const unsigned int id = projectile->m_bodyId.m_serialAndIndex;
		if (!(projectile->m_flags & 1) && (id == bodyIdA.m_serialAndIndex || id == bodyIdB.m_serialAndIndex))
			projectile->onHit(m_world, event);
	}
}
}   // namespace ns_hknpProjectileGun_onContactImpulseEvent

// @f4 0x141f8cd60  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpProjectileGun.cpp:165
namespace ns_hknpProjectileGun_clearProjectiles {

class hknpWorld;

class hknpGunProjectile : public hkReferencedObject
{
public:
    void destroy(hknpWorld* world);
};

class hknpFirstPersonGun
{
public:
    virtual ~hknpFirstPersonGun();
    char pad[0x38];
};

class hknpProjectileGun : public hknpFirstPersonGun
{
public:
    void clearProjectiles();

    int m_maxProjectiles;
    float m_reloadTime;
    float m_reload;
    int pad4c;
    hknpGunProjectile** m_projectilesData;
    int m_projectilesSize;
    int m_projectilesCap;
    hknpWorld* m_npWorld;
};

// src: PC_PDB_2019 0x141f8cd60
void hknpProjectileGun::clearProjectiles()
{
    int n = m_projectilesSize;
    for (int i = 0; i < n; i++)
    {
        hknpGunProjectile* p = m_projectilesData[i];
        p->destroy(m_npWorld);
        p->removeReference();
    }
    m_projectilesSize = 0;
}
}   // namespace ns_hknpProjectileGun_clearProjectiles

// @f4 0x141f8ce10  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpProjectileGun.cpp:177
namespace ns_hknpProjectileGun_destroyAgedProjectiles {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
class hknpWorld;
class hknpGunProjectile {
public:
    void destroy(hknpWorld* world);
    uint8_t m_pad[0x18];
    float m_destroyTime;   // 18
};
class hknpProjectileGun {
public:
    virtual ~hknpProjectileGun();
protected:
    virtual void destroyAgedProjectiles(float time);
public:
    uint64_t unk08;
    uint64_t unk10;
    uint64_t m_name_m_stringAndFlag;
    uint64_t unk20;
    uint64_t m_listeners_m_data;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    hkArray<hknpGunProjectile*, hkContainerHeapAllocator> m_projectiles;   // 50
    hknpWorld* m_world;                                                     // 60
};

// src: PC_PDB_2019 0x141f8ce10
void hknpProjectileGun::destroyAgedProjectiles(float time) {
    int n = m_projectiles.getSize();
    for (int i = 0; i < n; i++) {
        hknpGunProjectile* p = m_projectiles[i];
        if (!(time >= p->m_destroyTime))
            p->destroy(m_world);
    }
}
}   // namespace ns_hknpProjectileGun_destroyAgedProjectiles

// @f4 0x141f8ce80  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpProjectileGun.cpp:209
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpProjectileGun_removeDestroyedProjectiles {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?removeDestroyedProjectiles@hknpProjectileGun@@IEAAXXZ
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Extensions/CharacterControl/Examples/FirstPerson/Guns/hknpProjectileGun.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> class hkBlockStream;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkFreeListArrayElement;
template<class T0> struct hkSignal1;
template<class T0, class T1, class T2> struct hkSignal3;
template<class T0> class hknpGrid;
class hkBitField;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class LinkedRange;
}
namespace hkBlockStreamBase {
	class Range;
}
namespace hkBlockStreamBase {
	class Stream;
}
namespace hkBlockStreamBase {
	class Writer;
}
class hkIntSpaceUtil;
struct hknpBodyCinfo;
class hknpBodyManager;
class hknpBodyQualityLibrary;
class hknpCollisionCacheRange;
class hknpCollisionCacheStream;
class hknpCollisionFilter;
class hknpCollisionQueryCollector;
class hknpCommandGrid;
class hknpConstraintManager;
struct hknpContactImpulseEvent;
class hknpCsAtomJacGrid;
class hknpCsAtomJacRange;
class hknpCsContactJacGrid;
struct hknpCsContactJacInjector;
class hknpCsContactJacRange;
class hknpCsContactJacWriter;
class hknpCsJacAndTempsRange;
class hknpCsJacRange;
class hknpDeactivatedIsland;
struct hknpDeactivationThreadData;
class hknpFirstPersonGun;
class hknpGunProjectile;
struct hknpMotionCinfo;
class hknpMotionManager;
class hknpProjectileGun;
class hknpShapeManager;
class hknpSolverData;
class hknpSolverStepInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpWorld;
struct hknpWorldCinfo;
struct hkpConstraintRuntime;
class hknpFirstPersonGun : public hkReferencedObject
{
public:
	enum KeyboardKey {};
	enum Type {};
	hkEnum<hknpFirstPersonGun::Type,unsigned char> m_type;
	hkStringPtr m_name;
	hkEnum<hknpFirstPersonGun::KeyboardKey,unsigned char> m_keyboardKey;
	hkArray<hknpFirstPersonGunBulletListener *,hkContainerHeapAllocator> m_listeners;
	unsigned int m_collisionFilterInfo;
};
class hknpProjectileGun : public hknpFirstPersonGun
{
public:
protected:
	void removeDestroyedProjectiles();
public:
	int m_maxProjectiles;
	float m_reloadTime;
	float m_reload;
	hkArray<hknpGunProjectile *,hkContainerHeapAllocator> m_projectiles;
	hknpWorld* m_npWorld;
};
class hknpGunProjectile : public hkReferencedObject
{
public:
	enum Flags {};
	hkFlags<hknpGunProjectile::Flags,unsigned char> m_flags;
	hknpBodyId m_bodyId;
	float m_existenceTime;
	hknpProjectileGun* m_gun;
};
// src: PC_PDB_2019 0x141f8ce80
void hknpProjectileGun::removeDestroyedProjectiles()
{
    int numProjectiles = m_projectiles.getSize();
    for (int i = 0; i < numProjectiles; i++)
    {
        hknpGunProjectile* projectile = m_projectiles[i];
        if (projectile->m_flags.get() & 1)
        {
            projectile->removeReference();
            m_projectiles.removeAt(i);
            numProjectiles--;
            i--;
        }
    }
}
}   // namespace ns_hknpProjectileGun_removeDestroyedProjectiles
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f8cf30  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpProjectileGun.cpp:190
namespace ns_hknpProjectileGun_updateProjectiles {
struct StepItem;
struct StepContext;

void hknpGunProjectile_update(StepItem* item, StepContext* context, float deltaTime);

// Owner of a list of items stepped together with a shared context.
struct hknpProjectileGun
{
    uint8_t header[0x50];
    StepItem** m_projectiles_m_data;      // 0x50
    int m_projectiles_m_size;         // 0x58
    int m_projectiles_m_capacityAndFlags;      // 0x5c
    StepContext* m_npWorld;  // 0x60

    void hknpProjectileGun_updateProjectiles(float deltaTime);
};

// Steps every item by the elapsed time.
void hknpProjectileGun::hknpProjectileGun_updateProjectiles(float timeStep)
{
    int count = m_projectiles_m_size;
    for (int i = 0; i < count; ++i)
        hknpGunProjectile_update(m_projectiles_m_data[i], m_npWorld, timeStep);
}
}   // namespace ns_hknpProjectileGun_updateProjectiles

// @f4 0x141f8cfa0  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpProjectileGun.cpp:200
// Clears bit 1 of the flags (+0x10) of every operator in the object's list (+0x50, count at +0x58).
void hknpProjectileGun_clearHitProjectiles(const char* object)
{
    int64_t count = *reinterpret_cast<const int*>(object + 0x58);
    for (int64_t i = 0; i < count; ++i) {
        char* item = (*reinterpret_cast<char* const* const*>(object + 0x50))[i];
        item[0x10] &= ~2;
    }
}

// @f4 0x141f8cfd0  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpProjectileGun.cpp:269
// Returns the first operator in the object's list (+0x50, count at +0x58) that is not disabled (bit 0 of +0x10), or null.
char* hknpProjectileGun_getFirstActiveProjectile(const char* object)
{
    int64_t count = *reinterpret_cast<const int*>(object + 0x58);
    for (int64_t i = 0; i < count; ++i) {
        char* item = (*reinterpret_cast<char* const* const*>(object + 0x50))[i];
        if (!(item[0x10] & 1)) {
            return item;
        }
    }
    return 0;
}

// @f4 0x141f8d010  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpProjectileGun.cpp:226
namespace ns_hknpProjectileGun_addProjectile {
typedef volatile long hkAtomicCount;


extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

template <class T>
struct hkArray {
    __forceinline void pushBack(const T& value);

    T* data;
    int32_t size;
    int32_t capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkContainerHeapAllocator* allocator, void* array, int32_t elementSize);

template <class T>
__forceinline void hkArray<T>::pushBack(const T& value) {
    if (size == (capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, sizeof(T));
    }
    data[size] = value;
    ++size;
}

struct hkpWorld;
void hknpGunProjectile_addToWorld(hkReferencedObject* object, hkpWorld* world);

struct hknpProjectileGun {
    void hknpProjectileGun_addProjectile(hkpWorld* world, hkReferencedObject* object);

    uint8_t unk00[0x50];
    hkArray<hkReferencedObject*> objects;
};

// Adds a reference to object, stores it and registers it with the world.
void hknpProjectileGun::hknpProjectileGun_addProjectile(hkpWorld* npWorld, hkReferencedObject* proj) {
    proj->addReference();
    objects.pushBack(proj);
    hknpGunProjectile_addToWorld(proj, npWorld);
}
}   // namespace ns_hknpProjectileGun_addProjectile

// @f4 0x141f8d120  Havok/common/base/types/hkSignalSlots.hxx:97
namespace ns_hkSignal2_subscribe_hknpProjectileGun {
// hkSignal2_subscribe_hknpProjectileGun: subscribes a member function of a hknpProjectileGun to a Havok two-argument signal: a new member
// slot (from the thread's Havok heap) is put at the head of the signal's slot list, keeping the list's flag bits.
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h and .inl, hkMemoryRouter.h,
// hkMemoryAllocator.h, hkThreadLocalData.h), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins
// of those classes until include/ has them. The thread-local slot of the memory router is a placeholder global.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);


// src: Havok 2014.1.0 SDK, Common/Base/Memory/Router/hkMemoryRouter.h
class hkMemoryRouter
{
public:
    static inline hkMemoryRouter& getInstance();
    inline hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unknown000[0x58];   // the stack (lifo) allocator and the temp allocator
    hkMemoryAllocator* m_heap;
};

extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *hkMemoryRouter_s_memoryRouter.getData();
}

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h and .inl
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    __forceinline hkPtrAndInt(PTYPE* pntr, ITYPE i = 0) : m_ptrAndInt(reinterpret_cast<uintptr_t>(pntr) | static_cast<uintptr_t>(i)) {}
    __forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~static_cast<uintptr_t>(MASK)); }
    __forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
    __forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<uintptr_t>(e) | getInt(); }

    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline hkSlot(SlotList& slots, void* object, const char* name) : m_next(slots.getPtr()), m_object(object)
    {
        // Replaces the head of the list with this slot, keeping the list's flag bits.
        slots.setPtr(this);
    }
    __forceinline virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        template <typename TYPE>
        __forceinline Slot(SlotList& _slots, TYPE* object, const char* name) : hkSlot(_slots, object, name) {}
        virtual ~Slot() {}
        virtual void call(P0 p0, P1 p1) = 0;
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        __forceinline void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(MemberSlot)); }

        __forceinline MemberSlot(SlotList& _slots, TYPE* object, METHOD method, const char* name) : Slot(_slots, object, name), m_method(method) {}

        virtual void call(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        virtual uint32_t matchMethod(const void* methodData, int methodLength) const
        {
            const bool sizeMatch = methodLength == sizeof(METHOD);
            const bool addrMatch = *reinterpret_cast<const METHOD*>(methodData) == m_method;
            return sizeMatch && addrMatch;
        }

        METHOD m_method;
    };

    // Connects a member method to this signal (the SDK's subscribe).
    template <typename TYPE, typename METHOD>
    Slot* hkSignal2_subscribe_hknpProjectileGun(TYPE* object, METHOD method, const char* name)
    {
        return new MemberSlot<TYPE, METHOD>(m_slots, object, method, name);
    }
};

struct hknpEventHandlerInput;
struct hknpEvent;

// src: RTTI (class name)
class __single_inheritance hknpProjectileGun;

typedef hkSignal2<const hknpEventHandlerInput&, const hknpEvent&> SignalType;
typedef void (hknpProjectileGun::*SlotMethod)(const hknpEventHandlerInput&, const hknpEvent&);

template SignalType::Slot* SignalType::hkSignal2_subscribe_hknpProjectileGun<hknpProjectileGun, SlotMethod>(hknpProjectileGun* object, SlotMethod method, const char* name);
}   // namespace ns_hkSignal2_subscribe_hknpProjectileGun

// @f4 0x141f8d250  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpGunProjectile_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hknpGunProjectile_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hknpGunProjectile_hkContainerHeapAllocator_dtor

// @f4 0x141f8d2c0  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_new_hknpProjectileGun {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_MemberSlot_operator_new_hknpProjectileGun()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace ns_hkSignal2_MemberSlot_operator_new_hknpProjectileGun

// @f4 0x141f8d2f0  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_delete_hknpProjectileGun {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_MemberSlot_operator_delete_hknpProjectileGun(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace ns_hkSignal2_MemberSlot_operator_delete_hknpProjectileGun

// @f4 0x141f8d330  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpProjectileGun.h:22
namespace ns_hknpGunProjectile_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hknpGunProjectile_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hknpGunProjectile_operator_delete

// @f4 0x141f8d380  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpProjectileGun.h:118
namespace ns_hknpProjectileGun_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hknpProjectileGun_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hknpProjectileGun_operator_delete

// @f4 0x141f8d3f0
namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_hknpProjectileGun {
extern "C" __declspec(dllimport) void* TlsGetValue(uint32_t tlsIndex);

// Index of the thread-local slot that holds the per-thread memory state.
extern uint32_t hkMemoryRouter_s_memoryRouter;

// Vtable of the slot type.
extern uint8_t hkSlot_vftable;

// Allocator interface: slots 0 and 1 are not called here.
struct hkMemoryAllocator {
    virtual void Reserved0() = 0;
    virtual void* BlockAlloc(int numBytes) = 0;
    virtual void BlockFree(void* ptr, int numBytes) = 0;
};

// Per-thread memory state; the allocator sits at offset 0x58.
struct hkThreadMemoryState {
    uint8_t reserved[0x58];
    hkMemoryAllocator* allocator;
};

struct hkSlot {
    void* vtable;
};

hkSlot* hkSignal2_MemberSlot_scalar_deleting_dtor_hknpEventHandlerInput(hkSlot* self, uint8_t freeMemory)
{
    self->vtable = &hkSlot_vftable;
    if (freeMemory & 1) {
        hkThreadMemoryState* state = (hkThreadMemoryState*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        state->allocator->BlockFree(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_hknpProjectileGun

// @f4 0x141f8d430
namespace ns_hknpGunProjectile_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpGunProjectile_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hknpGunProjectile_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpGunProjectile_scalar_deleting_dtor

// @f4 0x141f8d490
namespace ns_hknpProjectileGun_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpProjectileGun_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hknpProjectileGun_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x68 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpProjectileGun_scalar_deleting_dtor

// @f4 0x141f8d4f0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpGunProjectile_clearAndDeallocate {
typedef void* Element;

struct hkMemoryAllocator
{
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hknpGunProjectile_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_hknpGunProjectile_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hknpGunProjectile_clearAndDeallocate

// @f4 0x141f8d550  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hknpGunProjectile_pushBack {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_hknpGunProjectile_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_hknpGunProjectile_pushBack(Allocator& alloc, const Element& t) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(alloc,this,sizeof(Element));
 ConstructWithCopy(data+count,1,t);
 ++count;
}
}   // namespace ns_hkArrayBase_hknpGunProjectile_pushBack

// @f4 0x141f8d5b0  Havok/common/base/types/hkSignalSlots.hxx:58
struct Object
{
    void hkSignal2_MemberSlot_call_hknpProjectileGun();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object::hkSignal2_MemberSlot_call_hknpProjectileGun()
{
    callback(context);
}

// @f4 0x141f8d5c0  Havok/common/base/container/array/hkarray.inl:90
// src: REASONED sets the field to the observed constant.
void hkArrayBase_hknpGunProjectile_clear(uint32_t* fields) {
    fields[2] = 0x0;
}

// @f4 0x141f8d5d0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hknpGunProjectile_hkContainerHeapAllocator_clearAndDeallocate {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hknpGunProjectile_hkContainerHeapAllocator_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hknpGunProjectile_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141f8d6b0  Havok/common/base/types/hkSignalSlots.hxx:61
int hkSignal2_MemberSlot_matchMethod_hknpProjectileGun(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}

// @f4 0x141f8d6d0  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpProjectileGun.h:142
// Empty stub: returns immediately without touching any state.
void hknpProjectileGun_onGunFired() {
}

// @f4 0x141f8d6e0  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpProjectileGun.h:87
struct Obj { char pad[16]; unsigned char f; void hknpGunProjectile_onHit(void*, const void*); };
void Obj::hknpGunProjectile_onHit(void*, const void*) { f |= 2; }

// @f4 0x141f8d6f0  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpProjectileGun.h:90
// Empty stub: returns immediately without touching any state.
void hknpGunProjectile_onUpdate() {
}

// @f4 0x141f8d700  Havok/common/base/types/hkBaseTypes.h:799
// Sets the given bits in a flags byte.
void hkFlags_hknpGunProjectile_Flags_unsigned_char_orWith(unsigned char *flags, unsigned char bits)
{
    *flags |= bits;
}

// @f4 0x141f8d710  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hknpGunProjectile_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hknpGunProjectile_hkContainerHeapAllocator_pushBack
