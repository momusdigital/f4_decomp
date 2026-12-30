// Functions of bshavok/bhkQuadOrientationController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <float.h>
#include <emmintrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <intrin.h>
#include <type_traits>
#include "BSSpinLock.h"
#include "shared/Matrix.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "Setting.h"
#include "types/bhkICharOrientationController.h"
#include "enums/BSContainer.h"

// @f4 0x141e168c0  bshavok/bhkQuadOrientationController.cpp:633
namespace ns_bhkQuadOrientationController_SetSizeImpl {
class bhkQuadOrientationController;

// src: RTTI (slot 1 of bhkQuadOrientationController's vtable); the function's name is not known. It does nothing (an empty virtual function).
void bhkQuadOrientationController_SetSizeImpl(bhkQuadOrientationController* object)
{
}
}   // namespace ns_bhkQuadOrientationController_SetSizeImpl

// @f4 0x141e168d0  bshavok/bhkQuadOrientationController.cpp:170

// Four floats in one 16-byte record.  src: reasoned name
struct Vec4 {
    float x;  // 0x00
    float y;  // 0x04
    float z;  // 0x08
    float w;  // 0x0c
};

// The block of vectors being updated: four results, then four offsets.
// src: reasoned name
struct UpdateTarget {
    unsigned char unknown00[0x10];  // 0x00
    Vec4 results[4];                // 0x10
    Vec4 offsets[4];                // 0x50
};

// The object the transform is taken from.  src: reasoned name
struct GameObject {
    void** vtbl;                 // 0x000
    unsigned char unknown08[0x41c];
    float field424;              // 0x424
};

extern "C" void* bhkCharacterController_GetShape(GameObject* obj);
extern "C" void hkVector4f_setTransformedPos_hkTransformf(float* out, float* matrix, float* vector);

typedef void (*TransformFn)(GameObject*, Matrix*);

// Transforms the four offset vectors by the object's current transform and shifts
// their third component by the object's scale.  src: reasoned name
void UpdateVectors(UpdateTarget* target, GameObject* obj)
{
    if (!bhkCharacterController_GetShape(obj))
        return;
    __declspec(align(16)) Matrix matrix;
    ((TransformFn)obj->vtbl[0x1b8 / sizeof(void*)])(obj, &matrix);
    for (int i = 0; i < 4; ++i) {
        __m128 v = _mm_set_ps(0.0f, obj->field424, 0.0f, 0.0f);
        v = _mm_add_ps(v, *(const __m128*)&target->offsets[i]);
        hkVector4f_setTransformedPos_hkTransformf((float*)&target->results[i], (float*)&matrix, (float*)&v);
        target->results[i].z += obj->field424;
    }
}

// @f4 0x141e16a50  bshavok/bhkQuadOrientationController.cpp:242
namespace ns_bhkQuadOrientationController_AdjustCastBasedOnSupportImpl {
class bhkCharacterController {
public:
    void GetTransform(hkTransformf& transform) const { m_virtuals->GetTransformImpl(this, transform); }
    float GetStepHeight() const { return fStepHeight; }

private:
    struct Virtuals {
        void (*priorMethods[55])();
        void (*GetTransformImpl)(const bhkCharacterController*, hkTransformf&);
    };

