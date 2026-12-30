// Functions of bshavok/bhkCharacterController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <math.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <emmintrin.h>
#include "shared/hknpThreadSafetyCheck.h"
#include "hknpCollisionTypes.h"

// @f4 0x141d99310  bshavok/bhkCharacterController.cpp:2494
// src: reasoned - clamps a sensor range against a bounds component.


struct Vtbl;

struct Obj
{
    Vtbl* m_vtbl;
    char m_pad[0x328 - 8];
    float m_range;
};

struct Vtbl
{
    void* m_unused[0x33];
    void (*m_getBounds)(Obj* self, __m128* out, bool flag);
};

extern "C" __declspec(align(16)) const float hkVector4fComparison_maskToComparison_16_bhkCharacterController[4];
extern "C" const float fHk2BSScaleSC_bhkCharacterController;

float bhkCharacterController_GetFallDistance(Obj* self)
{
    if (0.0f == self->m_range)
        return 0.0f;

    __m128 bounds;
    self->m_vtbl->m_getBounds(self, &bounds, true);

    __m128 v = _mm_and_ps(_mm_load_ps(hkVector4fComparison_maskToComparison_16_bhkCharacterController), bounds);
    v = _mm_or_ps(_mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 0, 3, 2)), v);
    v = _mm_or_ps(_mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 3, 0, 1)), v);

    float result = self->m_range - _mm_cvtss_f32(v) * fHk2BSScaleSC_bhkCharacterController;

    if (result > 0.0f)
        return result;

    return 0.0f;
}

// @f4 0x141d997a0  bshavok/bhkCharacterController.cpp:2433
// The world bounding sphere of a scene graph object.
struct NiBound
{
    NiPoint3 center;
    float radius;
};

class NiAVObject
{
public:
    char m_pad[0xb0];
    NiBound worldBound;  // +0xb0
};

// Holds the distance from a point to the edge of an object's bound.
class BoundDistanceTracker
{
public:
    void UpdateDistance(const NiPoint3& point, const NiAVObject* object);

    char m_pad[0x37c];
    float distanceToBound;  // +0x37c
};

// src: reasoned name. Stores how far the point lies outside the object's world bound (0 when inside).
void BoundDistanceTracker::UpdateDistance(const NiPoint3& point, const NiAVObject* object)
{
    if (object)
    {
        float dx = point.x - object->worldBound.center.x;
        float dy = point.y - object->worldBound.center.y;
        float dz = point.z - object->worldBound.center.z;
        float distance = sqrtf(dx * dx + dy * dy + dz * dz) - object->worldBound.radius;
        distanceToBound = distance > 0.0f ? distance : 0.0f;
    }
}

// @f4 0x141d9a7a0  bshavok/bhkCharacterController.cpp:1716
// Keeps the strongest impulse: when the new magnitude beats the stored one (+0x30C), stores it with its time (+0x310).
void bhkCharacterController_SetRotationModifier(char* object, float impulse, float time)
{
    if (fabsf(impulse) > fabsf(*reinterpret_cast<float*>(object + 0x30C))) {
        *reinterpret_cast<float*>(object + 0x30C) = impulse;
        *reinterpret_cast<float*>(object + 0x310) = time;
    }
}

// @f4 0x141d9a7e0  bshavok/bhkCharacterController.cpp:1730
extern float real_3d4ccccd;

struct Object
{
    uint8_t unknown000[0x30c];
    float unknown30c;
    float unknown310;
};

float bhkCharacterController_ApplyRotationModifier(Object* object, float value, float delta)
{
    float remaining = object->unknown310;
    if (remaining > 0.0f)
    {
        float step;
        if (delta < remaining)
            step = delta;
        else
            step = remaining;
        float position = object->unknown30c;
        remaining -= delta;
        float result = position * step + value;
        position -= real_3d4ccccd;
        object->unknown310 = remaining;
        object->unknown30c = position;
        return result;
    }
    else
    {
        object->unknown30c = 0.0f;
        return value;
    }
}

// @f4 0x141d9a940  bshavok/bhkCharacterController.cpp:3421
// Movement update step of a Havok-side controller object (bhk code area; class and name unknown, so the class here is
// a descriptive stand-in and the function keeps its placeholder name). Clamps the speed and notifies the listener.

extern const float real_3f800000;

struct CharacterControllerListener;

