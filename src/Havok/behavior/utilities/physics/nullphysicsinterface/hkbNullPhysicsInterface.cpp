// Functions of Havok/behavior/utilities/physics/nullphysicsinterface/hkbNullPhysicsInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "types/hkbPhysicsInterface.h"
#include "types/hkbNullPhysicsInterface.h"

// @f4 0x141f518d0  Havok/behavior/utilities/physics/nullphysicsinterface/hkbNullPhysicsInterface.cpp:20
namespace ns_hkbNullPhysicsInterface_createRagdollInterface {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkbNullPhysicsInterface_createRagdollInterface();
};

int BGSActionData::hkbNullPhysicsInterface_createRagdollInterface() {
    return 0;
}
}   // namespace ns_hkbNullPhysicsInterface_createRagdollInterface

// @f4 0x141f518e0  Havok/behavior/utilities/physics/nullphysicsinterface/hkbNullPhysicsInterface.cpp:21
namespace ns_hkbNullPhysicsInterface_createCharacterController {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkbNullPhysicsInterface_createCharacterController();
};

int BGSActionData::hkbNullPhysicsInterface_createCharacterController() {
    return 0;
}
}   // namespace ns_hkbNullPhysicsInterface_createCharacterController

// @f4 0x141f518f0  Havok/behavior/utilities/physics/nullphysicsinterface/hkbNullPhysicsInterface.cpp:22
// returns 0 (shared stub, caller unknown)
int hkbNullPhysicsInterface_createRagdollController() {
    return 0;
}

// @f4 0x141f51900  Havok/behavior/utilities/physics/nullphysicsinterface/hkbNullPhysicsInterface.cpp:28
unsigned char* hkbNullPhysicsInterface_castRay(const void* context, unsigned char* value)
{
    *value = 0;
    return value;
}

// @f4 0x141f51910  Havok/behavior/utilities/physics/nullphysicsinterface/hkbNullPhysicsInterface.cpp:29
unsigned char* hkbNullPhysicsInterface_castRay_uint(const void* context, unsigned char* value)
{
    *value = 0;
    return value;
}

// @f4 0x141f51920  Havok/behavior/utilities/physics/nullphysicsinterface/hkbNullPhysicsInterface.cpp:30
// Empty stub: returns immediately without touching any state.
void hkbNullPhysicsInterface_getNearbyRigidBodies() {
}

// @f4 0x141f51930  Havok/behavior/utilities/physics/nullphysicsinterface/hkbNullPhysicsInterface.cpp:36
unsigned char* hkbNullPhysicsInterface_isRigidBodyInWorld(const void* context, unsigned char* value)
{
    *value = 0;
    return value;
}

// @f4 0x141f51940  Havok/behavior/utilities/physics/nullphysicsinterface/hkbNullPhysicsInterface.cpp:42
unsigned char* hkbNullPhysicsInterface_isCollisionEnabled(const void* context, unsigned char* value)
{
    *value = 0;
    return value;
}

// @f4 0x141f51950  Havok/behavior/utilities/physics/nullphysicsinterface/hkbNullPhysicsInterface.cpp:43
namespace ns_hkbNullPhysicsInterface_getGravity {
class hkVector4f { public: __m128 quad; };
class hkbNullPhysicsInterface { public: virtual void getGravity(hkVector4f& gravityOut) const; };
// src: PC_PDB_2019 0x141f51950
void hkbNullPhysicsInterface::getGravity(hkVector4f& gravityOut) const { gravityOut.quad = _mm_setzero_ps(); }
}   // namespace ns_hkbNullPhysicsInterface_getGravity

// @f4 0x141f51960  Havok/behavior/utilities/physics/nullphysicsinterface/hkbNullPhysicsInterface.cpp:44
// Empty stub: returns immediately without touching any state.
void hkbNullPhysicsInterface_step() {
}

// @f4 0x141f51970  Havok/behavior/utilities/physics/nullphysicsinterface/hkbNullPhysicsInterface.cpp:50




// The null physics interface has no bodies: every center of mass is the origin.
// src: PC_PDB_2019 0x141f51970
void hkbNullPhysicsInterface::getRigidBodyCenterOfMassImpl(hkReferencedObject*, hkVector4f& comOut) const
{
    comOut.m_quad = _mm_setzero_ps();
}

