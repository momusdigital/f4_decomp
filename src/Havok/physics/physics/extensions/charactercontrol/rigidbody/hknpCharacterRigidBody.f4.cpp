// Functions of Havok/physics/physics/extensions/charactercontrol/rigidbody/hknpCharacterRigidBody in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hknpSolverInfo.h"
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpStepInput.h"
#include "havok_base.h"
#include "hknpCollisionTypes.h"
#include "shared/hkBitFieldStorage.h"
#include "shared/hkBitFieldBase.h"
#include "shared/hkSignal2.h"
#include "hkAabb16.h"
#include "shared/hkDiagonalizedMassProperties.h"
#include "shared/hkSignal.h"
#include "shared/hknpBroadPhase.h"
#include "shared/hknpCollisionQueryContext.h"
#include "shared/hknpDeactivationState.h"
#include "shared/hknpQueryFilterData.h"
#include "shared/hknpShapeQueryInfo.h"
#include "shared/hknpSimulation.h"
#include "types/hkClass.h"
#include "types/hkLocalFrame.h"
#include "types/hknpActivationMode.h"
#include "types/hknpEventType.h"

// @f4 0x141a71380  Havok/physics/physics/extensions/charactercontrol/rigidbody/hknpCharacterRigidBody.cpp:98
namespace ns_hknpCharacterRigidBody_ctor {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int) = 0;
    virtual void blockFree(void*, int) = 0;
    virtual void* bufAlloc(int&) = 0;
    virtual void bufFree(void*, int) = 0;
};
struct hkContainerHeapAllocator
{
    struct Allocator;
    static __forceinline hkMemoryAllocator& get(const void*);
};
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;
__forceinline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return *reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
}


enum hkResultEnum { HK_SUCCESS, HK_FAILURE };


namespace hkTrait
{
    template<bool Value> struct TraitBool {};
}

template<class T> struct hkIsPodType
{
    typedef hkTrait::TraitBool<false> type;
};
template<> struct hkIsPodType<short>
{
    typedef hkTrait::TraitBool<true> type;
};
template<> struct hkIsPodType<hkMatrix4f>
{
    typedef hkTrait::TraitBool<true> type;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator&, void*, int, int);
    static void _reserveMore(hkMemoryAllocator&, void*, int);
    template<class T> static __forceinline void destruct(T*, int, hkTrait::TraitBool<true>) {}
    template<class T> static __forceinline void construct(T*, int, hkTrait::TraitBool<true>) {}
    template<class T> static __forceinline void destruct(T* data, int count, hkTrait::TraitBool<false>)
    {
        for (int index = count - 1; index >= 0; --index)
            data[index].~T();
    }
    template<class T> static __forceinline void construct(T* data, int count, hkTrait::TraitBool<false>)
    {
        for (int index = 0; index < count; ++index)
            new (data + index) T;
    }
    template<class T> static __forceinline void constructWithArray(T* destination, int count, const T* source, hkTrait::TraitBool<false>)
    {
        for (int index = 0; index < count; ++index)
            new (destination + index) T(source[index]);
    }
};