    const Virtuals* m_virtuals;
    unsigned char controllerState[0x424 - sizeof(const Virtuals*)];
    float fStepHeight;
};

class bhkICharOrientationController {
public:
    virtual ~bhkICharOrientationController();

protected:
    virtual int AdjustCastBasedOnSupportImpl(bhkCharacterController& controller, const hkVector4f& position,
                                            hkVector4f& castPosition) = 0;
};

class bhkQuadOrientationController : public bhkICharOrientationController {
private:
    int AdjustCastBasedOnSupportImpl(bhkCharacterController& controller, const hkVector4f& position,
                                    hkVector4f& castPosition) override;
    enum { NUM_SUPPORT_POINTS = 4 };
    hkVector4f SupportQueryPosA_WS[NUM_SUPPORT_POINTS];
    hkVector4f SupportQueryPosA_BS[NUM_SUPPORT_POINTS];
    hkVector4f SupportHeight[NUM_SUPPORT_POINTS];
    unsigned int SupportHeightCount[NUM_SUPPORT_POINTS];
};

// src: PC_PDB_2019 0x141e16a50
int bhkQuadOrientationController::AdjustCastBasedOnSupportImpl(bhkCharacterController& arCharCon,
                                                               const hkVector4f& arContactPosC, hkVector4f& arCastFrom)
{
    hkTransformf transf;
    arCharCon.GetTransform(transf);
    SupportQueryPosA_WS[0].setTransformedPos(transf, SupportQueryPosA_BS[0]);
    SupportQueryPosA_WS[0](2) += arCharCon.GetStepHeight();
    SupportQueryPosA_WS[1].setTransformedPos(transf, SupportQueryPosA_BS[1]);
    SupportQueryPosA_WS[1](2) += arCharCon.GetStepHeight();

    const hkSimdFloat32 firstDistance = arContactPosC.distanceToSquared(SupportQueryPosA_WS[0]);
    const hkSimdFloat32 secondDistance = arContactPosC.distanceToSquared(SupportQueryPosA_WS[1]);
    const bool useSecondPoint = firstDistance.isGreaterEqual(secondDistance) != 0;
    const int index = useSecondPoint;
    arCastFrom = SupportQueryPosA_WS[index];
    return index;
}
}   // namespace ns_bhkQuadOrientationController_AdjustCastBasedOnSupportImpl

// @f4 0x141e16b60  bshavok/bhkQuadOrientationController.cpp:642
class bhkQuadOrientationController;

// src: RTTI (slot 5 of bhkQuadOrientationController's vtable); the function's name is not known. It does nothing (an empty virtual function).
void bhkQuadOrientationController_AdjustMovingBumpedObjectImpl(bhkQuadOrientationController* object)
{
}

// @f4 0x141e16e70  bshavok/bhkQuadOrientationController.cpp:328
struct ObjectElement
{
    float unknown000;
    uint8_t unknown004[0xc];
};

struct Object
{
    uint8_t unknown000[0x18];
    ObjectElement unknown018[1];
};

struct Other
{
    uint8_t unknown000[0x424];
    float unknown424;
};

bool bhkQuadOrientationController_IsContactPointTooHighImpl(Object* object, Other* other, float limit, float value, int32_t index, bool* flag)
{
    float adjusted = value - object->unknown018[index].unknown000 + other->unknown424;
    bool result = false;
    if (adjusted > 0.0f)
    {
        if (adjusted > limit)
            result = true;
        else
            *flag = true;
    }
    return result;
}

// @f4 0x141e16ff0  bshavok/bhkQuadOrientationController.cpp:366
namespace ns_bhkQuadOrientationController_ResetSupportImpl {

class bhkQuadOrientationController : public bhkICharOrientationController
{
private:
    void ResetSupportImpl() override;

    enum { NUM_SUPPORT_POINTS = 4 };
    hkVector4f m_supportSearchPoints[NUM_SUPPORT_POINTS];
    hkVector4f m_localSupportPoints[NUM_SUPPORT_POINTS];
    hkVector4f m_supportPointSums[NUM_SUPPORT_POINTS];
    unsigned int m_supportPointCounts[NUM_SUPPORT_POINTS];
};

// src: PC_PDB_2019 0x141e16ff0
void bhkQuadOrientationController::ResetSupportImpl()
{
    for (int i = 0; i < NUM_SUPPORT_POINTS; ++i)
    {
        m_supportPointSums[i].setAll(FLT_MIN);
        m_supportPointCounts[i] = 0;
    }
}
}   // namespace ns_bhkQuadOrientationController_ResetSupportImpl