// @f4 0x141f51980  Havok/behavior/utilities/physics/nullphysicsinterface/hkbNullPhysicsInterface.cpp:51
// Empty stub: returns immediately without touching any state.
void hkbNullPhysicsInterface_setRigidBodyTransformImpl() {
}

// @f4 0x141f51990  Havok/behavior/utilities/physics/nullphysicsinterface/hkbNullPhysicsInterface.cpp:52
extern __m128 g_vectorfConstants_32_m128_f32_0;
extern __m128 g_vectorfConstants_3_m128_f32_0;

void hkbNullPhysicsInterface_getRigidBodyTransformImpl(void* unused, void* unused2, __m128* out)
{
    out[0] = _mm_setzero_ps();
    out[1] = g_vectorfConstants_32_m128_f32_0;
    out[2] = g_vectorfConstants_3_m128_f32_0;
}

// @f4 0x141f519c0  Havok/behavior/utilities/physics/nullphysicsinterface/hkbNullPhysicsInterface.cpp:53
extern __m128 g_vectorfConstants_32_m128_f32_0;
extern __m128 g_vectorfConstants_3_m128_f32_0;

void hkbNullPhysicsInterface_getRigidBodyFutureTransformImpl(void* unused1, void* unused2, void* unused3, __m128* out)
{
    out[0] = _mm_setzero_ps();
    out[1] = g_vectorfConstants_32_m128_f32_0;
    out[2] = g_vectorfConstants_3_m128_f32_0;
}

// @f4 0x141f519f0  Havok/behavior/utilities/physics/nullphysicsinterface/hkbNullPhysicsInterface.cpp:54
namespace ns_hkbNullPhysicsInterface_getRigidBodyLocalFrameImpl {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkbNullPhysicsInterface_getRigidBodyLocalFrameImpl();
};

int BGSActionData::hkbNullPhysicsInterface_getRigidBodyLocalFrameImpl() {
    return 0;
}
}   // namespace ns_hkbNullPhysicsInterface_getRigidBodyLocalFrameImpl

// @f4 0x141f51a00  Havok/behavior/utilities/physics/nullphysicsinterface/hkbNullPhysicsInterface.cpp:55
// Empty stub: returns immediately without touching any state.
void hkbNullPhysicsInterface_setRigidBodyAngularVelocityImpl() {
}

// @f4 0x141f51a10  Havok/behavior/utilities/physics/nullphysicsinterface/hkbNullPhysicsInterface.cpp:56
namespace ns_hkbNullPhysicsInterface_getRigidBodyAngularVelocityImpl {
struct hkVector4f
{
    __m128 m_quad;
};

class hkReferencedObject;

class hkbPhysicsInterface
{
public:
    virtual ~hkbPhysicsInterface();
    virtual void getRigidBodyLinearVelocityImpl(hkReferencedObject* rigidBody, hkVector4f& linearVelocityOut) const = 0;
};

class hkbNullPhysicsInterface : public hkbPhysicsInterface
{
public:
    virtual void getRigidBodyLinearVelocityImpl(hkReferencedObject* rigidBody, hkVector4f& linearVelocityOut) const;
};

// The null physics interface has no bodies: every linear velocity is zero.
// src: PC_PDB_2019 0x141f51a10
void hkbNullPhysicsInterface::getRigidBodyLinearVelocityImpl(hkReferencedObject*, hkVector4f& angularVelocityOut) const
{
    angularVelocityOut.m_quad = _mm_setzero_ps();
}
}   // namespace ns_hkbNullPhysicsInterface_getRigidBodyAngularVelocityImpl

// @f4 0x141f51a20  Havok/behavior/utilities/physics/nullphysicsinterface/hkbNullPhysicsInterface.cpp:57
// Empty stub: returns immediately without touching any state.
void hkbNullPhysicsInterface_setRigidBodyLinearVelocityImpl() {
}