template<class T, class Allocator = hkContainerHeapAllocator> class hkArray
{
public:
 T* m_data; int m_size, m_capacityAndFlags;
 __forceinline hkArray() : m_data(0),m_size(0),m_capacityAndFlags(0x80000000) {}
 ~hkArray();
};
class hkStringPtr { public: const char* m_stringAndFlag; hkStringPtr(); hkStringPtr(const hkStringPtr&); ~hkStringPtr(); };
template<class E,class S> class hkEnum { public: S m_storage; __forceinline operator E() const { return static_cast<E>(m_storage); } };
class hkVector4f { public: __m128 m_quad; __forceinline hkVector4f() {} __forceinline void operator=(const hkVector4f& other) { m_quad=other.m_quad; } };
class hkHalf {
public:
 short m_value;
 template<bool Round> __forceinline void setReal(float value) { float rounded=Round?value*1.00390625f:value; m_value=static_cast<short>(*reinterpret_cast<int*>(&rounded)>>16); }
 __forceinline void operator=(float value) { setReal<true>(value); }
};
struct hknpBodyId { unsigned int m_value; __forceinline hknpBodyId() {} __forceinline hknpBodyId(unsigned int v):m_value(v) {} };
struct hknpMotionId { unsigned int m_value; __forceinline hknpMotionId() {} __forceinline hknpMotionId(unsigned int v):m_value(v) {} };
struct hknpMaterialId { unsigned short m_value; __forceinline hknpMaterialId() {} __forceinline hknpMaterialId(unsigned short v):m_value(v) {} };
class hknpShape : public hkReferencedObject {};
class hknpSurfaceVelocity;
class hknpMaterial {
public:
 enum CombinePolicy { COMBINE_AVG,COMBINE_MIN,COMBINE_MAX };
 enum MassChangerCategory { MASS_CHANGER_IGNORE,MASS_CHANGER_DEBRIS,MASS_CHANGER_HEAVY };
 hkStringPtr m_name; unsigned int m_isExclusive; int m_flags;
 unsigned char m_triggerType,m_triggerManifoldTolerance;
 hkHalf m_dynamicFriction,m_staticFriction,m_restitution;
 hkEnum<CombinePolicy,unsigned char> m_frictionCombinePolicy,m_restitutionCombinePolicy;
 hkHalf m_weldingTolerance;
 float m_maxContactImpulse,m_fractionOfClippedImpulseToApply;
 hkEnum<MassChangerCategory,unsigned char> m_massChangerCategory;
 hkHalf m_massChangerHeavyObjectFactor,m_softContactForceFactor,m_softContactDampFactor;
 unsigned char m_softContactSeperationVelocity;
 hknpSurfaceVelocity* m_surfaceVelocity;
 hkHalf m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance;
 unsigned __int64 m_userData; hkBool m_isShared;
 hknpMaterial();
};
struct hknpBodyCinfo {
 const hknpShape* m_shape; hknpBodyId m_reservedBodyId; hknpMotionId m_motionId;
 unsigned char m_qualityId; hknpMaterialId m_materialId; unsigned int m_collisionFilterInfo,m_flags;
 float m_collisionLookAheadDistance; hkStringPtr m_name; unsigned __int64 m_userData;
 hkVector4f m_position; hkQuaternionf m_orientation; unsigned char m_spuFlags; hkRefPtr<hkLocalFrame> m_localFrame;
 hknpBodyCinfo();
};
struct hknpMotionCinfo {
 unsigned short m_motionPropertiesId; hkBool m_enableDeactivation;
 float m_inverseMass,m_massFactor,m_maxLinearAccelerationDistancePerStep,m_maxRotationToPreventTunneling;
 hkVector4f m_inverseInertiaLocal,m_centerOfMassWorld; hkQuaternionf m_orientation;
 hkVector4f m_linearVelocity,m_angularVelocity;
 hknpMotionCinfo(); void initializeWithMass(const hknpBodyCinfo*,int,float);
};
class hknpMaterialLibrary : public hkReferencedObject { public: hknpMaterialId addEntry(const hknpMaterial&); };
class hknpThreadSafetyCheck { public: void acquireWriteAccess();void acquireReadAccess();void releaseReadAccess();void releaseWriteAccess(); };
class hknpWriteAccessScope { hknpThreadSafetyCheck& m_check; public: __forceinline hknpWriteAccessScope(hknpThreadSafetyCheck& check):m_check(check) {m_check.acquireWriteAccess();} __forceinline ~hknpWriteAccessScope() {m_check.releaseWriteAccess();} };
struct hknpEventHandlerInput; struct hknpEvent; struct hknpStepInput; class hknpSolverData;
template<class A,class B> class hkSignal2 { public: struct Slot; template<class O,class M> Slot* subscribe(O*,M,const char*); };
template<class A> class hkSignal1 { public: struct Slot; template<class O,class M> Slot* subscribe(O*,M,const char*); };
struct hknpEventSignal : public hkSignal2<const hknpEventHandlerInput&,const hknpEvent&> {};
struct hknpEventType { enum Enum { MANIFOLD_PROCESSED=2 }; };
class hknpWorld : public hkReferencedObject {
public:
 enum AdditionMode { ADD_BODY_NOW,ADD_BODY_LATER };
 enum AdditionFlagsEnum { NO_ADDITION_FLAGS=0 };
 hknpMotionId createMotion(const hknpMotionCinfo&);
 hknpBodyId createBody(const hknpBodyCinfo&,AdditionMode,hkFlags<AdditionFlagsEnum,unsigned char>);
 hknpEventSignal& getEventSignal(hknpEventType::Enum,hknpBodyId);
 __forceinline hknpThreadSafetyCheck& getThreadSafetyCheck() {return *reinterpret_cast<hknpThreadSafetyCheck*>(reinterpret_cast<char*>(this)+1680);}
 __forceinline hknpMaterialLibrary* getMaterialLibrary() {
  getThreadSafetyCheck().acquireReadAccess();
  getThreadSafetyCheck().releaseReadAccess();return *reinterpret_cast<hknpMaterialLibrary**>(reinterpret_cast<char*>(this)+1480);
 }
 __forceinline hknpMaterialLibrary* accessMaterialLibrary() {
  hknpThreadSafetyCheck& check=getThreadSafetyCheck();hknpWriteAccessScope scope(check);
  return getMaterialLibrary();
 }
 __forceinline void checkReadAccess() {getThreadSafetyCheck().acquireReadAccess();getThreadSafetyCheck().releaseReadAccess();}
 __forceinline hknpBodyId createDynamicBody(const hknpBodyCinfo& info,const hknpMotionCinfo& motion,AdditionMode mode,hkFlags<AdditionFlagsEnum,unsigned char> flags) {
  hknpWriteAccessScope scope(getThreadSafetyCheck());checkReadAccess();
  hknpBodyCinfo copy(info);copy.m_motionId=createMotion(motion);return createBody(copy,mode,flags);
 }
 __forceinline hkSignal2<hknpWorld*,const hknpStepInput&>& preCollideSignal() {return *reinterpret_cast<hkSignal2<hknpWorld*,const hknpStepInput&>*>(reinterpret_cast<char*>(this)+1400);}
 __forceinline hkSignal2<hknpWorld*,hknpSolverData*>& postCollideSignal() {return *reinterpret_cast<hkSignal2<hknpWorld*,hknpSolverData*>*>(reinterpret_cast<char*>(this)+1408);}
 __forceinline hkSignal1<hknpWorld*>& postSolveSignal() {return *reinterpret_cast<hkSignal1<hknpWorld*>*>(reinterpret_cast<char*>(this)+1424);}
};
struct hknpCharacterRigidBodyCinfo : public hkReferencedObject {
 unsigned int m_collisionFilterInfo;const hknpShape* m_shape;hknpWorld* m_world;
 hkVector4f m_position;hkQuaternionf m_orientation;
 float m_mass,m_dynamicFriction,m_staticFriction,m_weldingTolerance;
 hknpBodyId m_reservedBodyId;hkEnum<hknpWorld::AdditionMode,unsigned char> m_additionMode;hkFlags<hknpWorld::AdditionFlagsEnum,unsigned char> m_additionFlags;
 hkVector4f m_up;float m_maxSlope,m_maxForce,m_maxSpeedForSimplexSolver,m_supportDistance,m_hardSupportDistance;
};
class hknpCharacterRigidBodyListener : public hkReferencedObject {};
extern const __m128i hkMath_hkSse_intOne;
extern const __m128 hkMath_hkSse_signMask,hkMath_hkSse_fourOverPi,hkMath_hkSse_DP1,hkMath_hkSse_DP2,hkMath_hkSse_DP3,hkMath_hkSse_floatOne,hkMath_hkSse_floatHalf;
extern const __m128 hkMath_hkSse_cosCoeff0,hkMath_hkSse_cosCoeff1,hkMath_hkSse_cosCoeff2,hkMath_hkSse_sinCoeff0,hkMath_hkSse_sinCoeff1,hkMath_hkSse_sinCoeff2;
__forceinline float cosineApproximation(float angle) {
 __m128 x=_mm_load_ss(&angle);
 __m128 absolute=_mm_andnot_ps(hkMath_hkSse_signMask,x);
 __m128i ones=hkMath_hkSse_intOne;
 __m128 y=_mm_mul_ps(absolute,hkMath_hkSse_fourOverPi);
 __m128i twos=_mm_add_epi32(ones,ones);
 __m128i quadrant=_mm_cvttps_epi32(y);
 quadrant=_mm_add_epi32(quadrant,ones);
 quadrant=_mm_andnot_si128(ones,quadrant);
 y=_mm_cvtepi32_ps(quadrant);
 quadrant=_mm_sub_epi32(quadrant,twos);
 __m128i selector=_mm_and_si128(quadrant,twos);
 __m128i sign=_mm_slli_epi32(_mm_andnot_si128(quadrant,_mm_add_epi32(twos,twos)),29);
 __m128 reduced=_mm_add_ps(absolute,_mm_mul_ps(y,hkMath_hkSse_DP1));
 reduced=_mm_add_ps(reduced,_mm_mul_ps(y,hkMath_hkSse_DP2));
 reduced=_mm_add_ps(reduced,_mm_mul_ps(y,hkMath_hkSse_DP3));
 __m128 mask=_mm_castsi128_ps(_mm_cmpeq_epi32(selector,_mm_setzero_si128()));
 __m128 z=_mm_mul_ps(reduced,reduced);
 __m128 c=_mm_mul_ps(z,hkMath_hkSse_cosCoeff0);
 c=_mm_add_ps(c,hkMath_hkSse_cosCoeff1);c=_mm_mul_ps(c,z);
 c=_mm_add_ps(c,hkMath_hkSse_cosCoeff2);c=_mm_mul_ps(c,z);c=_mm_mul_ps(c,z);
 c=_mm_sub_ps(c,_mm_mul_ps(z,hkMath_hkSse_floatHalf));c=_mm_add_ps(c,hkMath_hkSse_floatOne);
 __m128 s=_mm_mul_ps(z,hkMath_hkSse_sinCoeff0);
 s=_mm_add_ps(s,hkMath_hkSse_sinCoeff1);s=_mm_mul_ps(s,z);s=_mm_add_ps(s,hkMath_hkSse_sinCoeff2);
 s=_mm_mul_ps(s,z);s=_mm_mul_ps(s,reduced);s=_mm_add_ps(s,reduced);
 __m128 result=_mm_or_ps(_mm_andnot_ps(mask,c),_mm_and_ps(mask,s));
 result=_mm_min_ps(result,hkMath_hkSse_floatOne); result=_mm_xor_ps(result,_mm_castsi128_ps(sign));
 return _mm_cvtss_f32(result);
}
class hknpCharacterRigidBody : public hkReferencedObject {
public:
 struct ContactPointInfo;
 hknpBodyId m_bodyId;const hknpShape* m_shape;hknpWorld* m_world;hkRefPtr<hknpCharacterRigidBodyListener> m_listener;
 hkVector4f m_up;float m_maxSlopeCosine,m_maxSpeedForSimplexSolver,m_supportDistance,m_hardSupportDistance;
 hkVector4f m_acceleration;float m_maxForce;hkArray<ContactPointInfo> m_manifold;
 hknpCharacterRigidBody(const hknpCharacterRigidBodyCinfo&);
 void onCollisionDetectedForwarder(const hknpEventHandlerInput&,const hknpEvent&);
 void onPreCollideSignal(hknpWorld*,const hknpStepInput&);
 void onPostCollideSignal(hknpWorld*,hknpSolverData*);
 void onPostSolveSignal(hknpWorld*);
};
static_assert(sizeof(hknpCharacterRigidBody)==128,"character size");
static_assert(sizeof(hknpCharacterRigidBodyCinfo)==160,"configuration size");
static_assert(sizeof(hknpMaterial)==80,"material size");
static_assert(sizeof(hknpBodyCinfo)==96,"body configuration size");
static_assert(sizeof(hknpMotionCinfo)==112,"motion configuration size");
// src: PC_PDB_2019 0x141a71380
hknpCharacterRigidBody::hknpCharacterRigidBody(const hknpCharacterRigidBodyCinfo& info) {
 m_world=info.m_world;m_listener=0;
 if(m_world) {
  hknpMaterial material;
  material.m_isExclusive=0;
  material.m_frictionCombinePolicy.m_storage=1;
  material.m_dynamicFriction=info.m_dynamicFriction;
  material.m_staticFriction=info.m_staticFriction;
  material.m_restitution.setReal<false>(0.0f);
  material.m_massChangerCategory.m_storage=2;
  material.m_weldingTolerance=info.m_weldingTolerance;
  material.m_massChangerHeavyObjectFactor.m_value=0x3f80;
  hknpBodyCinfo bodyCinfo;
  bodyCinfo.m_shape=info.m_shape;
  bodyCinfo.m_materialId=m_world->accessMaterialLibrary()->addEntry(material);
  bodyCinfo.m_position=info.m_position;
  bodyCinfo.m_orientation=info.m_orientation;
  bodyCinfo.m_collisionFilterInfo=info.m_collisionFilterInfo;
  bodyCinfo.m_flags|=0x40;
  bodyCinfo.m_qualityId=9;
  bodyCinfo.m_reservedBodyId=info.m_reservedBodyId;
  hknpMotionCinfo motionCinfo;
  motionCinfo.initializeWithMass(&bodyCinfo,1,info.m_mass);
  motionCinfo.m_inverseInertiaLocal.m_quad=_mm_setzero_ps();
  motionCinfo.m_motionPropertiesId=2;
  m_bodyId=m_world->createDynamicBody(bodyCinfo,motionCinfo,info.m_additionMode,info.m_additionFlags);
  m_shape=bodyCinfo.m_shape;m_shape->addReference();
  m_world->getEventSignal(hknpEventType::MANIFOLD_PROCESSED,m_bodyId).subscribe(this,&hknpCharacterRigidBody::onCollisionDetectedForwarder,"hknpCharacterRigidBody manifold processed");
  m_world->preCollideSignal().subscribe(this,&hknpCharacterRigidBody::onPreCollideSignal,"hknpCharacterRigidBody");
  m_world->postCollideSignal().subscribe(this,&hknpCharacterRigidBody::onPostCollideSignal,"hknpCharacterRigidBody");
  m_world->postSolveSignal().subscribe(this,&hknpCharacterRigidBody::onPostSolveSignal,"hknpCharacterRigidBody");
 } else m_bodyId=hknpBodyId(0x7fffffff);
 m_shape=info.m_shape;m_shape->addReference();m_up=info.m_up;
 m_maxSlopeCosine=cosineApproximation(info.m_maxSlope);
 m_supportDistance=info.m_supportDistance;m_hardSupportDistance=info.m_hardSupportDistance;
 m_maxSpeedForSimplexSolver=info.m_maxSpeedForSimplexSolver;m_acceleration.m_quad=_mm_setzero_ps();m_maxForce=info.m_maxForce;
 // ContactPointInfo is opaque here; the owned-image array reservation establishes its 64-byte stride.
 int capacity=m_manifold.m_capacityAndFlags&0x3fffffff;
 if(capacity<4) hkArrayUtil::_reserve(hkContainerHeapAllocator::get(&m_manifold),&m_manifold,capacity*2>4?capacity*2:4,64);
}
}   // namespace ns_hknpCharacterRigidBody_ctor