// @f4 0x141e17030  bshavok/bhkQuadOrientationController.cpp:626
namespace ns_bhkQuadOrientationController_IsReleasableImpl {
class bhkQuadOrientationController;

bool bhkQuadOrientationController_IsReleasableImpl(const bhkQuadOrientationController*)
{
    return true;
}
}   // namespace ns_bhkQuadOrientationController_IsReleasableImpl

// @f4 0x141e17040  bshavok/bhkQuadOrientationController.cpp:372
namespace ns_bhkQuadOrientationController_ClearSupportHeight {

class bhkQuadOrientationController : public bhkICharOrientationController
{
private:
    void ResetSupportImpl() override;
    void ClearSupportHeight();

    enum { NUM_SUPPORT_POINTS = 4 };
    hkVector4f m_supportSearchPoints[NUM_SUPPORT_POINTS];
    hkVector4f m_localSupportPoints[NUM_SUPPORT_POINTS];
    hkVector4f m_supportPointSums[NUM_SUPPORT_POINTS];
    unsigned int m_supportPointCounts[NUM_SUPPORT_POINTS];
};

// src: PC_PDB_2019 0x141e17040
void bhkQuadOrientationController::ClearSupportHeight()
{
    for (int i = 0; i < NUM_SUPPORT_POINTS; ++i)
    {
        m_supportPointSums[i].setAll(FLT_MIN);
        m_supportPointCounts[i] = 0;
    }
}
}   // namespace ns_bhkQuadOrientationController_ClearSupportHeight

// @f4 0x141e170d0  bshavok/bhkQuadOrientationController.cpp:406
extern "C" float real_3f800000;

extern "C" bool bhkQuadOrientationController_GetCachedSupportPointAvg(void* self, uint32_t index, __m128* out)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    uint64_t offset = (static_cast<uint64_t>(index) + 9) * 2;
    __m128 value = *reinterpret_cast<__m128*>(base + offset * 8);
    *out = value;

    uint32_t count = *reinterpret_cast<uint32_t*>(base + static_cast<uint64_t>(index) * 4 + 0xD0);
    if (count > 1) {
        __m128 scale = _mm_set1_ps(real_3f800000 / static_cast<float>(count));
        *out = _mm_mul_ps(scale, value);
    }
    return count != 0;
}

// @f4 0x141e17b00  bshavok/bhkQuadOrientationController.cpp:70
namespace ns_bhkQuadOrientationController_lambda_39e30753_operator_call {
// Four-float SIMD vector.
struct hkVector4
{
	__m128 m_quad;
};

// BSFixedString::QLength
unsigned int BSFixedString_QLength(const BSFixedString* str);

// Scene graph object: only the name and local translation are read here.
struct NiAVObject
{
	char pad00[0x10];
	BSFixedString name;		// 10
	char pad18[0x10];
	float translate[3];		// 28
};

// Receives the four stability points, already in Havok units.
struct StabilityPoints
{
	char pad00[0x50];
	hkVector4 front;	// 50
	hkVector4 back;		// 60
	hkVector4 left;		// 70
	hkVector4 right;	// 80
};

// The lambda's captures.
struct StabilityPointVisitor
{
	StabilityPoints* points;
};

extern const float fBS2HkScaleSC_bhkQuadOrientationController;			// fBS2HkScaleSC
extern BSFixedString StabilityFrontC;			// StabilityFrontC
extern BSFixedString StabilityBackC;			// StabilityBackC
extern BSFixedString StabilityLeftC;			// StabilityLeftC
extern BSFixedString StabilityRightC;			// StabilityRightC

// Scene visitor: when the object is one of the named stability nodes, stores its translation
// scaled to Havok units in the matching slot. Always continues the visit.
// src: PC_PDB_2019 0x141e17b00
int bhkQuadOrientationController_lambda_39e30753_operator_call(StabilityPointVisitor* self, NiAVObject* const& aspParent)
{
	if (aspParent && BSFixedString_QLength(&aspParent->name))
	{
		hkVector4 pos;
		pos.m_quad.m128_f32[0] = aspParent->translate[0] * fBS2HkScaleSC_bhkQuadOrientationController;
		pos.m_quad.m128_f32[1] = aspParent->translate[1] * fBS2HkScaleSC_bhkQuadOrientationController;
		pos.m_quad.m128_f32[2] = aspParent->translate[2] * fBS2HkScaleSC_bhkQuadOrientationController;
		pos.m_quad.m128_f32[3] = 0.0f;
		if (aspParent->name.pData == StabilityFrontC.pData)
		{
			self->points->front.m_quad = pos.m_quad;
		}
		else if (aspParent->name.pData == StabilityBackC.pData)
		{
			self->points->back.m_quad = pos.m_quad;
		}
		else if (aspParent->name.pData == StabilityLeftC.pData)
		{
			self->points->left.m_quad = pos.m_quad;
		}
		else if (aspParent->name.pData == StabilityRightC.pData)
		{
			self->points->right.m_quad = pos.m_quad;
		}
	}
	return BSContainer::Continue;
}
}   // namespace ns_bhkQuadOrientationController_lambda_39e30753_operator_call