struct CharacterController
{
    bool bhkCharacterController_CalculatePitchAndRoll();
    bool IsForced() const { return (flags >> 1) & 1; }

    char unk000[0x268];
    CharacterControllerListener* listener;      // 268
    char unk270[0x300 - 0x270];
    uint32_t flags;                             // 300
    char unk304[0x314 - 0x304];
    float timer;                                // 314
    char unk318[0x334 - 0x318];
    float velocityX;                            // 334
    float velocityY;                            // 338
    float speed;                                // 33c
    char unk340[0x43f - 0x340];
    bool active;                                // 43f
};

struct CharacterControllerListener
{
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void OnUpdate(CharacterController* controller);
};

bool CharacterController::bhkCharacterController_CalculatePitchAndRoll()
{
    if ((timer > 0.0f && active) || IsForced()) {
        if ((flags & 0x6000000) || velocityX != 0.0f || velocityY != 0.0f) {
            speed = speed < real_3f800000 ? speed : real_3f800000;
            listener->OnUpdate(this);
            return true;
        }
    }
    return false;
}

// @f4 0x141d9a9d0  bshavok/bhkCharacterController.cpp:2144
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_bhkCharacterController_ApplyRotation {
// The unit's copies of Havok's SSE Newton-step constants (3.0f and 0.5f in each lane).
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

extern const __m128 xmm_000000000000000000000000bf800000;   // (-1, 0, 0, 0): the pitch axis
extern const __m128 xmm_0000000000000000bf80000000000000;   // (0, -1, 0, 0): the roll axis

// src: PC_PDB_2019 0x141d9a9d0
// bhkCharacterController::ApplyRotation(arRotZ, abForceWarp) (BSHavok/bhkCharacterController.cpp): with any of the
// orientation flags set, replaces the rotation of the controller's transform by the normalized quaternion, adds the
// pitch and roll angles when their flags are set, and writes the transform back.

// hkRotationf::setAxisAngle(axis, angle) (not bound in the symbol map)
void hkRotationf_setAxisAngle_float(hkRotationf* apThis, const hkVector4f& arAxis, hkFloat32 afAngle);

// src: PC_PDB_2019 (bhkCharacterController, reduced; virtual slots 55 and 73 read and write the transform)
class bhkCharacterController
{
public:
    // Reasoned names for the flag groups tested here.
    enum
    {
        kOrientationFlags = 0x46020001,
        kPitchFlags = 0x02020000,
        kRollFlags = 0x04020000
    };

    virtual ~bhkCharacterController();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void GetTransformImpl(hkTransformf& arTransform) const;
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void SetTransformImpl(const hkTransformf& arTransform, bool abForceWarp);

    void ApplyRotation(const hkQuaternionf& arRotZ, bool abForceWarp);

    char unk008[0x300 - 0x8];
    unsigned int iFlags;        // 300
    char unk304[0x334 - 0x304];
    float fPitchAngle;          // 334
    float fRollAngle;           // 338
};

void bhkCharacterController::ApplyRotation(const hkQuaternionf& arRotZ, bool abForceWarp)
{
    if (iFlags & kOrientationFlags)
    {
        hkQuaternionf hkrot = arRotZ;
        hkrot.normalize();
        hkTransformf hkt;
        GetTransformImpl(hkt);
        hkt.getRotation().set(hkrot);
        if ((iFlags & kPitchFlags) && fPitchAngle != 0.0f)
        {
            hkVector4f kAxis;
            kAxis.m_quad = xmm_000000000000000000000000bf800000;
            hkRotationf kPitch;
            hkRotationf_setAxisAngle_float(&kPitch, kAxis, fPitchAngle);
            hkt.getRotation().mul(kPitch);
        }
        if ((iFlags & kRollFlags) && fRollAngle != 0.0f)
        {
            hkVector4f kAxis;
            kAxis.m_quad = xmm_0000000000000000bf80000000000000;
            hkRotationf kRoll;
            hkRotationf_setAxisAngle_float(&kRoll, kAxis, fRollAngle);
            hkt.getRotation().mul(kRoll);
        }
        SetTransformImpl(hkt, abForceWarp);
    }
}
}   // namespace ns_bhkCharacterController_ApplyRotation
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141d9c330  bshavok/bhkCharacterController.cpp:2794
namespace ns_bhkCharacterController_HandleBumpedObject {
extern float bhkCharacterController_fMoveLimitMass;





class hknpBSWorld
{
public:
	char reserved00[0x20];
	hknpBody* m_bodies;
	char reserved28[0xe0 - 0x28];
	hknpMotion* m_motions;
	char reservede8[0x690 - 0xe8];
	hknpThreadSafetyCheck m_threadSafetyCheck;
};

struct bhkWorld
{
	char reserved00[0x60];
	struct WorldPointer
	{
		hknpBSWorld* m_pntr;
	} spWorldNP;
};

class bhkNPCollisionObject;
class bhkCharacterController;

struct hknpCharacterObjectInteractionEvent
{
	hkVector4f m_position;
	hkVector4f m_normal;
	float m_objectImpulse;
	float m_timestep;
	float m_projectedVelocity;
	float m_objectMassInv;
	hknpBodyId m_bodyId;
	char reserved34[0x40 - 0x34];
};

struct hknpCharacterObjectInteractionResult
{
	hkVector4f m_objectImpulse;
	hkVector4f m_impulsePosition;
};

class bhkICharOrientationController
{
public:
	virtual void ReservedVirtual00();
	virtual void ReservedVirtual01();
	virtual void ReservedVirtual02();
	virtual void ReservedVirtual03();
	virtual void ReservedVirtual04();
	virtual void AdjustMovingBumpedObjectImpl(bhkCharacterController* controller, const hkVector4f* position, float magnitude, hkVector4f* impulse);
};

class bhkNPCollisionObject
{
public:
	static bhkNPCollisionObject* Getbhk(const hknpBSWorld* world, const hknpBodyId& bodyId);
};

namespace BSCRC32
{
	void GenerateCRC(unsigned int& result, unsigned int value, unsigned int seed);
}

struct ScatterEntry
{
	unsigned int key;
	float value;
	ScatterEntry* next;
};

struct ScatterTable
{
	unsigned int reserved00;
	unsigned int size;
	unsigned long long reserved08;
	ScatterEntry* pTerminator;
	unsigned long long reserved18;
	ScatterEntry* pTable;
};

static bool GetAtInner(ScatterTable& expirationTable, unsigned int bodyKey, float& outVal)
{
	unsigned int expirationHash;
	BSCRC32::GenerateCRC(expirationHash, bodyKey, 0);
	ScatterEntry* foundEntry = nullptr;
	if (expirationTable.pTable != nullptr)
	{
		ScatterEntry* entry = &expirationTable.pTable[expirationHash & (expirationTable.size - 1)];
		if (entry != nullptr && entry->next != nullptr)
		{
			do
			{
				if (entry->key == bodyKey)
				{
					foundEntry = entry;
					break;
				}
				entry = entry->next;
			} while (entry != nullptr && entry != expirationTable.pTerminator);
		}
	}
	const bool bFound = (foundEntry != nullptr);
	if (bFound & bFound)
		outVal = foundEntry->value;
	return bFound;
}

struct NiPointerRef
{
	bhkNPCollisionObject* m_pObject;
};

struct ControllerFlags
{
	unsigned int reservedLow : 3;
	unsigned int adjustBumpedObject : 1;
	unsigned int reservedHigh : 28;
};

class bhkCharacterController
{
public:
	virtual void ReservedVirtual00();
	virtual void ReservedVirtual01();
	virtual void ReservedVirtual02();
	virtual void ReservedVirtual03();
	virtual void ReservedVirtual04();
	virtual void ReservedVirtual05();
	virtual void ReservedVirtual06();
	virtual void ReservedVirtual07();
	virtual void ReservedVirtual08();
	virtual void ReservedVirtual09();
	virtual void ReservedVirtual0a();
	virtual void ReservedVirtual0b();
	virtual void ReservedVirtual0c();
	virtual void ReservedVirtual0d();
	virtual void ReservedVirtual0e();
	virtual void ReservedVirtual0f();
	virtual void ReservedVirtual10();
	virtual void ReservedVirtual11();
	virtual void ReservedVirtual12();
	virtual void ReservedVirtual13();
	virtual void ReservedVirtual14();
	virtual void ReservedVirtual15();
	virtual void ReservedVirtual16();
	virtual void ReservedVirtual17();
	virtual void ReservedVirtual18();
	virtual void ReservedVirtual19();
	virtual void ReservedVirtual1a();
	virtual void ReservedVirtual1b();
	virtual void ReservedVirtual1c();
	virtual void ReservedVirtual1d();
	virtual void ReservedVirtual1e();
	virtual void ReservedVirtual1f();
	virtual void ReservedVirtual20();
	virtual void ReservedVirtual21();
	virtual void ReservedVirtual22();
	virtual void ReservedVirtual23();
	virtual void ReservedVirtual24();
	virtual void ReservedVirtual25();
	virtual void ReservedVirtual26();
	virtual void ReservedVirtual27();
	virtual void ReservedVirtual28();
	virtual void ReservedVirtual29();
	virtual void ReservedVirtual2a();
	virtual void ReservedVirtual2b();
	virtual void ReservedVirtual2c();
	virtual void ReservedVirtual2d();
	virtual void ReservedVirtual2e();
	virtual void ReservedVirtual2f();
	virtual void ReservedVirtual30();
	virtual void ReservedVirtual31();
	virtual void ReservedVirtual32();
	virtual void ReservedVirtual33();
	virtual void ReservedVirtual34();
	virtual void ReservedVirtual35();
	virtual void ReservedVirtual36();
	virtual void ReservedVirtual37();
	virtual void ReservedVirtual38();
	virtual void ReservedVirtual39();
	virtual void ReservedVirtual3a();
	virtual void ReservedVirtual3b();
	virtual void ReservedVirtual3c();
	virtual void ReservedVirtual3d();
	virtual void ReservedVirtual3e();
	virtual void ReservedVirtual3f();
	virtual bhkWorld* GetWorldImpl();
	void SetBumpedBody(bhkNPCollisionObject* bumpedBody);
	void HandleBumpedObject(const hknpCharacterObjectInteractionEvent& arInput, hknpCharacterObjectInteractionResult& arOutput);