// @f4 0x141a71a40  Havok/physics/physics/extensions/charactercontrol/rigidbody/hknpCharacterRigidBody.cpp:197
namespace ns_hknpCharacterRigidBody_dtor {
// src: PC_PDB_2019 0x141a71a40
union PackedReferenceCount{long bits;struct{unsigned short references,size;}words;struct{unsigned references:16;unsigned size:16;}fields;};
struct hkReferencedObject{virtual void Delete(unsigned);virtual void slot1();virtual void getClassType();virtual void DeleteThis();PackedReferenceCount count;void Drop(){if(count.words.size){long before,after;do{before=count.bits;PackedReferenceCount next;next.bits=before;--next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);if((unsigned short)after==0)DeleteThis();}}};
struct World{void*f0;void*f8;void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void*f40;void*f48;void*f50;void*f58;void*f60;void*f68;void*f70;void*f78;void*f80;void*f88;void*f90;void*f98;void*fa0;void*fa8;void*fb0;void*fb8;void*fc0;void*fc8;void*fd0;void*fd8;void*fe0;void*fe8;void*ff0;void*ff8;void*f100;void*f108;void*f110;void*f118;void*f120;void*f128;void*f130;void*f138;void*f140;void*f148;void*f150;void*f158;void*f160;void*f168;void*f170;void*f178;void*f180;void*f188;void*f190;void*f198;void*f1a0;void*f1a8;void*f1b0;void*f1b8;void*f1c0;void*f1c8;void*f1d0;void*f1d8;void*f1e0;void*f1e8;void*f1f0;void*f1f8;void*f200;void*f208;void*f210;void*f218;void*f220;void*f228;void*f230;void*f238;void*f240;void*f248;void*f250;void*f258;void*f260;void*f268;void*f270;void*f278;void*f280;void*f288;void*f290;void*f298;void*f2a0;void*f2a8;void*f2b0;void*f2b8;void*f2c0;void*f2c8;void*f2d0;void*f2d8;void*f2e0;void*f2e8;void*f2f0;void*f2f8;void*f300;void*f308;void*f310;void*f318;void*f320;void*f328;void*f330;void*f338;void*f340;void*f348;void*f350;void*f358;void*f360;void*f368;void*f370;void*f378;void*f380;void*f388;void*f390;void*f398;void*f3a0;void*f3a8;void*f3b0;void*f3b8;void*f3c0;void*f3c8;void*f3d0;void*f3d8;void*f3e0;void*f3e8;void*f3f0;void*f3f8;void*f400;void*f408;void*f410;void*f418;void*f420;void*f428;void*f430;void*f438;void*f440;void*f448;void*f450;void*f458;void*f460;void*f468;void*f470;void*f478;void*f480;void*f488;void*f490;void*f498;void*f4a0;void*f4a8;void*f4b0;void*f4b8;void*f4c0;void*f4c8;void*f4d0;void*f4d8;void*f4e0;void*f4e8;void*f4f0;void*f4f8;void*f500;void*f508;void*f510;void*f518;void*f520;void*f528;void*f530;void*f538;void*f540;void*f548;void*f550;void*f558;void*f560;void*f568;void*f570; void*signal578;void*signal580;void*field588;void*signal590;};
void hkSignal_unsubscribeAll(void*,void*);void*hknpWorld_getEventSignal_hknpBodyId(World*,unsigned,hknpBodyId);void hknpWorld_destroyBodies(World*,hknpBodyId*,unsigned,unsigned);
struct Allocator{struct VTable{void*slot0;void*slot1;void*getClassType;void*slot3;void(*Free)(Allocator*,void*,int);}*vtable;};extern Allocator hkContainerHeapAllocator_s_alloc;
extern void*hknpCharacterRigidBody_vftable[];extern void*hkBaseObject_vftable[];
struct ManifoldArray{void*data;unsigned size;int capacity;void Clear(){size=0;if(capacity>=0)hkContainerHeapAllocator_s_alloc.vtable->Free(&hkContainerHeapAllocator_s_alloc,data,(capacity&0x3fffffff)*64);data=0;capacity=(int)0x80000000;}};
template<class T>class hkRefPtr{public:T*p;~hkRefPtr(){if(p)p->Drop();p=0;}};
class hknpCharacterRigidBody:public hkBaseObject{public:void*field8;hknpBodyId m_bodyId;unsigned field14;hkReferencedObject*m_shape;World*m_world;hkRefPtr<hkReferencedObject>m_listener;void*f30;void*f38;void*f40;void*f48;void*f50;void*f58;void*f60;ManifoldArray manifold;virtual~hknpCharacterRigidBody();};
hknpCharacterRigidBody::~hknpCharacterRigidBody(){if(m_world){hkSignal_unsubscribeAll(&m_world->signal578,this);hkSignal_unsubscribeAll(&m_world->signal580,this);hkSignal_unsubscribeAll(&m_world->signal590,this);if(m_bodyId.isValid()){hkSignal_unsubscribeAll(hknpWorld_getEventSignal_hknpBodyId(m_world,hknpEventType::MANIFOLD_PROCESSED,m_bodyId),this);hknpWorld_destroyBodies(m_world,&m_bodyId,1,hknpActivationMode::ACTIVATE);}}m_shape->Drop();manifold.Clear();}
}   // namespace ns_hknpCharacterRigidBody_dtor