// @f4 0x141e17c10  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_39e30753 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int bhkQuadOrientationController_lambda_39e30753_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_lambda_39e30753(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = bhkQuadOrientationController_lambda_39e30753_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_39e30753

// @f4 0x141e17d30  bshavok/bhkQuadOrientationController.cpp:493
struct hknpBSWorld;

struct Collector
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    __m128 m10;
    __m128 m20;
    __m128 m30;
    int m40;
    uint8_t pad44[0x4];
    int m48;
    unsigned short m4c;
    uint8_t pad4e[0x2];
    unsigned int m50;
    int m54;
    void* m58;
    int m60;
    unsigned short m64;
    uint8_t pad66[0x2];
    unsigned int m68;
    int m6c;
    void* m70;
    void* m78;
    unsigned char m80;
    uint8_t pad81[0xf];
    void* m90;
    float m98;
};

extern __m128 g_vectorfConstants_34_m128_f32_0;
extern unsigned char hknpCollisionQueryCollector_vftable[];
extern unsigned char hknpClosestHitCollector_vftable[];
extern unsigned char hknpBSQuadOrientationCollector_vftable[];

Collector* hknpBSQuadOrientationCollector_ctor(Collector* apThis, void* arWorld, float aMoveMassLimit)
{
    apThis->m0 = hknpCollisionQueryCollector_vftable;
    apThis->m8 = 0;
    apThis->m10 = g_vectorfConstants_34_m128_f32_0;
    apThis->m0 = hknpClosestHitCollector_vftable;
    apThis->m78 = 0;
    (&apThis->m40)[0] = 0x7f7fffee;
    apThis->m20 = _mm_setzero_ps();
    apThis->m30 = _mm_setzero_ps();
    (&apThis->m48)[0] = 0x7fffffff;
    apThis->m50 = 0xffffffff;
    (&apThis->m4c)[0] = 0xffff;
    apThis->m54 = 0;
    apThis->m58 = 0;
    apThis->m60 = 0x7fffffff;
    apThis->m68 = 0xffffffff;
    (&apThis->m64)[0] = 0xffff;
    apThis->m6c = 0;
    apThis->m70 = 0;
    apThis->m10 = g_vectorfConstants_34_m128_f32_0;
    (&apThis->m78)[0] = 0;
    apThis->m20 = _mm_setzero_ps();
    (&apThis->m40)[0] = 0x7f7fffee;
    apThis->m30 = _mm_setzero_ps();
    (&apThis->m48)[0] = 0x7fffffff;
    apThis->m50 = 0xffffffff;
    (&apThis->m4c)[0] = 0xffff;
    apThis->m54 = 0;
    apThis->m58 = 0;
    apThis->m60 = 0x7fffffff;
    apThis->m68 = 0xffffffff;
    (&apThis->m64)[0] = 0xffff;
    apThis->m6c = 0;
    apThis->m70 = 0;
    apThis->m80 = 0;
    (&apThis->m98)[0] = aMoveMassLimit;
    (&apThis->m90)[0] = arWorld;
    (&apThis->m0)[0] = hknpBSQuadOrientationCollector_vftable;
    return apThis;
}

