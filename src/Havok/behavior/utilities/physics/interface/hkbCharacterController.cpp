// Functions of Havok/behavior/utilities/physics/interface/hkbCharacterController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

class hkbCharacterController;
// @f4 0x141a8a000  Havok/behavior/utilities/physics/interface/hkbCharacterController.cpp:20
struct hkbPhysicsInterface
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThisReferencedObject() = 0;
    virtual void createRagdollInterface() = 0;
    virtual void createCharacterController() = 0;
    virtual void createRagdollController() = 0;
    virtual void isRigidBodyInWorld() = 0;
    virtual void isCollisionEnabled() = 0;
    virtual void getGravity(__m128* out) = 0;
};

hkbPhysicsInterface* hkbContext_getPhysicsInterface(void* arg);

void hkbCharacterController_applyVelocityModifiers(hkbCharacterController* unused, void* context, void* currentOutput, __m128* desiredVelocity,
                   float gravityBlendFactor, float timestep, __m128* newVelocityOut)
{
    hkbPhysicsInterface* object = hkbContext_getPhysicsInterface(context);
    __m128 gravity;
    object->getGravity(&gravity);
    gravityBlendFactor *= timestep;
    __m128 scale = _mm_load_ss(&gravityBlendFactor);
    scale = _mm_shuffle_ps(scale, scale, 0);
    *newVelocityOut =_mm_add_ps(_mm_mul_ps(scale, gravity), *desiredVelocity);
}