// @f4 0x141a72020  Havok/physics/physics/extensions/charactercontrol/rigidbody/hknpCharacterRigidBody.cpp:713
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCharacterRigidBody_checkSupport {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?checkSupport@hknpCharacterRigidBody@@UEBAXAEBVhkStepInfo@@AEAUhknpCharacterSurfaceInfo@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Extensions/CharacterControl/RigidBody/hknpCharacterRigidBody.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> class hkBlockStream;
template<class T0> struct hkSignal1;
template<class T0, class T1, int V2> class hkPtrAndInt;
template<class T0, class T1, class T2> struct hkSignal3;
template<class T0> class hknpGrid;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkFreeListArrayElement;
struct _LIST_ENTRY;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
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
class hkBlockStreamCommandWriter;
class hkCommand;
class hkContactPoint;
class hkCriticalSection;
struct hkGeometry;
class hkIntSpaceUtil;
class hkLocalFrame;
class hkPrimaryCommandDispatcher;
class hkRefCountedProperties;
class hkSecondaryCommandDispatcher;
struct hkSignal0;
struct hkSlot;
class hkStepInfo;
class hkTask;
struct hkTaskGraph;
class hkThreadLocalBlockStreamAllocator;
namespace hkcdGsk {
	struct Cache;
}
struct hknpAabbQuery;
class hknpAction;
class hknpActionManager;
struct hknpBodyCinfo;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyIdPair;
class hknpBodyManager;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBodyQualityLibrary;
class hknpBroadPhaseConfig;
class hknpCharacterRigidBody;
class hknpCharacterRigidBodyListener;
struct hknpCharacterSurfaceInfo;
struct hknpClosestPointsQuery;
class hknpCollisionCacheManager;
class hknpCollisionCacheRange;
class hknpCollisionCacheStream;
class hknpCollisionDetector;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
class hknpCollisionQueryCollector;
class hknpCollisionQueryDispatcherBase;
class hknpCommandGrid;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
class hknpConstraintManager;
class hknpConstraintSolver;
class hknpContactConstraintSolver;
class hknpCsAtomJacGrid;
class hknpCsAtomJacRange;
class hknpCsContactJacGrid;
struct hknpCsContactJacInjector;
class hknpCsContactJacRange;
class hknpCsContactJacWriter;
class hknpCsJacAndTempsRange;
class hknpCsJacRange;
class hknpDeactivatedIsland;
class hknpDeactivationManager;
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
struct hknpEvent;
class hknpEventDispatcher;
struct hknpCharacterSurfaceInfo
{
	enum SupportedState {};
	hkBool m_isSurfaceDynamic;
	hkEnum<hknpCharacterSurfaceInfo::SupportedState,unsigned char> m_supportedState;
	float m_surfaceDistanceExcess;
	hkVector4f m_surfaceNormal;
	hkVector4f m_surfaceVelocity;
};
struct hknpEventHandlerInput;
struct hknpIdxRange;
struct hknpImmediateConstraintIdDiscriminant;
class hknpInternalCommandProcessor;
struct hknpIslandIdDiscriminant;
struct hknpMaterialIdBaseDiscriminant;
class hknpMaterialLibrary;
struct hknpMotionCinfo;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
struct hknpPointQuery;
class hknpPostCollideTask;
class hknpPostSolveTask;
struct hknpRayCastQuery;
struct hknpShapeCastQuery;
struct hknpShapeCollector;
struct hknpShapeKeyMask;
class hknpShapeManager;
class hknpShapeSignals;
class hknpShapeTagCodec;
class hknpSimulationContext;
class hknpSolverData;
struct hknpSolverIdDiscriminant;
class hknpSolverStepInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
struct hknpSpaceSplitterData;
class hknpSurfaceVelocity;
class hknpThreadSafetyCheck;
class hknpTriangleShape;
class hknpWeldingModifier;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintRuntime;
struct hknpEventHandlerInput;
struct hknpEvent;
class hknpCharacterRigidBody : public hkReferencedObject
{
public:
	struct ContactPointInfo;
	enum ContactType {};
	// virtual slots 4-7 as recorded in PC_PDB_2019 (hknpCharacterRigidBody vtable)
	virtual void onCollisionDetected(const hknpEventHandlerInput& input, const hknpEvent& event);
	virtual void checkSupport(hkStepInfo const & stepInfo, hknpCharacterSurfaceInfo & ground) const;
	virtual hknpCharacterSurfaceInfo::SupportedState findSupportingContacts(const hkStepInfo& stepInfo, hkArray<int,hkContainerHeapAllocator>& contactIndices) const;
	virtual void getGround(const hkArray<int,hkContainerHeapAllocator>& contactIndices, hknpCharacterSurfaceInfo& ground) const;
	hknpBodyId m_bodyId;
	const hknpShape* m_shape;
	hknpWorld* m_world;
	hkRefPtr<hknpCharacterRigidBodyListener> m_listener;
	hkVector4f m_up;
	float m_maxSlopeCosine;
	float m_maxSpeedForSimplexSolver;
	float m_supportDistance;
	float m_hardSupportDistance;
	hkVector4f m_acceleration;
	float m_maxForce;
	hkArray<hknpCharacterRigidBody::ContactPointInfo,hkContainerHeapAllocator> m_manifold;
};
struct hknpBodyIdBaseDiscriminant
{
};
template<> struct hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >
{
	hkArray<unsigned int,hkContainerHeapAllocator> m_words;
	int m_numBits;
};
template<> class hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
	hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > m_storage;
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
};
namespace hkBlockStreamBase {
	class Stream
	{
	public:
		hkBlockStreamAllocator* m_allocator;
		int m_numTotalElements;
		hkBlockStreamBase::Stream* m_blockStreamPpu;
		hkBool m_partiallyFreed;
		hkBool m_zeroNewBlocks;
		hkBool m_isLocked;
		hkBool m_spuWronglySentConsumedBlockStreamBack;
		hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator> m_blocks;
	};
}
template<> class hkBlockStream<char> : public hkBlockStreamBase::Stream
{
public:
};
class hkIntSpaceUtil
{
public:
	hkVector4f m_bitOffsetLow;
	hkVector4f m_bitOffsetHigh;
	hkVector4f m_bitScale;
	hkVector4f m_bitScaleInv;
	hkAabb m_aabb;
};
class hknpBodyManager
{
public:
	struct PropertyBuffer;
	struct ScheduledBodyChange;
	enum ScheduledBodyFlagsEnum {};
	hknpWorld* m_world;
	hknpMotionManager* m_motionManager;
	hkArray<hknpBody,hkContainerHeapAllocator> m_bodies;
	hkBool m_bodyBufferIsUserOwned;
	hknpBodyId m_firstFreeBodyId;
	hkArray<hkAabb16,hkContainerHeapAllocator> m_previousAabbs;
	hkArray<hkStringPtr,hkContainerHeapAllocator> m_bodyNames;
	hkMap<unsigned short,hknpBodyManager::PropertyBuffer *,hkMapOperations<unsigned short>,hkContainerHeapAllocator> m_propertyMap;
	unsigned int m_numAllocatedBodies;
	unsigned int m_numMarkedBodies;
	unsigned int m_peakBodyIndex;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_activeBodyIds;
	hkArray<unsigned char,hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
	hkArray<hknpBodyManager::ScheduledBodyChange,hkContainerHeapAllocator> m_scheduledBodyChanges;
	hkArray<unsigned int,hkContainerHeapAllocator> m_scheduledBodyChangeIndices;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsActive;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};