// @f4 0x141e17e20
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char hkBaseObject_vftable[];
}

void hknpBSQuadOrientationCollector_dtor(void* self)
{
    *(void**)self = hkBaseObject_vftable;
}

// @f4 0x141e17e30  bshavok/bhkQuadOrientationController.h:26
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void bhkQuadOrientationController_operator_delete(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, true);
}

// @f4 0x141e17e70
namespace ns_bhkQuadOrientationController_scalar_deleting_dtor {
extern const void* const bhkQuadOrientationController_vftable[];
void bhkICharOrientationController_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI bhkQuadOrientationController; REASONED; destroys the object and conditionally releases its storage.
void* DeletebhkQuadOrientationController(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = bhkQuadOrientationController_vftable;
    bhkICharOrientationController_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, true);
    }
    return object;
}
}   // namespace ns_bhkQuadOrientationController_scalar_deleting_dtor

// @f4 0x141e17ed0
namespace ns_hknpBSQuadOrientationCollector_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkBaseObject_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpBSQuadOrientationCollector_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkBaseObject_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x90));
  }
  return argument1;
}
}   // namespace ns_hknpBSQuadOrientationCollector_scalar_deleting_dtor

// @f4 0x141e17f30  bshavok/bhkQuadOrientationController.cpp:494
#pragma push_macro("hkSse_floatTwo")
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#undef hkSse_floatTwo


// src: PC_PDB_2019 collision result layout and member names.
struct hknpBodyId
{
    int m_value;
};

class hknpCollisionQueryType
{
public:
    enum Enum
    {
        UNDEFINED
    };
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hkUint32 m_shapeKey;
        hkUint32 m_materialId;
        hkPadSpu<hkUint32> m_collisionFilterInfo;
        hkUint64 m_userData;
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<hkUint32> m_hitResult;
};

// src: RTTI collector type and PC_PDB_2019 callee signature.
class hknpClosestHitCollector
{
public:
    virtual void addHit(const hknpCollisionResult& arHit);

private:
    std::aligned_storage<0x28, 8>::type m_queryCollectorState;
    hknpCollisionResult m_hit;
};


// src: reasoned names from the physics body and motion lookups.
struct hknpBody
{
    enum Flags
    {
        NON_DYNAMIC = 0x05,
        TRIGGER_VOLUME = 0x10
    };

    hkTransformf m_transform;
    hkFlags<Flags, hkUint32> m_flags;

    hkBool32 isTriggerVolume() const { return m_flags.anyIsSet(TRIGGER_VOLUME); }
    hkBool32 isStaticOrKeyframed() const { return m_flags.anyIsSet(NON_DYNAMIC); }
    hkUint32 m_collisionFilterInfo;
    const class hknpShape* m_shape;
    hkUint64 m_userData;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hkUint32 m_broadPhaseId;
    hkUint32 m_materialInfo;
    hkPadSpu<int> m_motionId;
    std::aligned_storage<0x24, 4>::type m_bodyState;
};

struct hknpMotion
{
    hkVector4f m_centerOfMass;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertiaAndMass[4];
    std::aligned_storage<0x58, 8>::type m_motionState;
};

// src: reasoned name for scoped access to the world buffers.
class hknpScopedReadAccess
{
public:
    explicit hknpScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check)
    {
        m_check.acquireReadAccess();
    }

    ~hknpScopedReadAccess() { m_check.releaseReadAccess(); }

private:
    hknpThreadSafetyCheck& m_check;
};

class hknpWorld
{
public:
    const hknpBody& getBody(hknpBodyId bodyId)
    {
        hknpScopedReadAccess readAccess(m_threadSafetyCheck);
        return m_bodies[bodyId.m_value];
    }