	char reserved08[0x268 - 0x08];
	bhkICharOrientationController* pOrientationCtrl;
	char reserved270[0x300 - 0x270];
	unsigned int iFlags;
	char reserved304[0x390 - 0x304];
	NiPointerRef spSupportBody;
	float fBumpedForce;
	char reserved39c[0x3b0 - 0x39c];
	char reserved3b0[8];
	ScatterTable BumpedBodyIdExpirationTable;
};

bool BSTScatterTableKernel_SetAt_float_NoOpPreviousValueFunctor(void* table, ScatterEntry* entries, unsigned int hash, unsigned int* key, float* value, void* functor);
void BSTScatterTableBase_Rehash_uint_float(void* table);

// src: PC_PDB_2019 0x141d9c330
void bhkCharacterController::HandleBumpedObject(const hknpCharacterObjectInteractionEvent& arInput, hknpCharacterObjectInteractionResult& arOutput)
{
	bhkWorld* world = GetWorldImpl();
	hknpBSWorld* npWorld = world->spWorldNP.m_pntr;
	int bodyId = arInput.m_bodyId.m_value;

	npWorld->m_threadSafetyCheck.acquireReadAccess();
	const hknpBody* body = &npWorld->m_bodies[bodyId];
	npWorld->m_threadSafetyCheck.releaseReadAccess();

	int motionId = body->m_motionId.m_value;

	npWorld->m_threadSafetyCheck.acquireReadAccess();
	const hknpMotion* motion = &npWorld->m_motions[motionId];
	npWorld->m_threadSafetyCheck.releaseReadAccess();

	__m128 inverseInertia = _mm_castsi128_ps(_mm_unpacklo_epi16(_mm_setzero_si128(), _mm_castpd_si128(_mm_load_sd((const double*)motion->m_inverseInertia))));
	__m128 inverseMass = _mm_shuffle_ps(inverseInertia, inverseInertia, 0xff);
	unsigned int collisionFilterInfo = body->m_collisionFilterInfo;
	__m128 massReciprocal = _mm_rcp_ps(inverseMass);
	__m128 equalsZero = _mm_cmpeq_ps(_mm_setzero_ps(), inverseMass);
	__m128 objectMass = _mm_andnot_ps(equalsZero, _mm_mul_ps(_mm_sub_ps(*(__m128*)hkMath::hkSse_floatTwo, _mm_mul_ps(massReciprocal, inverseMass)), massReciprocal));

	__m128 impulseSquared = _mm_mul_ps(arOutput.m_objectImpulse.m_quad, arOutput.m_objectImpulse.m_quad);
	__m128 impulseLengthSquared = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(impulseSquared, impulseSquared, 85), _mm_shuffle_ps(impulseSquared, impulseSquared, 0)), _mm_shuffle_ps(impulseSquared, impulseSquared, 170));
	__m128 impulseRsqrt = _mm_rsqrt_ps(impulseLengthSquared);
	__m128 impulseMagnitude = _mm_andnot_ps(_mm_cmple_ps(impulseLengthSquared, _mm_setzero_ps()), _mm_mul_ps(_mm_mul_ps(_mm_sub_ps(*(__m128*)hkMath::hkSse_floatThree, _mm_mul_ps(_mm_mul_ps(impulseRsqrt, impulseLengthSquared), impulseRsqrt)), _mm_mul_ps(impulseRsqrt, *(__m128*)hkMath::hkSse_floatHalf)), impulseLengthSquared));
	bhkNPCollisionObject* bumpedBody = bhkNPCollisionObject::Getbhk(npWorld, arInput.m_bodyId);
	if (!(_mm_cvtss_f32(objectMass) > 0.0f) || _mm_cvtss_f32(objectMass) >= bhkCharacterController_fMoveLimitMass || bumpedBody == nullptr || bumpedBody == spSupportBody.m_pObject)
	{
		arOutput.m_objectImpulse.m_quad = _mm_setzero_ps();
		return;
	}

	float scale = 1.0f;
	switch (collisionFilterInfo & 0x7f)
	{
	case 6:
		scale = 0.0f;
		break;
	case 10:
		if (_mm_cvtss_f32(objectMass) > bhkCharacterController_fMoveLimitMass * 0.5f)
			scale = 0.1f;
		break;
	case 14:
		scale = 0.1f;
		break;
	default:
		break;
	}

	bool adjustBumpedObject = (iFlags >> 3) & 1;
	if (adjustBumpedObject)
		pOrientationCtrl->AdjustMovingBumpedObjectImpl(this, &arInput.m_position, _mm_cvtss_f32(impulseMagnitude), &arOutput.m_objectImpulse);

	float scaledMagnitude = _mm_cvtss_f32(impulseMagnitude) * scale;
	arOutput.m_objectImpulse.m_quad = _mm_mul_ps(_mm_set_ps1(scale), arOutput.m_objectImpulse.m_quad);

	if (scaledMagnitude > fBumpedForce)
	{
		fBumpedForce = scaledMagnitude;
		SetBumpedBody(bumpedBody);
	}

	ScatterTable& expirationTable = BumpedBodyIdExpirationTable;
	float foundVal = 0.0f;
	if (GetAtInner(expirationTable, (unsigned int)body->m_id.m_value, foundVal) && foundVal == 3.402823466e38f)
		arOutput.m_objectImpulse.m_quad = _mm_setzero_ps();

	{
		struct NoOpPreviousValueFunctor
		{
		};
		NoOpPreviousValueFunctor functor;
		float expirationValue = 3.402823466e38f;
		unsigned int storedKey = (unsigned int)body->m_id.m_value;
		unsigned int insertHash;
		BSCRC32::GenerateCRC(insertHash, storedKey, 0);
		unsigned int hashCopy = insertHash;
		while (!BSTScatterTableKernel_SetAt_float_NoOpPreviousValueFunctor(&expirationTable, expirationTable.pTable, hashCopy, &storedKey, &expirationValue, &functor))
			BSTScatterTableBase_Rehash_uint_float(&expirationTable);
	}
}
}   // namespace ns_bhkCharacterController_HandleBumpedObject

// @f4 0x141d9dd50  bshavok/bhkCharacterController.cpp:3339
struct bhkCharacterController_IntegrateStep_Struct {
    void* vtable;
    uint8_t unk08[0x150];
    float unk158;
    uint8_t unk15c[0x24];
    __m128 unk180;
    uint8_t unk190[0x178];
    float unk308;
};

extern "C" void bhkCharacterController_IntegrateStep(bhkCharacterController_IntegrateStep_Struct* self)
{
    float value = self->unk308;
    if (value > 0.0f) {
        value -= self->unk158;
        self->unk308 = value;
        if (value <= 0.0f) {
            self->unk308 = 0.0f;
            self->unk180 = _mm_setzero_ps();
        }
    }
    void** vtable = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(bhkCharacterController_IntegrateStep_Struct*)>(vtable[0x3C])(self);
}