class hknpConstraintManager
{
public:
	hknpWorld* m_world;
	hknpConstraint* m_constraintBuffer;
	unsigned int m_capacity;
	hkBool m_constraintBufferIsUserOwned;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstDestroyedConstraintId;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstFreeConstraintId;
	unsigned int m_numAllocatedConstraints;
	unsigned int m_numDestroyedConstraints;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_peakConstraintId;
};
class hknpMotionManager
{
public:
	struct CellData;
	hknpBodyManager* m_bodyManager;
	hkArray<hknpMotion,hkContainerHeapAllocator> m_motions;
	hkBool m_motionBufferIsUserOwned;
	hknpMotionId m_firstFreeMotionId;
	hknpMotionId m_firstMarkedMotionId;
	unsigned int m_numAllocatedMotions;
	unsigned int m_numMarkedMotions;
	unsigned int m_peakMotionIndex;
	hkArray<hknpMotionManager::CellData,hkContainerHeapAllocator> m_activeMotionGrid;
	hkBool m_isLocked;
};
class hknpShapeManager
{
public:
	struct MutableShapeInfo;
	hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_mutableShapeInfos;
	hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_freeMutableShapeInfos;
	hkBool m_isAnyShapeMutated;
};
struct _RTL_CRITICAL_SECTION
{
	_RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
};
class hkCriticalSection
{
public:
	_RTL_CRITICAL_SECTION m_section;
};
class hknpThreadSafetyCheck
{
public:
	struct State;
	struct State
	{
		unsigned int m_numReaders : 5;
		unsigned int m_numWriters : 3;
		unsigned int m_writerThreadId : 24;
	};
	hknpThreadSafetyCheck::State m_state;
	hkCriticalSection m_criticalSection;
	hkBool m_enabled;
};
struct hknpWorldCinfo
{
	enum LeavingBroadPhaseBehavior {};
	enum SimulationType {};
	int m_bodyBufferCapacity;
	hknpBody* m_userBodyBuffer;
	int m_motionBufferCapacity;
	hknpMotion* m_userMotionBuffer;
	int m_constraintBufferCapacity;
	hknpConstraint* m_userConstraintBuffer;
	hkBlockStreamAllocator* m_persistentStreamAllocator;
	hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
	hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
	hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
	hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;
	int m_numSplitterCells;
	hkVector4f m_gravity;
	hkBool m_enableContactCaching;
	hkBool m_mergeEventsBeforeDispatch;
	hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;
	hkAabb m_broadPhaseAabb;
	hkRefPtr<hknpBroadPhaseConfig> m_broadPhaseConfig;
	hkRefPtr<hknpCollisionFilter> m_collisionFilter;
	hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
	float m_collisionTolerance;
	float m_relativeCollisionAccuracy;
	hkBool m_enableWeldingForDefaultObjects;
	hkBool m_enableWeldingForCriticalObjects;
	float m_solverTau;
	float m_solverDamp;
	int m_solverIterations;
	int m_solverMicrosteps;
	float m_defaultSolverTimestep;
	float m_maxApproachSpeedForHighQualitySolver;
	hkBool m_enableDeactivation;
	hkBool m_deleteCachesOnDeactivation;
	int m_largeIslandSize;
	hkBool m_enableSolverDynamicScheduling;
	hknpContactSolverType::Enum m_contactSolverType;
	float m_unitScale;
	hkBool m_applyUnitScaleToStaticConstants;
};
template<> class hkPtrAndInt<hkSlot,unsigned int,3>
{
public:
	unsigned __int64 m_ptrAndInt;
};
struct hkSlot
{
	virtual ~hkSlot();
	hkPtrAndInt<hkSlot,unsigned int,3> m_next;
	void* m_object;
};
template<> struct hkSignal1<hknpWorld *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hkVector4f const &> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpBodyManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpConstraint *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpConstraintManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpMotionId> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpMotionManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpSolverData *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpStepInput const &> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,bool> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId> : public hkSignal
{
};
struct hknpWorldSignals
{
	struct BodyAddedSignal;
	struct BodyAttachToCompoundSignal;
	struct BodyBufferChangedSignal;
	struct BodyBufferFullSignal;
	struct BodyChangedSignal;
	struct BodyCreatedSignal;
	struct BodyDestroyedSignal;
	struct BodyDetachToCompoundSignal;
	struct BodyRemovedSignal;
	struct BodyShapeSetSignal;
	struct BodySwitchStaticDynamicSignal;
	struct ConstraintBufferChangedSignal;
	struct ConstraintBufferFullSignal;
	struct ConstraintCreatedSignal;
	struct ConstraintDestroyedSignal;
	struct ConstraintDisabledSignal;
	struct ConstraintEnabledSignal;
	struct ImmediateConstraintAddedSignal;
	struct MotionBufferChangedSignal;
	struct MotionBufferFullSignal;
	struct MotionCreatedSignal;
	struct MotionDestroyedSignal;
	struct PostCollideSignal;
	struct PostSolveSignal;
	struct PreCollideSignal;
	struct PreSolveSignal;
	struct StaticBodyMovedSignal;
	struct WorldDestroyedSignal;
	struct WorldShiftedSignal;
	struct WorldDestroyedSignal : public hkSignal1<hknpWorld *>
	{
	};
	struct WorldShiftedSignal : public hkSignal2<hknpWorld *,hkVector4f const &>
	{
	};
	struct BodyBufferFullSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
	{
	};
	struct BodyBufferChangedSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
	{
	};
	struct BodyCreatedSignal : public hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId>
	{
	};
	struct BodyAddedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodyRemovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodyDestroyedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct MotionBufferFullSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
	{
	};
	struct MotionBufferChangedSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
	{
	};
	struct MotionCreatedSignal : public hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId>
	{
	};
	struct MotionDestroyedSignal : public hkSignal2<hknpWorld *,hknpMotionId>
	{
	};
	struct StaticBodyMovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodySwitchStaticDynamicSignal : public hkSignal3<hknpWorld *,hknpBodyId,bool>
	{
	};
	struct BodyAttachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId>
	{
	};
	struct BodyDetachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId>
	{
	};
	struct BodyShapeSetSignal : public hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &>
	{
	};
	struct BodyChangedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct ConstraintBufferFullSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
	{
	};
	struct ConstraintBufferChangedSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
	{
	};
	struct ConstraintCreatedSignal : public hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintDestroyedSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintEnabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintDisabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ImmediateConstraintAddedSignal : public hkSignal2<hknpWorld *,hknpConstraint *>
	{
	};
	struct PreCollideSignal : public hkSignal2<hknpWorld *,hknpStepInput const &>
	{
	};
	struct PostCollideSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
	{
	};
	struct PreSolveSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
	{
	};
	struct PostSolveSignal : public hkSignal1<hknpWorld *>
	{
	};
	hknpWorldSignals::WorldDestroyedSignal m_worldDestroyed;
	hknpWorldSignals::WorldShiftedSignal m_worldShifted;
	hknpWorldSignals::BodyBufferFullSignal m_bodyBufferFull;
	hknpWorldSignals::BodyBufferChangedSignal m_bodyBufferChanged;
	hknpWorldSignals::BodyCreatedSignal m_bodyCreated;
	hknpWorldSignals::BodyAddedSignal m_bodyAdded;
	hknpWorldSignals::BodyRemovedSignal m_bodyRemoved;
	hknpWorldSignals::BodyDestroyedSignal m_bodyDestroyed;
	hknpWorldSignals::MotionBufferFullSignal m_motionBufferFull;
	hknpWorldSignals::MotionBufferChangedSignal m_motionBufferChanged;
	hknpWorldSignals::MotionCreatedSignal m_motionCreated;
	hknpWorldSignals::MotionDestroyedSignal m_motionDestroyed;
	hknpWorldSignals::StaticBodyMovedSignal m_staticBodyMoved;
	hknpWorldSignals::BodySwitchStaticDynamicSignal m_bodySwitchStaticDynamic;
	hknpWorldSignals::BodyAttachToCompoundSignal m_bodyAttached;
	hknpWorldSignals::BodyDetachToCompoundSignal m_bodyDetached;
	hknpWorldSignals::BodyShapeSetSignal m_bodyShapeChanged;
	hknpWorldSignals::BodyChangedSignal m_bodyChanged;
	hknpWorldSignals::ConstraintBufferFullSignal m_constraintBufferFull;
	hknpWorldSignals::ConstraintBufferChangedSignal m_constraintBufferChanged;
	hknpWorldSignals::ConstraintCreatedSignal m_constraintCreated;
	hknpWorldSignals::ConstraintDestroyedSignal m_constraintDestroyed;
	hknpWorldSignals::ConstraintEnabledSignal m_constraintEnabled;
	hknpWorldSignals::ConstraintDisabledSignal m_constraintDisabled;
	hknpWorldSignals::ImmediateConstraintAddedSignal m_immediateConstraintAdded;
	hknpWorldSignals::PreCollideSignal m_preCollide;
	hknpWorldSignals::PostCollideSignal m_postCollide;
	hknpWorldSignals::PreSolveSignal m_preSolve;
	hknpWorldSignals::PostSolveSignal m_postSolve;
};
class hknpWorld : public hkReferencedObject
{
public:
	enum SimulationStage {};
	hknpBodyManager m_bodyManager;
	hknpMotionManager m_motionManager;
	hknpConstraintManager m_constraintManager;
	hknpModifierManager* m_modifierManager;
	hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
	hkBlockStreamAllocator* m_stepLocalStreamAllocator;
	hknpSimulation* m_simulation;
	hknpSpaceSplitter* m_spaceSplitter;
	hknpBroadPhase* m_broadPhase;
	hkIntSpaceUtil m_intSpaceUtil;
	hkSimdFloat32 m_collisionTolerance;
	hknpCollisionCacheManager* m_collisionCacheManager;
	hknpCollisionDispatcher* m_collisionDispatcher;
	hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
	hkBool m_contactCachingEnabled;
	hkBlockStream<char> m_lastFrameContactData;
	hknpContactSolverType::Enum m_contactSolverType;
	hknpContactConstraintSolver* m_contactSolver;
	hknpConstraintAtomSolver* m_constraintAtomSolver;
	hknpSolverInfo m_solverInfo;
	hkBool m_enableSolverDynamicScheduling;
	hkArray<hknpSolverVelocity,hkContainerHeapAllocator> m_solverVelocities;
	hkArray<hknpSolverSumVelocity,hkContainerHeapAllocator> m_solverSumVelocities;
	hkBool m_deactivationEnabled;
	hknpDeactivationManager* m_deactivationManager;
	hkBool m_deleteCachesOnDeactivation;
	hknpWorldSignals m_signals;
	hkPrimaryCommandDispatcher* m_commandDispatcher;
	hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
	unsigned __int64 m_userData;
	hkVector4f m_gravity;
	hkRefPtr<hkReferencedObject> m_defaultModifierSet;
	hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
	hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
	hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
	hkBitField m_dirtyMaterials;
	hkBitField m_dirtyQualities;
	hknpShapeManager m_shapeManager;
	hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
	hknpNullShapeTagCodec* m_nullShapeTagCodec;
	hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
	hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
	hkBool m_consistencyChecksEnabled;
	hknpPostCollideTask* m_postCollideTask;
	hknpPostSolveTask* m_postSolveTask;
	hkEnum<hknpWorld::SimulationStage,unsigned int> m_simulationStage;
	hknpSimulationContext* m_simulationContext;
	hknpActionManager* m_actionManager;
	hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;
	hkBool m_mergeEventsBeforeDispatch;
	hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;
	hknpThreadSafetyCheck m_threadSafetyCheck;
};
struct hknpMotionIdBaseDiscriminant
{
};
class hkpConstraintData : public hkReferencedObject
{
public:
	enum ConstraintType {};
	unsigned __int64 m_userData;
};
class hknpConstraint
{
public:
	enum FlagsEnum {};
	hknpBodyId m_bodyIdA;
	hknpBodyId m_bodyIdB;
	hkRefPtr<hkpConstraintData> m_data;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_id;
	hkHandle<unsigned short,65535,hknpImmediateConstraintIdDiscriminant> m_immediateId;
	hkFlags<hknpConstraint::FlagsEnum,unsigned char> m_flags;
	hkEnum<hkpConstraintData::ConstraintType,unsigned char> m_type;
	const hkpConstraintAtom* m_atoms;
	unsigned short m_sizeOfAtoms;
	unsigned short m_sizeOfSchemas;
	unsigned char m_numSolverResults;
	unsigned char m_numSolverElemTemps;
	unsigned short m_runtimeSize;
	hkpConstraintRuntime* m_runtime;
	unsigned __int64 m_userData;
};
namespace hkBlockStreamBase {
	class Range
	{
	public:
		hkBlockStreamBase::Block* m_startBlock;
		unsigned short m_startByteLocation;
		unsigned short m_startBlockNumElements;
		int m_numElements;
	};
}
class hknpDeactivationManager
{
public:
	hknpWorld* m_world;
	hkArray<hknpDeactivationState,hkContainerHeapAllocator> m_deactivationStates;
	hkArray<hknpDeactivatedIsland *,hkContainerHeapAllocator> m_deactivatedIslands;
	hkArray<hkHandle<unsigned short,65535,hknpIslandIdDiscriminant>,hkContainerHeapAllocator> m_freeIslandIds;
	hkPointerMap<unsigned __int64,int,hkContainerHeapAllocator> m_bodyLinks;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesMarkedForDeactivation;
	hkArray<hkHandle<unsigned short,65535,hknpIslandIdDiscriminant>,hkContainerHeapAllocator> m_islandsMarkedForActivation;
	hkArray<hknpDeactivatedIsland *,hkContainerHeapAllocator> m_newlyDeactivatedIslands;
	hkArray<hkHandle<unsigned short,65535,hknpIslandIdDiscriminant>,hkContainerHeapAllocator> m_inactiveIslands;
	int m_totalGarbage;
	int m_garbageIterator;
	int m_garbageIteratorEnd;
	int m_largeIslandSize;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_newActivatedBodyIds;
	hkArray<hknpBodyIdPair,hkContainerHeapAllocator> m_activatedBodyPairsWithoutCache;
	hkArray<hknpCollisionCacheRange,hkContainerHeapAllocator> m_newActivatedCacheRanges;
};
struct hknpBodyCinfo
{
	const hknpShape* m_shape;
	hknpBodyId m_reservedBodyId;
	hknpMotionId m_motionId;
	hknpBodyQualityId m_qualityId;
	hknpMaterialId m_materialId;
	unsigned int m_collisionFilterInfo;
	hknpCollisionFlags m_flags;
	float m_collisionLookAheadDistance;
	hkStringPtr m_name;
	unsigned __int64 m_userData;
	hkVector4f m_position;
	hkQuaternionf m_orientation;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	hkRefPtr<hkLocalFrame> m_localFrame;
};
struct hknpMotionCinfo
{
	hknpMotionPropertiesId m_motionPropertiesId;
	hkBool m_enableDeactivation;
	float m_inverseMass;
	float m_massFactor;
	float m_maxLinearAccelerationDistancePerStep;
	float m_maxRotationToPreventTunneling;
	hkVector4f m_inverseInertiaLocal;
	hkVector4f m_centerOfMassWorld;
	hkQuaternionf m_orientation;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
};
class hknpConstraintCinfo
{
public:
	hkRefPtr<hkpConstraintData> m_constraintData;
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
	hkFlags<hknpConstraint::FlagsEnum,unsigned char> m_flags;
};
namespace hkBlockStreamBase {
	class Writer
	{
	public:
		hkBlockStreamBase::Stream* m_blockStream;
		hkBlockStreamBase::Block* m_currentBlock;
		int m_currentByteLocation;
		int m_currentBlockNumElems;
		hkThreadLocalBlockStreamAllocator* m_tlAllocator;
		hkBool m_finalized;
		int m_accessSize;
	};
}
template<> class hkBlockStream<unsigned char> : public hkBlockStreamBase::Stream
{
public:
	class Writer;
	class Writer : public hkBlockStreamBase::Writer
	{
	public:
	};
};
namespace hkBlockStreamBase {
	class LinkedRange : public hkBlockStreamBase::Range
	{
	public:
		hkBlockStreamBase::LinkedRange* m_next;
		unsigned char pad_0018[0x8];
	};
}
class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
public:
	unsigned char m_solverId;
	unsigned char pad_0021[0xf];
};
class hknpCsJacAndTempsRange : public hknpCsJacRange
{
public:
	hkBlockStreamBase::Range m_tempsRange;
};
class hknpCsAtomJacRange : public hknpCsJacAndTempsRange
{
public:
};
template<> class hknpGrid<hknpCsAtomJacRange>
{
public:
	hkArray<hknpCsAtomJacRange,hkContainerHeapAllocator> m_entries;
};
class hknpCsAtomJacGrid : public hknpGrid<hknpCsAtomJacRange>
{
public:
};
class hknpCsContactJacWriter : public hkBlockStream<unsigned char>::Writer
{
public:
	struct SolveStateInfo;
	struct SolveStateInfo
	{
		int totalBytes;
		int maxNumPoints;
	};
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
};
class hknpCsContactJacRange : public hknpCsJacAndTempsRange
{
public:
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
	unsigned char pad_0048[0x8];
};
template<> class hknpGrid<hknpCsContactJacRange>
{
public:
	hkArray<hknpCsContactJacRange,hkContainerHeapAllocator> m_entries;
};
class hknpCsContactJacGrid : public hknpGrid<hknpCsContactJacRange>
{
public:
};
class hknpSolverData : public hkBaseObject
{
public:
	struct ThreadData;
	unsigned char pad_0008[0x8];
	hknpCsContactJacGrid m_jacMovingGrid;
	hknpCsContactJacGrid m_jacFixedGrid;
	hknpCsAtomJacGrid m_jacConstraintsGrid;
	hkBlockStream<unsigned char> m_contactSolverTempsStream;
	hkArray<hknpSolverData::ThreadData,hkContainerHeapAllocator> m_threadData;
	hknpSimulationContext* m_simulationContext;
	unsigned char pad_0158[0x8];
};
class hkStepInfo
{
public:
	hkPadSpu<float> m_startTime;
	hkPadSpu<float> m_endTime;
	hkPadSpu<float> m_deltaTime;
	hkPadSpu<float> m_invDeltaTime;
};
// src: rebuilt from the listing and PDB layouts; timer record modelled on Havok 2014.1 hkMonitorStream.inl HK_TIMER_INTERN (hkMonitorStream.inl:162-168, hkMonitorStream.h:159-164)
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];