    __forceinline const hknpMotion& getMotion(hkPadSpu<int> motionId)
    {
        hknpScopedReadAccess readAccess(m_threadSafetyCheck);
        return m_motions[motionId.val()];
    }

private:
    std::aligned_storage<0x20, 8>::type m_worldState;
    hknpBody* m_bodies;
    std::aligned_storage<0xB8, 8>::type m_bodyManagerState;
    hknpMotion* m_motions;
    std::aligned_storage<0x5A8, 8>::type m_simulationState;
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

class bhkWorld
{
public:
    hknpWorld* getWorld() const { return m_world; }

private:
    std::aligned_storage<0x60, 8>::type m_wrapperState;
    hknpWorld* m_world;
};

namespace
{
// src: reasoned names for the collision layers filtered by this collector.
enum CollisionLayer
{
    LAYER_MASK = 0x7F,
    CLUTTER = 4,
    WEAPON = 5,
    PROJECTILE = 6,
    LARGE_CLUTTER = 0x1D,
    CHARACTER_CONTROLLER = 0x1E,
    BIPED_NO_CONTROLLER = 0x21
};

class hknpBSQuadOrientationCollector : public hknpClosestHitCollector
{
public:
    virtual void addHit(const hknpCollisionResult& arHit);

private:
    const bhkWorld* m_world;
    float m_minimumSupportMass;
};

// src: PC_PDB_2019 0x141e17f30
void hknpBSQuadOrientationCollector::addHit(const hknpCollisionResult& arHit)
{
    const hkPadSpu<hkUint32> filterInfo = arHit.m_hitBodyInfo.m_collisionFilterInfo;
    const hknpBody& body = m_world->getWorld()->getBody(arHit.m_hitBodyInfo.m_bodyId);
    if (body.isTriggerVolume())
        return;

    switch (static_cast<CollisionLayer>(filterInfo.val() & LAYER_MASK))
    {
    case CLUTTER:
    case WEAPON:
    case PROJECTILE:
    case LARGE_CLUTTER:
    {
        const hknpMotion& motion = m_world->getWorld()->getMotion(body.m_motionId);
        hkVector4f inverseInertiaAndMass;
        inverseInertiaAndMass.load<4>(motion.m_inverseInertiaAndMass);
        hkSimdFloat32 mass;
        mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(inverseInertiaAndMass.getComponent<3>());
        const float supportMass = mass.getReal();
        if (body.isStaticOrKeyframed() || supportMass > m_minimumSupportMass)
            hknpClosestHitCollector::addHit(arHit);
        return;
    }
    case CHARACTER_CONTROLLER:
    case BIPED_NO_CONTROLLER:
        return;
    default:
        hknpClosestHitCollector::addHit(arHit);
        return;
    }
}
}
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x142b149e0  bshavok/bhkQuadOrientationController.cpp:42
class BSFixedString;

extern BSFixedString StabilityBackC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_StabilityBackC();
extern int atexit_atonexit(void (*cleanup)());

void init_StabilityBackC()
{
    BSFixedString_ctor_char(&StabilityBackC, "P-CCStabilityBack");
    atexit_atonexit(atexit_StabilityBackC);
}

// @f4 0x142b14a10  bshavok/bhkQuadOrientationController.cpp:41
namespace ns_init_StabilityFrontC {
class BSFixedString;

extern BSFixedString StabilityFrontC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_StabilityFrontC();
extern int atexit_atonexit(void (*cleanup)());

void init_StabilityFrontC()
{
    BSFixedString_ctor_char(&StabilityFrontC, "P-CCStabilityFront");
    atexit_atonexit(atexit_StabilityFrontC);
}
}   // namespace ns_init_StabilityFrontC

// @f4 0x142b14a40  bshavok/bhkQuadOrientationController.cpp:43
class BSFixedString;

extern BSFixedString StabilityLeftC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_StabilityLeftC();
extern int atexit_atonexit(void (*cleanup)());

void init_StabilityLeftC()
{
    BSFixedString_ctor_char(&StabilityLeftC, "P-CCStabilityLeft");
    atexit_atonexit(atexit_StabilityLeftC);
}

// @f4 0x142b14a70  bshavok/bhkQuadOrientationController.cpp:44
namespace ns_init_StabilityRightC {
class BSFixedString;

extern BSFixedString StabilityRightC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_StabilityRightC();
extern int atexit_atonexit(void (*cleanup)());

void init_StabilityRightC()
{
    BSFixedString_ctor_char(&StabilityRightC, "P-CCStabilityRight");
    atexit_atonexit(atexit_StabilityRightC);
}
}   // namespace ns_init_StabilityRightC

// @f4 0x142b14aa0  bshavok/bhkQuadOrientationController.cpp:39


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bUseCastFromOffset;   // INISetting "bUseCastFromOffset:Havok"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bUseCastFromOffset();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseCastFromOffset:Havok": registers it with the INISettingCollection.
// src: STRING "bUseCastFromOffset:Havok" (the key of the setting at bUseCastFromOffset)
void InitINISetting_bUseCastFromOffset_Havok()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bUseCastFromOffset);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bUseCastFromOffset);
}