// @f4 0x141f51a30  Havok/behavior/utilities/physics/nullphysicsinterface/hkbNullPhysicsInterface.cpp:58
namespace ns_hkbNullPhysicsInterface_getRigidBodyLinearVelocityImpl {
struct hkVector4f
{
    __m128 m_quad;
};

class hkReferencedObject;

class hkbPhysicsInterface
{
public:
    virtual ~hkbPhysicsInterface();
};

class hkbNullPhysicsInterface : public hkbPhysicsInterface
{
public:
    virtual void getRigidBodyLinearVelocityImpl(hkReferencedObject* rigidBody, hkVector4f& vectorOut) const;
};

// Another zero-vector getter of the null physics interface. The 2019 symbols give this address the same name and
// declaration as 0x141f51a10 (getRigidBodyLinearVelocityImpl), so it keeps its address name here.
void hkbNullPhysicsInterface::getRigidBodyLinearVelocityImpl(hkReferencedObject*, hkVector4f& linearVelocityOut) const
{
    linearVelocityOut.m_quad = _mm_setzero_ps();
}
}   // namespace ns_hkbNullPhysicsInterface_getRigidBodyLinearVelocityImpl

// @f4 0x141f51a40  Havok/behavior/utilities/physics/nullphysicsinterface/hkbNullPhysicsInterface.cpp:59
int hkbNullPhysicsInterface_getRigidBodyTypeImpl()
{
    return -1;
}

// @f4 0x141f51a50  Havok/behavior/utilities/physics/nullphysicsinterface/hkbNullPhysicsInterface.cpp:61
// Empty stub: returns immediately without touching any state.
void hkbNullPhysicsInterface_setRigidBodyTypeImpl() {
}

// @f4 0x141f51a60  Havok/behavior/utilities/physics/nullphysicsinterface/hkbNullPhysicsInterface.cpp:63
namespace ns_hkbNullPhysicsInterface_getRigidBodyCollisionFilterInfoImpl {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkbNullPhysicsInterface_getRigidBodyCollisionFilterInfoImpl();
};

int BGSActionData::hkbNullPhysicsInterface_getRigidBodyCollisionFilterInfoImpl() {
    return 0;
}
}   // namespace ns_hkbNullPhysicsInterface_getRigidBodyCollisionFilterInfoImpl

// @f4 0x141f51a70  Havok/behavior/utilities/physics/nullphysicsinterface/hkbNullPhysicsInterface.cpp:64
// Empty stub: returns immediately without touching any state.
void hkbNullPhysicsInterface_setRigidBodyCollisionFilterInfoImpl() {
}

// @f4 0x141f51a80  Havok/behavior/utilities/physics/nullphysicsinterface/hkbNullPhysicsInterface.cpp:65
// Empty stub: returns immediately without touching any state.
void hkbNullPhysicsInterface_disableRigidBodyCollisionImpl() {
}

// @f4 0x141f51a90  Havok/behavior/utilities/physics/nullphysicsinterface/hkbNullPhysicsInterface.cpp:66
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* hkbNullPhysicsInterface_getRigidBodyPropertyImpl(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    return apArg2;
}

// @f4 0x141f51ab0  Havok/behavior/utilities/physics/nullphysicsinterface/hkbNullPhysicsInterface.cpp:67
// Empty stub: returns immediately without touching any state.
void hkbNullPhysicsInterface_setRigidBodyPropertyImpl() {
}

// @f4 0x141f51ac0  Havok/behavior/utilities/physics/nullphysicsinterface/hkbNullPhysicsInterface.cpp:68
namespace ns_hkbNullPhysicsInterface_createConstraintImpl {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkbNullPhysicsInterface_createConstraintImpl();
};

int BGSActionData::hkbNullPhysicsInterface_createConstraintImpl() {
    return 0;
}
}   // namespace ns_hkbNullPhysicsInterface_createConstraintImpl

// @f4 0x141f51ad0  Havok/behavior/utilities/physics/nullphysicsinterface/hkbNullPhysicsInterface.cpp:69
// Empty stub: returns immediately without touching any state.
void hkbNullPhysicsInterface_removeConstraintImpl() {
}

// @f4 0x141f51ae0  Havok/behavior/utilities/physics/nullphysicsinterface/hkbNullPhysicsInterface.cpp:75
// Empty stub: returns immediately without touching any state.
void hkbNullPhysicsInterface_lock() {
}

// @f4 0x141f51af0  Havok/behavior/utilities/physics/nullphysicsinterface/hkbNullPhysicsInterface.cpp:76
// Empty stub: returns immediately without touching any state.
void hkbNullPhysicsInterface_unlock() {
}