struct hkl_TimerCommand
{
    const char* m_commandAndMonitor;
    unsigned int m_time0;
    unsigned int m_time1;
};
struct hkl_MonitorStream
{
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

class hknpDeactivatedIsland
{
public:
    unsigned char pad_0000[0x59];
    hkBool m_isMarkedForActivation;
};

extern void hknpThreadSafetyCheck_acquireReadAccess(hknpThreadSafetyCheck* check);
extern void hknpThreadSafetyCheck_releaseReadAccess(hknpThreadSafetyCheck* check);

struct hkl_ReadCheck
{
    hknpThreadSafetyCheck* m_check;
    hkl_ReadCheck(hknpThreadSafetyCheck* check) : m_check(check) { hknpThreadSafetyCheck_acquireReadAccess(m_check); }
    ~hkl_ReadCheck() throw() { hknpThreadSafetyCheck_releaseReadAccess(m_check); }
};

void hknpCharacterRigidBody::checkSupport(const hkStepInfo& stepInfo, hknpCharacterSurfaceInfo& ground) const
{
    {
        hkl_MonitorStream* stream = (hkl_MonitorStream*)TlsGetValue(hkMonitorStream_m_instance);
        if (stream->m_end < stream->m_capacityMinus16)
        {
            hkl_TimerCommand* __restrict h = (hkl_TimerCommand*)stream->m_end;
            h->m_commandAndMonitor = "TtcheckSupport";
            h->m_time0 = (unsigned int)__rdtsc();
            stream->m_end += sizeof(hkl_TimerCommand);
        }
    }
    const hknpBody* body;
    {
        hknpWorld* world = m_world;
        hknpBodyId bid = m_bodyId;
        hkl_ReadCheck rc(&world->m_threadSafetyCheck);
        body = &world->m_bodyManager.m_bodies[(int)bid.value()];
    }
    if (!(body->m_flags.get() & 8) && !m_world->m_deactivationManager->m_deactivatedIslands[(int)body->m_indexIntoActiveListOrDeactivatedIslandId]->m_isMarkedForActivation)
    {
        ground.m_supportedState = (hknpCharacterSurfaceInfo::SupportedState)2;
    }
    else
    {
        hkArray<int,hkContainerHeapAllocator> contactIndices;
        contactIndices.reserve(20);
        ground.m_supportedState = findSupportingContacts(stepInfo, contactIndices);
        if (ground.m_supportedState != 0)
        {
            getGround(contactIndices, ground);
        }
    }
    {
        hkl_MonitorStream* stream = (hkl_MonitorStream*)TlsGetValue(hkMonitorStream_m_instance);
        if (stream->m_end < stream->m_capacityMinus16)
        {
            hkl_TimerCommand* __restrict h = (hkl_TimerCommand*)stream->m_end;
            h->m_commandAndMonitor = str_Et;
            h->m_time0 = (unsigned int)__rdtsc();
            stream->m_end += sizeof(hkl_TimerCommand);
        }
    }
}
}   // namespace ns_hknpCharacterRigidBody_checkSupport
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141a725d0  Havok/physics/physics/extensions/charactercontrol/rigidbody/hknpCharacterRigidBody.cpp:349
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCharacterRigidBody_onPostCollideSignal {
#define HK_DISABLE_MATH_CONSTRUCTORS



class hknpWorld;


template <int N>
struct hknpPaddedManifold
{
    void init(const hkVector4f& normal, const hkVector4f& position, float distance);

    char m_data[0x100];
};

class hknpSolverData
{
public:
    struct ContactMaterial
    {
        ContactMaterial() : m_friction(1.0f), m_maxImpulse(3.40282e38f), m_fractionOfClippedImpulseToApply(1.0f) {}

        float m_friction;
        float m_maxImpulse;
        float m_fractionOfClippedImpulseToApply;
    };

    virtual ~hknpSolverData();
    virtual void vf08();
    virtual void clear();
    virtual void addContact(hknpBodyId bodyIdA, hknpBodyId bodyIdB, const hknpPaddedManifold<0>* manifold,
        const hknpMaterial* materialA, const hknpMaterial* materialB, const ContactMaterial* contactMaterial,
        void* userData0, void* userData1);
};

class hknpCharacterRigidBodyListener;

class hknpCharacterRigidBody : public hkReferencedObject
{
public:
    struct ContactPointInfo
    {
        hkVector4f m_position;              // +0x00
        hkVector4f m_separatingNormal;      // +0x10
        hknpBodyId m_bodyId;                // +0x20
        hkUint32 m_shapeKey;                // +0x24
        hkUint32 m_materialId;              // +0x28
        hkUint32 m_userData;                // +0x2c
        hkUint8 m_contactType;              // +0x30
        hkUint8 m_isNew;                    // +0x31
    };

    void onPostCollideSignal(hknpWorld* world, hknpSolverData* collideOut);

    hknpBodyId m_bodyId;                                        // +0x10
    const hknpShape* m_shape;                                   // +0x18
    hknpWorld* m_world;                                         // +0x20
    hknpCharacterRigidBodyListener* m_listener;                 // +0x28
    hkVector4f m_up;                                            // +0x30
    float m_maxSlopeCosine;                                     // +0x40
    float m_maxSpeedForSimplexSolver;                           // +0x44
    float m_supportDistance;                                    // +0x48
    float m_hardSupportDistance;                                // +0x4c
    hkVector4f m_acceleration;                                  // +0x50
    float m_maxForce;                                           // +0x60
    hkArray<ContactPointInfo, hkContainerHeapAllocator> m_manifold;   // +0x68
};

class hknpCharacterRigidBodyListener
{
public:
    virtual ~hknpCharacterRigidBodyListener();
    virtual void vf08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual hkBool32 contactPointAddedCallback(const hknpCharacterRigidBody* characterRB,
        const hknpCharacterRigidBody::ContactPointInfo& point);
    virtual void onPostCollide(hknpCharacterRigidBody* characterRB, hknpSolverData* collideOut,
        hkArray<hknpCharacterRigidBody::ContactPointInfo, hkContainerHeapAllocator>& newContactPoints);
};

// src: PC_PDB_2019 0x141a725d0
void hknpCharacterRigidBody::onPostCollideSignal(hknpWorld* world, hknpSolverData* collideOut)
{
    hkArray<ContactPointInfo, hkContainerHeapAllocator> newContactPoints;
    if (m_listener)
        m_listener->onPostCollide(this, collideOut, newContactPoints);

    hknpMaterial blockingMaterial;
    blockingMaterial.m_dynamicFriction.setZero();
    blockingMaterial.m_staticFriction.setZero();

    for (int i = 0; i < m_manifold.getSize(); ++i)
    {
        ContactPointInfo& point = m_manifold[i];
        if (point.m_contactType != 1)
            continue;

        hknpPaddedManifold<0> manifold;
        manifold.init(point.m_separatingNormal, point.m_position, point.m_separatingNormal(3));
        hknpSolverData::ContactMaterial material;
        material.m_friction = (point.m_contactType == 1) ? 0.0f : 1.0f;
        collideOut->addContact(m_bodyId, point.m_bodyId, &manifold, &blockingMaterial, &blockingMaterial,
            &material, nullptr, nullptr);
    }

    if (newContactPoints.getSize())
    {
        for (int i = 0; i < newContactPoints.getSize(); ++i)
        {
            const ContactPointInfo& point = newContactPoints[i];
            if (m_listener && !m_listener->contactPointAddedCallback(this, point))
                continue;
            m_manifold.pushBack(point);

            hknpPaddedManifold<0> manifold;
            manifold.init(point.m_separatingNormal, point.m_position, point.m_separatingNormal.getComponent<3>().getReal());
            hknpSolverData::ContactMaterial material;
            material.m_friction = (point.m_contactType == 1) ? 0.0f : 1.0f;
            collideOut->addContact(m_bodyId, point.m_bodyId, &manifold, nullptr, nullptr, &material, nullptr, nullptr);
        }
    }
}
}   // namespace ns_hknpCharacterRigidBody_onPostCollideSignal
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141a72c10  Havok/physics/physics/extensions/charactercontrol/rigidbody/hknpCharacterRigidBody.cpp:441
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_TIMER_BEGIN")
#pragma push_macro("HK_TIMER_END")
namespace ns_hknpCharacterRigidBody_findSupportingContacts_ContactPointInfo {
// hknpCharacterRigidBody::findSupportingContacts: builds surface constraints from the manifold contacts whose other
// body is valid and added to the world, solves them with the simplex solver against a downward velocity, deduces
// the supported state, and writes the indices of the touching contacts that are not too steep.
// Written after the Havok 2014.1.0 SDK headers (hkArray, hkLocalArray, hkSimplexSolver, hkMonitorStream and the
// allocator headers), whose forced inline is __forceinline on this compiler; the hknp classes are private
// stand-ins from the Fallout 4 1.10.155 PDB layouts until include/ has them.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.h
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };
    struct TimerCommand : Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;
        __forceinline void setTime() { m_time0 = static_cast<hkUint32>(__rdtsc()); }
    };

    static hkMonitorStream* getInstancePtr() { return hkMonitorStream__m_instance.getData(); }
    static hkMonitorStream& getInstance() { return *getInstancePtr(); }
    __forceinline char* getEnd() { return m_end.val(); }
    __forceinline char* getCapacityMinus16() { return m_capacityMinus16.val(); }
    __forceinline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
    __forceinline void setEnd(char* ptr) { m_end = ptr; }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.inl