// @f4 0x142b14b00  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkQuadOrientationController {
extern float fHk2BSScaleSC_bhkQuadOrientationController;
extern float fBS2HkScaleSC_bhkQuadOrientationController;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_bhkQuadOrientationController()
{
    fBS2HkScaleSC_bhkQuadOrientationController = 1.0f / fHk2BSScaleSC_bhkQuadOrientationController;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkQuadOrientationController

// @f4 0x142b14b20  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_bhkQuadOrientationController;
extern float vBS2HkScaleSC_bhkQuadOrientationController;
extern float vBS2HkScaleSC_m128_f32_1_bhkQuadOrientationController;
extern float vBS2HkScaleSC_m128_f32_2_bhkQuadOrientationController;

void init_bhkConvert_vBS2HkScaleSC_bhkQuadOrientationController()
{
	vBS2HkScaleSC_bhkQuadOrientationController = fBS2HkScaleSC_bhkQuadOrientationController;
	vBS2HkScaleSC_m128_f32_1_bhkQuadOrientationController = fBS2HkScaleSC_bhkQuadOrientationController;
	vBS2HkScaleSC_m128_f32_2_bhkQuadOrientationController = fBS2HkScaleSC_bhkQuadOrientationController;
}

// @f4 0x142c00a20
namespace ns_atexit_StabilityBackC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StabilityBackC;
void BSFixedString_dtor(void *object);

void atexit_StabilityBackC() { BSFixedString_dtor(&StabilityBackC); }
}   // namespace ns_atexit_StabilityBackC

// @f4 0x142c00a30
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StabilityFrontC;
void BSFixedString_dtor(void *object);

void atexit_StabilityFrontC() { BSFixedString_dtor(&StabilityFrontC); }

// @f4 0x142c00a40
namespace ns_atexit_StabilityLeftC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StabilityLeftC;
void BSFixedString_dtor(void *object);

void atexit_StabilityLeftC() { BSFixedString_dtor(&StabilityLeftC); }
}   // namespace ns_atexit_StabilityLeftC

// @f4 0x142c00a50
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StabilityRightC;
void BSFixedString_dtor(void *object);

void atexit_StabilityRightC() { BSFixedString_dtor(&StabilityRightC); }

// @f4 0x142c00a60
namespace ns_atexit_bUseCastFromOffset {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bUseCastFromOffset;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bUseCastFromOffset:Havok" (the key of the setting at bUseCastFromOffset)
void DestroyINISetting_bUseCastFromOffset_Havok()
{
	bUseCastFromOffset = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bUseCastFromOffset));
	Setting_dtor(&bUseCastFromOffset);
}
}   // namespace ns_atexit_bUseCastFromOffset