#define HK_TIMER_BEGIN(NAME, OBJECT) { hkMonitorStream& timerStreamRef = hkMonitorStream::getInstance(); if (timerStreamRef.memoryAvailable()) { hkMonitorStream::TimerCommand* timerCmd = reinterpret_cast<hkMonitorStream::TimerCommand*>(timerStreamRef.getEnd()); timerCmd->m_commandAndMonitor = "Tt" NAME; timerCmd->setTime(); timerStreamRef.setEnd(reinterpret_cast<char*>(timerCmd + 1)); } }
#define HK_TIMER_END() { hkMonitorStream& timerStreamRef = hkMonitorStream::getInstance(); if (timerStreamRef.memoryAvailable()) { hkMonitorStream::TimerCommand* timerCmd = reinterpret_cast<hkMonitorStream::TimerCommand*>(timerStreamRef.getEnd()); timerCmd->m_commandAndMonitor = "Et"; timerCmd->setTime(); timerStreamRef.setEnd(reinterpret_cast<char*>(timerCmd + 1)); } }

// src: Havok 2014.1.0 SDK, Common/Base/Container/LocalArray/hkLocalArray.h
template <typename LocalElement>
class hkLocalArray : public hkArray<LocalElement>
{
public:
    hkLocalArray(int count) : m_initialCapacity(count)
    {
        this->m_data = count ? hkAllocateStack<LocalElement>(count) : 0;
        this->m_capacityAndFlags = count | hkArray<LocalElement>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    hkBool wasReallocated() const { return m_localMemory != this->m_data; }
    ~hkLocalArray()
    {
        if (wasReallocated() != true)
        {
            hkArray<LocalElement>::clear();
        }
        hkDeallocateStack<LocalElement>(m_localMemory, m_initialCapacity);
    }

    LocalElement* m_localMemory;
    int m_initialCapacity;
};

// src: Havok 2014.1.0 SDK, Common/Internal/SimplexSolver/hkSimplexSolver.h
struct hkSurfaceConstraintInfo
{
    hkVector4f m_plane;
    hkVector4f m_velocity;
    float m_staticFriction;
    float m_extraUpStaticFriction;
    float m_extraDownStaticFriction;
    float m_dynamicFriction;
    int m_priority;
};

struct hkSurfaceConstraintInteraction
{
    unsigned char m_touched;
    unsigned char m_stopped;
    float m_surfaceTime;
    float m_penaltyDistance;
    int m_status;
};

struct hkSimplexSolverInput
{
    hkSimplexSolverInput()
    {
        m_upVector.setConstant<HK_QUADREAL_0100>();
        m_maxSurfaceVelocity.setAll(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
        m_position.setZero();
    }

    hkVector4f m_position;
    hkVector4f m_velocity;
    hkVector4f m_maxSurfaceVelocity;
    hkVector4f m_upVector;
    float m_deltaTime;
    float m_minDeltaTime;
    hkSurfaceConstraintInfo* m_constraints;
    int m_numConstraints;
};

struct hkSimplexSolverOutput
{
    hkVector4f m_position;
    hkVector4f m_velocity;
    float m_deltaTime;
    hkSurfaceConstraintInteraction* m_planeInteractions;
};

extern "C" void hkSimplexSolverSolve(const hkSimplexSolverInput& input, hkSimplexSolverOutput& output);

// src: PDB 1.10.155 (member layout)
class hkStepInfo
{
public:
    hkPadSpu<float> m_startTime;
    hkPadSpu<float> m_endTime;
    hkPadSpu<float> m_deltaTime;
    hkPadSpu<float> m_invDeltaTime;
};

struct hknpBodyId
{
    int m_index;
    int getIndex() const { return m_index; }
};

struct hkContactPoint
{
    hkVector4f m_position;
    hkVector4f m_separatingNormal;
};

class hknpBody
{
public:
    enum Flags
    {
        IS_STATIC = 1,
        IS_DYNAMIC = 2,
        IS_KEYFRAMED = 4,
        IS_ACTIVE = 8
    };

    uint8_t unknown000[0x40];
    int m_flags;
    uint8_t unknown044[0x28];
    unsigned int m_broadPhaseId;
    uint8_t unknown070[0x20];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    // src: PDB 1.10.155 (the scoped accessor and its reference member; access 0 is the read access)
    template <int ACCESS>
    struct Accessor
    {
        Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
        ~Accessor() { m_owner.releaseReadAccess(); }

        hknpThreadSafetyCheck& m_owner;
    };

private:
    uint64_t unknown000;
    uint8_t unknown008[0x28];
    hkBool m_enabled;
    uint8_t unknown031[7];
};

class hknpCharacterRigidBodyListener;
class hknpWorld
{
public:
    unsigned int isBodyValid(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> accessor(m_threadSafetyCheck);
        unsigned int validFlag;
        if (bodyId.getIndex() != 0x7fffffff && static_cast<unsigned int>(bodyId.getIndex()) < static_cast<unsigned int>(m_bodies.getCapacity()) &&
            (m_bodies[bodyId.getIndex()].m_flags & (hknpBody::IS_STATIC | hknpBody::IS_DYNAMIC)) != 0)
        {
            validFlag = 1;
        }
        else
        {
            validFlag = 0;
        }
        return validFlag;
    }

    // Q14: forced inline, inferred from the game's bytes (the check is inlined in this function); as a plain inline it
    // stays a call here and the function comes out 2076 bytes with 110 differing instructions.
    __forceinline unsigned int isBodyAdded(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> accessor(m_threadSafetyCheck);
        unsigned int addedFlag = isBodyValid(bodyId) && m_bodies[bodyId.getIndex()].m_broadPhaseId + 1 != 0;
        return addedFlag;
    }

    const hknpBody& getBodyUnchecked(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> accessor(m_threadSafetyCheck);
        return m_bodies[bodyId.getIndex()];
    }

    uint8_t unknown000[0x20];
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    uint8_t unknown030[0x660];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PDB 1.10.155 (member layout)
struct hknpCharacterSurfaceInfo
{
    enum SupportedState
    {
        UNSUPPORTED = 0,
        SLIDING = 1,
        SUPPORTED = 2
    };

    hkBool m_isSurfaceDynamic;
    hkEnum<SupportedState, unsigned char> m_supportedState;
    float m_surfaceDistanceExcess;
    hkVector4f m_surfaceNormal;
    hkVector4f m_surfaceVelocity;
};

// src: PDB 1.10.155 (member layout)
class hknpCharacterRigidBody : public hkReferencedObject
{
public:
    struct ContactPointInfo
    {
        enum ContactType
        {
            CONTACT_DISABLED = 1
        };

        hkContactPoint m_contactPoint;
        hknpBodyId m_otherBodyId;
        float m_stickyFactor;
        unsigned int m_characterShapeKey;
        unsigned int m_otherBodyShapeKey;
        hkEnum<ContactType, unsigned char> m_contactType;
        hkDebugOnlyMember<hkBool> m_debugWasOtherBodyRemoved;
    };

protected:
    // src: PC_PDB_2019 0x141a72c10
    hknpCharacterSurfaceInfo::SupportedState findSupportingContacts(const hkStepInfo& stepInfo, hkArray<int, hkContainerHeapAllocator>& contactIndicesOut, const hkArray<ContactPointInfo, hkContainerHeapAllocator>& manifold) const;

    hknpBodyId m_bodyId;
    const hknpShape* m_shape;
    hknpWorld* m_world;
    hkRefPtr<hknpCharacterRigidBodyListener> m_listener;
    hkVector4f m_up;
    float m_maxSlopeCosine;
    float m_maxSpeedForSimplexSolver;
    float m_supportDistance;
    float m_hardSupportDistance;
    hkVector4f m_acceleration;
    float m_maxForce;
    hkArray<ContactPointInfo, hkContainerHeapAllocator> m_manifold;
};

hknpCharacterSurfaceInfo::SupportedState hknpCharacterRigidBody::findSupportingContacts(const hkStepInfo& stepInfo, hkArray<int, hkContainerHeapAllocator>& contactIndicesOut, const hkArray<ContactPointInfo, hkContainerHeapAllocator>& manifold) const
{
    HK_TIMER_BEGIN("findSupportingContacts", 0);

    const int localPlaneCapacity = 20;
    hkLocalArray<hkSurfaceConstraintInfo> constraints(localPlaneCapacity);
    hkLocalArray<int> contacts(localPlaneCapacity);

    hknpCharacterSurfaceInfo::SupportedState resultState = hknpCharacterSurfaceInfo::SUPPORTED;

    for (int contactIndex = 0; contactIndex < manifold.getSize(); ++contactIndex)
    {
        const ContactPointInfo& contactInfo = manifold[contactIndex];
        if (contactInfo.m_contactType.val() == ContactPointInfo::CONTACT_DISABLED)
        {
            continue;
        }
        if (!m_world->isBodyValid(contactInfo.m_otherBodyId))
        {
            continue;
        }
        if (!m_world->isBodyAdded(contactInfo.m_otherBodyId))
        {
            continue;
        }

        contacts.pushBack(contactIndex);

        hkSurfaceConstraintInfo& planeConstraint = constraints.expandOne();
        planeConstraint.m_plane = contactInfo.m_contactPoint.m_separatingNormal;
        planeConstraint.m_velocity.setZero();
        planeConstraint.m_staticFriction = 0.0f;
        planeConstraint.m_dynamicFriction = 0.0f;
        planeConstraint.m_extraUpStaticFriction = 0.0f;
        planeConstraint.m_extraDownStaticFriction = 0.0f;

        const hknpBody& otherBody = m_world->getBodyUnchecked(contactInfo.m_otherBodyId);
        const int otherFlags = otherBody.m_flags;   // Q14: the other body flags, kept for the bytes (the PDB lists no such local)
        if (otherFlags & hknpBody::IS_STATIC)
        {
            planeConstraint.m_priority = 2;
        }
        else
        {
            planeConstraint.m_priority = (static_cast<unsigned char>(otherFlags) >> 2) & 1;
        }
    }

    hkLocalArray<hkSurfaceConstraintInteraction> interactions(constraints.getSize());

    hkVector4f downwardVelocity;
    downwardVelocity.setMul(hkSimdFloat32::fromFloat(-m_supportDistance * stepInfo.m_invDeltaTime), m_up);

    hkSimplexSolverOutput output;
    {
        hkSimplexSolverInput input;
        input.m_position.setZero();
        input.m_constraints = constraints.begin();
        input.m_numConstraints = constraints.getSize();
        input.m_velocity = downwardVelocity;
        input.m_deltaTime = stepInfo.m_deltaTime;
        input.m_minDeltaTime = stepInfo.m_deltaTime;
        input.m_upVector = m_up;
        input.m_maxSurfaceVelocity.setAll(m_maxSpeedForSimplexSolver);
        output.m_planeInteractions = interactions.begin();

        interactions.setSize(input.m_numConstraints);
        constraints.setSize(input.m_numConstraints);

        hkSimplexSolverSolve(input, output);
    }

    if (output.m_velocity.equals3(downwardVelocity, 1.1920929e-07f))
    {
        resultState = hknpCharacterSurfaceInfo::UNSUPPORTED;
    }
    else
    {
        const hkSimdFloat32 squaredOutputSpeed = output.m_velocity.lengthSquared<3>();
        if (squaredOutputSpeed < hkSimdFloat32::fromFloat(0.001f))
        {
            resultState = hknpCharacterSurfaceInfo::SUPPORTED;
        }
        else
        {
            const hkSimdFloat32 velocityUpDot = output.m_velocity.dot<3>(m_up);
            const hkSimdFloat32 slopeCosine = hkSimdFloat32::fromFloat(m_maxSlopeCosine);   // Q14: the slope cosine factor, kept for the bytes (the PDB lists no such local)
            if (squaredOutputSpeed - velocityUpDot * velocityUpDot < squaredOutputSpeed * slopeCosine * slopeCosine)
            {
                resultState = hknpCharacterSurfaceInfo::SLIDING;
            }
            else
            {
                resultState = hknpCharacterSurfaceInfo::SUPPORTED;
            }
        }
    }

    if (resultState != hknpCharacterSurfaceInfo::UNSUPPORTED)
    {
        int touchingCount = 0;
        const int constraintCount = constraints.getSize();
        const hkSimdFloat32 nonVerticalThreshold = hkSimdFloat32::fromFloat(0.08f);   // Q14: the non-vertical dot threshold, kept for the bytes (the PDB lists no such local)
        for (int constraintIndex = 0; constraintIndex < constraintCount; ++constraintIndex)
        {
            if (interactions[constraintIndex].m_touched && constraints[constraintIndex].m_plane.dot<3>(m_up) > nonVerticalThreshold)
            {
                contactIndicesOut.pushBack(contacts[constraintIndex]);
                ++touchingCount;
            }
        }
        if (touchingCount == 0)
        {
            resultState = hknpCharacterSurfaceInfo::UNSUPPORTED;
        }
    }

    HK_TIMER_END();

    return resultState;
}
}   // namespace ns_hknpCharacterRigidBody_findSupportingContacts_ContactPointInfo
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_TIMER_BEGIN")
#pragma pop_macro("HK_TIMER_END")
