// Functions of Havok/animation/physicsbridge/ragdoll/hknpRagdoll in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <xmmintrin.h>
#include <cstdint>
#include "shared/ConstructedObject.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HashSlot.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "fields/hknpRagdollData.h"
#include "types/hkpConstraintData.h"

// @f4 0x1418db200  Havok/animation/physicsbridge/ragdoll/hknpRagdoll.cpp:24
namespace ns_hknpRagdollData_ctor {
extern uint8_t hknpRagdollData_vftable[];
void hknpPhysicsSystemData_ctor_CellHfCollision();

uint64_t * hknpRagdollData_ctor(uint64_t *self)

{
  hknpPhysicsSystemData_ctor_CellHfCollision();
  *self = (uint64_t)hknpRagdollData_vftable;
  self[0xf] = 0;
  self[0x10] = 0;
  *(uint32_t *)(self + 0x11) = 0;
  *(uint32_t *)&((fields::hknpRagdollData *)self)->m_boneToBodyMap_m_capacityAndFlags = 0x80000000;
  return self;
}
}   // namespace ns_hknpRagdollData_ctor

// @f4 0x1418db250  Havok/animation/physicsbridge/ragdoll/hknpRagdoll.cpp:29
// Base constructor of the object.
void hknpPhysicsSystemData_ctor_hkFinishLoadedObjectFlag(ConstructedObject* object);

extern const char hknpRagdollData_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* hknpRagdollData_ctor_hkFinishLoadedObjectFlag(ConstructedObject* object)
{
    hknpPhysicsSystemData_ctor_hkFinishLoadedObjectFlag(object);
    object->vtable = &hknpRagdollData_vftable;
    return object;
}

// @f4 0x1418db280  Havok/animation/physicsbridge/ragdoll/hknpRagdoll.cpp:34
namespace ns_hknpRagdollData_ctor_hknpPhysicsSystemData_hkaSkeleton {
// src: PC_PDB_2019 0x1418db280
union PackedReferenceCount{long bits;struct{unsigned short references,size;}words;struct{unsigned references:16;unsigned size:16;}fields;};
class hkReferencedObject{public:virtual void slot0();virtual void slot1();virtual void getClassType();virtual void DeleteThis();mutable PackedReferenceCount count;void Add()const{if(count.words.size){long before,after;do{before=count.bits;PackedReferenceCount next;next.bits=before;++next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);}}};
class hkaSkeleton:public hkReferencedObject{public:void*f10;void*f18;void*f20;void*f28;int countBones;};
class hknpPhysicsSystemData:public hkReferencedObject{public:void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void*f40;void*f48;void*f50;void*f58;void*f60;void*f68;void*f70; hknpPhysicsSystemData();};
template<class T>class hkRefPtr{public:T*p;hkRefPtr(T*value){if(value)value->Add();p=value;}};
extern unsigned char hkContainerHeapAllocator_s_alloc;void hkArrayUtil_reserve(unsigned*,void*,void*,int,int);
template<class T>class hkArray{public:T*data;int size,capacity;hkArray():data(0),size(0),capacity((int)0x80000000){}void SetSize(int n){int cap=capacity&0x3fffffff;if(cap<n){unsigned result;hkArrayUtil_reserve(&result,&hkContainerHeapAllocator_s_alloc,this,n<2*cap?2*cap:n,sizeof(T));}size=n;}};
class hknpRagdollData:public hknpPhysicsSystemData{public:hkRefPtr<const hkaSkeleton>m_skeleton;hkArray<int>m_boneToBodyMap;hknpRagdollData(const hknpPhysicsSystemData*,const hkaSkeleton*);void copyPhysicsSystemData(const hknpPhysicsSystemData*);};
hknpRagdollData::hknpRagdollData(const hknpPhysicsSystemData*system,const hkaSkeleton*skeleton):hknpPhysicsSystemData(),m_skeleton(skeleton),m_boneToBodyMap(){copyPhysicsSystemData(system);m_boneToBodyMap.SetSize(m_skeleton.p->countBones);for(int i=0;i<m_skeleton.p->countBones;++i)m_boneToBodyMap.data[i]=i;}
}   // namespace ns_hknpRagdollData_ctor_hknpPhysicsSystemData_hkaSkeleton

// @f4 0x1418db390  Havok/animation/physicsbridge/ragdoll/hknpRagdoll.cpp:46
namespace ns_hknpRagdollData_ctor_hkArrayBase {
class hknpPhysicsSystemData;
struct Heap;struct HeapVtable{void* v0;void* v1;void* v2;void* (*Allocate)(Heap*,int*);void (*Free)(Heap*,void*,int);};struct Heap{HeapVtable* vtable;void* Allocate(int* n){return vtable->Allocate(this,n);}void Free(void* p,int n){vtable->Free(this,p,n);}};extern Heap hkContainerHeapAllocator_s_alloc;
extern void* hknpRagdollData_vftable[];
struct hkaSkeleton{void* vtable;union Count{long raw;struct{unsigned short references,size;} words;}count;void AddReference(){if(count.words.size){long expected,desired;do{expected=count.raw;desired=(expected&~0xffff)|((expected+1)&0xffff);}while(_InterlockedCompareExchange(&count.raw,desired,expected)!=expected);}}};
struct Array{int* data;int count,capacity;void Init(){data=0;count=0;capacity=0x80000000u;}};
struct hknpRagdollData{void* vtable;
void* p8;void* p10;void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void* p48;void* p50;void* p58;void* p60;void* p68;void* p70;hkaSkeleton* ref;Array array;void hknpPhysicsSystemData_ctor_CellHfCollision(void*);void hknpRagdollData_copyPhysicsSystemData(void*);hknpRagdollData* hknpRagdollData_ctor_hknpPhysicsSystemData(void*,hkaSkeleton*,const Array&);};
hknpRagdollData* hknpRagdollData::hknpRagdollData_ctor_hknpPhysicsSystemData(void* system,hkaSkeleton* skeleton,const Array& boneToBodyMap){hknpPhysicsSystemData_ctor_CellHfCollision(system);vtable=hknpRagdollData_vftable;if(skeleton)skeleton->AddReference();ref=skeleton;array.Init();hknpRagdollData_copyPhysicsSystemData(system);
 if((array.capacity&0x3fffffff)<boneToBodyMap.count){if(array.capacity>=0)hkContainerHeapAllocator_s_alloc.Free(array.data,(array.capacity&0x3fffffff)*4);int bytes=boneToBodyMap.count*4;array.data=(int*)hkContainerHeapAllocator_s_alloc.Allocate(&bytes);array.capacity=bytes/4;}
 int n=boneToBodyMap.count;array.count=n;int* d=array.data;int* s=boneToBodyMap.data;for(int i=0;i<n;++i)d[i]=s[i];return this;
}
}   // namespace ns_hknpRagdollData_ctor_hkArrayBase

// @f4 0x1418dbee0  Havok/animation/physicsbridge/ragdoll/hknpRagdoll.cpp:64
namespace ns_hknpRagdollData_checkConsistency {
// src: PC_PDB_2019 (hknpRagdollData), 144 bytes
class hknpRagdollData {
public:
    virtual void checkConsistency() const;
};

// The base ragdoll data has no consistency checks of its own.
// src: PC_PDB_2019 0x1418dbee0
void hknpRagdollData::checkConsistency() const
{
}
}   // namespace ns_hknpRagdollData_checkConsistency

// @f4 0x1418dc000  Havok/animation/physicsbridge/ragdoll/hknpRagdoll.cpp:112
namespace ns_hknpRagdoll_dtor {
struct hknpRagdoll;
struct hkMemoryAllocator;

class hkaSkeleton;
struct hknpRagdoll
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    hkaSkeleton* m_skeleton; // +0x40
    void* m_boneToBodyMap_m_data; // +0x48
    int m_boneToBodyMap_m_size; // +0x50
    int m_boneToBodyMap_m_capacityAndFlags; // +0x54
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void*, int);
};

extern unsigned char hknpRagdoll_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hknpPhysicsSystem_dtor(void*);

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hknpRagdoll_dtor(hknpRagdoll* apArg1)
{
    apArg1->m0 = hknpRagdoll_vftable;
    int value = (&apArg1->m_boneToBodyMap_m_capacityAndFlags)[0];
    apArg1->m_boneToBodyMap_m_size = 0;
    if (value >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_boneToBodyMap_m_data, (value & 0x3fffffff) * 4);
    }
    apArg1->m_boneToBodyMap_m_data = 0;
    (&apArg1->m_boneToBodyMap_m_capacityAndFlags)[0] = 0x80000000;
    if (apArg1->m_skeleton != 0)
    {
        HkRemoveReference(apArg1->m_skeleton);
    }
    apArg1->m_skeleton = 0;
    hknpPhysicsSystem_dtor(apArg1);
}
}   // namespace ns_hknpRagdoll_dtor

// @f4 0x1418dc0c0  Havok/animation/physicsbridge/ragdoll/hknpRagdoll.cpp:116
extern unsigned char hkQsTransformf_identityStorage_2[];
void hknpRagdoll_getPoseWorldSpace_2(void*, void*, void*, int);

void hknpRagdoll_getPoseWorldSpace(void* apArg1, void* apArg2)
{
    hknpRagdoll_getPoseWorldSpace_2(apArg1, apArg2, hkQsTransformf_identityStorage_2, 0);
}

// @f4 0x1418dc0e0  Havok/animation/physicsbridge/ragdoll/hknpRagdoll.cpp:123
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpRagdoll_getPoseWorldSpace_2 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_2
class hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
  hkArray<hkaBone> m_bones;
  hkArray<hkQsTransformf> m_referencePose;
};
class hkaSkeletonUtils {
public:
  static void getModelSpaceScale(const hkaSkeleton &, const hkQsTransformf *,
                                 int, hkVector4f &);
};
struct hknpWorld {
  char m_header[16];
  struct BodyManager {
    hknpWorld *m_world;
    void *m_motionManager;
    hkArray<hknpBody> m_bodies;
  } m_bodyManager;
};
class hknpPhysicsSystemData;
class hknpRagdoll : public hkReferencedObject {
public:
  const hknpPhysicsSystemData* m_data;
  hknpWorld *m_world;
  hkArray<hknpBodyId> m_bodyIds;
  hkArray<unsigned> m_constraintIds;
  const hkaSkeleton *m_skeleton;
  hkArray<int> m_boneToBodyMap;
  hknpBodyId getBodyId(int bone) const {
    int index = m_boneToBodyMap[bone];
    return index != -1 ? hknpBodyId(m_bodyIds[index].value())
                       : hknpBodyId(0x7fffffff);
  }
  void getPoseWorldSpace(hkQsTransformf *, const hkQsTransformf &,
                         const hkQsTransformf *) const;
};

// src: PC_PDB_2019 0x1418dc0e0
void hknpRagdoll::getPoseWorldSpace(
    hkQsTransformf *poseWorldSpaceOut, const hkQsTransformf &worldFromModel,
    const hkQsTransformf *localSpacePoseForUnmappedBonesOptional) const {
  if (!localSpacePoseForUnmappedBonesOptional)
    localSpacePoseForUnmappedBonesOptional =
        m_skeleton->m_referencePose.begin();
  for (int i = 0; i < m_skeleton->m_bones.getSize(); ++i) {
    hknpBodyId body = getBodyId(i);
    if (body.isValid()) {
      poseWorldSpaceOut[i].setFromTransformNoScale(
          m_world->m_bodyManager.m_bodies[body.value()].m_transform);
      hkaSkeletonUtils::getModelSpaceScale(*m_skeleton,
                                           m_skeleton->m_referencePose.begin(),
                                           i, poseWorldSpaceOut[i].m_scale);
    } else {
      const int parent = m_skeleton->m_parentIndices[i];
      hkQsTransformf parentWorld;
      if (parent >= 0)
        parentWorld = poseWorldSpaceOut[parent];
      else
        parentWorld = worldFromModel;
      hkQsTransformf &out = poseWorldSpaceOut[i];
      const hkQsTransformf &local = localSpacePoseForUnmappedBonesOptional[i];
      hkVector4f u;
      u._setRotatedDir(parentWorld.m_rotation, local.m_translation);
      out.m_translation.setAdd(parentWorld.m_translation, u);
      const hkVector4f a = parentWorld.m_rotation.getImag(),
                       b = local.m_rotation.getImag();
      const hkSimdFloat32 aw = parentWorld.m_rotation.getRealPart(),
                          bw = local.m_rotation.getRealPart();
      hkVector4f v;
      v.setCross(a, b);
      __m128 left = _mm_mul_ps(aw.m_real, b.m_quad),
             right = _mm_mul_ps(bw.m_real, a.m_quad);
      v.m_quad = _mm_add_ps(v.m_quad, left);
      v.m_quad = _mm_add_ps(v.m_quad, right);
      const hkSimdFloat32 w = aw * bw - a.dot<3>(b);
      out.m_rotation.m_vec.setXYZ_W(v, w);
      out.m_scale.setMul(parentWorld.m_scale, local.m_scale);
    }
  }
}
}   // namespace ns_hknpRagdoll_getPoseWorldSpace_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1418dc360  Havok/animation/physicsbridge/ragdoll/hknpRagdoll.cpp:160
namespace ns_hknpRagdoll_setPoseWorldSpace {
struct hknpBodyIdBaseDiscriminant;

typedef hkHandle<hkUint32, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

struct hknpActivationBehavior {
    enum Enum { KEEP_DEACTIVATED, ACTIVATE };
};

class hknpWorld : public hkReferencedObject {
public:
    void setBodyTransform(hknpBodyId id, const hkTransformf& transform, hknpActivationBehavior::Enum activation);
    void setBodyLinearVelocity(hknpBodyId id, const hkVector4f& velocity);
    void setBodyAngularVelocity(hknpBodyId id, const hkVector4f& velocity);
};

class hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

class hknpPhysicsSystemData;
class hknpPhysicsSystem : public hkReferencedObject {
protected:
    hkRefPtr<const hknpPhysicsSystemData> m_data;
    hkRefPtr<hknpWorld> m_world;
    hkArray<hknpBodyId> m_bodyIds;
    hkArray<hknpConstraintId> m_constraintIds;
};

class hknpRagdoll : public hknpPhysicsSystem {
public:
    void setPoseWorldSpace(const hkQsTransformf* poseWorld);

private:
    hknpBodyId getBodyIdOfBone(int boneIndex) const
    {
        const int bodyIndex = m_boneToBodyMap[boneIndex];
        return bodyIndex != -1 ? m_bodyIds[bodyIndex] : hknpBodyId(hknpBodyId::invalid());
    }

    hkRefPtr<const hkaSkeleton> m_skeleton;
    hkArray<int> m_boneToBodyMap;
};

extern const hkVector4f g_vectorfConstants_2_m128_f32_0;

// src: PC_PDB_2019 0x1418dc360
void hknpRagdoll::setPoseWorldSpace(const hkQsTransformf* poseWorldSpaceIn)
{
    for (int boneIndex = 0; boneIndex < m_skeleton->m_bones.getSize(); ++boneIndex) {
        const hknpBodyId body = getBodyIdOfBone(boneIndex);
        if (body.isValid()) {
            hkTransformf bodyTransform;
            poseWorldSpaceIn[boneIndex].copyToTransformNoScale(bodyTransform);
            m_world->setBodyTransform(body, bodyTransform, hknpActivationBehavior::ACTIVATE);
            m_world->setBodyLinearVelocity(body, g_vectorfConstants_2_m128_f32_0);
            m_world->setBodyAngularVelocity(body, g_vectorfConstants_2_m128_f32_0);
        }
    }
}
}   // namespace ns_hknpRagdoll_setPoseWorldSpace

// @f4 0x1418dc460  Havok/animation/physicsbridge/ragdoll/hknpRagdoll.cpp:176
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hknpRagdoll_getPoseModelSpace {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2
class hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
  hkArray<hkaBone> m_bones;
  hkArray<hkQsTransformf> m_referencePose;
};
class hkaSkeletonUtils {
public:
  static void getModelSpaceScale(const hkaSkeleton &, const hkQsTransformf *,
                                 int, hkVector4f &);
};
struct hknpActivationBehavior {
  enum Enum { ZERO_VELOCITY_THRESHOLD, ACTIVATE };
};
struct hknpWorld {
  void setBodyTransform(hknpBodyId, const hkTransformf &, hknpActivationBehavior::Enum);
  void setBodyLinearVelocity(hknpBodyId, const hkVector4f &);
  void setBodyAngularVelocity(hknpBodyId, const hkVector4f &);
  char m_header[16];
  struct BodyManager {
    hknpWorld *m_world;
    void *m_motionManager;
    hkArray<hknpBody> m_bodies;
  } m_bodyManager;
};
class hknpPhysicsSystemData;
class hknpRagdoll : public hkReferencedObject {
public:
  const hknpPhysicsSystemData* m_data;
  hknpWorld *m_world;
  hkArray<hknpBodyId> m_bodyIds;
  hkArray<unsigned> m_constraintIds;
  const hkaSkeleton *m_skeleton;
  hkArray<int> m_boneToBodyMap;
  hknpBodyId getBodyId(int bone) const {
    int index = m_boneToBodyMap[bone];
    return index != -1 ? hknpBodyId(m_bodyIds[index].value())
                       : hknpBodyId(0x7fffffff);
  }
  void getPoseWorldSpace(hkQsTransformf *poseWorldSpaceOut) const;
  void getPoseModelSpace(hkQsTransformf *, const hkQsTransformf &) const;
};

// src: PC_PDB_2019 0x1418dc460
void hknpRagdoll::getPoseModelSpace(hkQsTransformf *poseModelSpaceOut,
                                    const hkQsTransformf &worldFromModel) const {
  getPoseWorldSpace(poseModelSpaceOut);
  const int numBones = m_skeleton->m_bones.getSize();
  hkQsTransformf modelFromWorld;
  modelFromWorld.setInverse(worldFromModel);
  for (int i = 0; i < numBones; ++i)
    poseModelSpaceOut[i].setMul(modelFromWorld, poseModelSpaceOut[i]);
}
}   // namespace ns_hknpRagdoll_getPoseModelSpace
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1418dc8d0  Havok/animation/physicsbridge/ragdoll/hknpRagdoll.cpp:217
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hknpRagdoll_setPoseAndVelocitiesModelSpace {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2
class hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
  hkArray<hkaBone> m_bones;
  hkArray<hkQsTransformf> m_referencePose;
};
class hkaSkeletonUtils {
public:
  static void getModelSpaceScale(const hkaSkeleton &, const hkQsTransformf *,
                                 int, hkVector4f &);
};
struct hknpActivationBehavior {
  enum Enum { ZERO_VELOCITY_THRESHOLD, ACTIVATE };
};
struct hknpWorld {
  void setBodyTransform(hknpBodyId, const hkTransformf &, hknpActivationBehavior::Enum);
  void setBodyLinearVelocity(hknpBodyId, const hkVector4f &);
  void setBodyAngularVelocity(hknpBodyId, const hkVector4f &);
  char m_header[16];
  struct BodyManager {
    hknpWorld *m_world;
    void *m_motionManager;
    hkArray<hknpBody> m_bodies;
  } m_bodyManager;
};
class hknpPhysicsSystemData;
class hknpRagdoll : public hkReferencedObject {
public:
  const hknpPhysicsSystemData* m_data;
  hknpWorld *m_world;
  hkArray<hknpBodyId> m_bodyIds;
  hkArray<unsigned> m_constraintIds;
  const hkaSkeleton *m_skeleton;
  hkArray<int> m_boneToBodyMap;
  hknpBodyId getBodyId(int bone) const {
    int index = m_boneToBodyMap[bone];
    return index != -1 ? hknpBodyId(m_bodyIds[index].value())
                       : hknpBodyId(0x7fffffff);
  }
  void setPoseAndVelocitiesModelSpace(const hkQsTransformf *poseModelSpaceA, const hkQsTransformf &worldFromModelA,
                                      const hkQsTransformf *poseModelSpaceB, const hkQsTransformf &worldFromModelB,
                                      float timestep);
};

// src: PC_PDB_2019 0x1418dc8d0
void hknpRagdoll::setPoseAndVelocitiesModelSpace(const hkQsTransformf *poseModelSpaceA,
                                                 const hkQsTransformf &worldFromModelA,
                                                 const hkQsTransformf *poseModelSpaceB,
                                                 const hkQsTransformf &worldFromModelB, float timestep) {
  const hkReal invTimestep = 1.0f / timestep;
  const int numBones = m_skeleton->m_bones.getSize();
  for (int i = 0; i < numBones; ++i) {
    hknpBodyId bodyId = getBodyId(i);
    if (bodyId.isValid()) {
      hkQsTransformf rbTransformA;
      rbTransformA.setMul(worldFromModelA, poseModelSpaceA[i]);
      rbTransformA.m_rotation.normalize();
      hkQsTransformf rbTransformB;
      rbTransformB.setMul(worldFromModelB, poseModelSpaceB[i]);
      rbTransformB.m_rotation.normalize();
      hkTransformf bodyTransform;
      rbTransformB.copyToTransformNoScale(bodyTransform);
      m_world->setBodyTransform(bodyId, bodyTransform, hknpActivationBehavior::ACTIVATE);
      hkVector4f linearVelocity;
      linearVelocity.setSub(rbTransformB.m_translation, rbTransformA.m_translation);
      linearVelocity.mul(hkSimdFloat32::fromFloat(invTimestep));
      m_world->setBodyLinearVelocity(bodyId, linearVelocity);
      hkVector4f angularVelocity;
      hkQuaternionf quatDif;
      quatDif.setMulInverse(rbTransformB.m_rotation, rbTransformA.m_rotation);
      quatDif.normalize();
      if (!quatDif.hasValidAxis()) {
        angularVelocity.setZero();
      } else {
        const hkReal angle = quatDif.getAngle();
        quatDif.getAxis(angularVelocity);
        angularVelocity.mul(hkSimdFloat32::fromFloat(angle * invTimestep));
      }
      m_world->setBodyAngularVelocity(bodyId, angularVelocity);
    }
  }
}
}   // namespace ns_hknpRagdoll_setPoseAndVelocitiesModelSpace
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1418dce70  Havok/animation/physicsbridge/ragdoll/hknpRagdoll.cpp:272
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hknpRagdoll_getWorldFromBoneTransform {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2
class hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
  hkArray<hkaBone> m_bones;
  hkArray<hkQsTransformf> m_referencePose;
};
class hkaSkeletonUtils {
public:
  static void getModelSpaceScale(const hkaSkeleton &, const hkQsTransformf *,
                                 int, hkVector4f &);
};
struct hknpActivationBehavior {
  enum Enum { ZERO_VELOCITY_THRESHOLD, ACTIVATE };
};
struct hknpWorld {
  void setBodyTransform(hknpBodyId, const hkTransformf &, hknpActivationBehavior::Enum);
  void setBodyLinearVelocity(hknpBodyId, const hkVector4f &);
  void setBodyAngularVelocity(hknpBodyId, const hkVector4f &);
  char m_header[16];
  struct BodyManager {
    hknpWorld *m_world;
    void *m_motionManager;
    hkArray<hknpBody> m_bodies;
  } m_bodyManager;
};
class hknpPhysicsSystemData;
class hknpRagdoll : public hkReferencedObject {
public:
  const hknpPhysicsSystemData* m_data;
  hknpWorld *m_world;
  hkArray<hknpBodyId> m_bodyIds;
  hkArray<unsigned> m_constraintIds;
  const hkaSkeleton *m_skeleton;
  hkArray<int> m_boneToBodyMap;
  hknpBodyId getBodyId(int bone) const {
    int index = m_boneToBodyMap[bone];
    return index != -1 ? hknpBodyId(m_bodyIds[index].value())
                       : hknpBodyId(0x7fffffff);
  }
  void getWorldFromBoneTransform(int boneIdx, hkQsTransformf &worldFromBoneOut) const;
};

// src: PC_PDB_2019 0x1418dce70
void hknpRagdoll::getWorldFromBoneTransform(int boneIdx, hkQsTransformf &worldFromBoneOut) const {
  hknpBodyId body = getBodyId(boneIdx);
  if (body.isValid()) {
    worldFromBoneOut.setFromTransformNoScale(
        m_world->m_bodyManager.m_bodies[body.value()].m_transform);
    hkaSkeletonUtils::getModelSpaceScale(*m_skeleton, m_skeleton->m_referencePose.begin(),
                                         boneIdx, worldFromBoneOut.m_scale);
  } else {
    const int parent = m_skeleton->m_parentIndices[boneIdx];
    const hkQsTransformf &parentFromBone = m_skeleton->m_referencePose[boneIdx];
    hkQsTransformf worldFromParent;
    if (parent >= 0)
      getWorldFromBoneTransform(parent, worldFromParent);
    else
      worldFromParent.setIdentity();
    worldFromBoneOut.setMul(worldFromParent, parentFromBone);
  }
}
}   // namespace ns_hknpRagdoll_getWorldFromBoneTransform
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1418dd190  Havok/common/base/container/array/hkArrayUtil.inl:52
namespace ns_hkArrayUtil_constructWithArray_hkRefPtr_hkReferencedObject {


namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class T>
    static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x1418dd190
template <>
void hkArrayUtil::constructWithArray<hkRefPtr<const hkReferencedObject>>(
    hkRefPtr<const hkReferencedObject>* t, int n,
    const hkRefPtr<const hkReferencedObject>* tcopy, hkTrait::TraitBool<0>)
{
    for (int i = 0; i < n; ++i)
        new (t + i) hkRefPtr<const hkReferencedObject>(tcopy[i]);
}
}   // namespace ns_hkArrayUtil_constructWithArray_hkRefPtr_hkReferencedObject

// @f4 0x1418dd1f0  Havok/common/base/container/array/hkArrayUtil.inl:52
namespace ns_hkArrayUtil_constructWithArray_hknpConstraintCinfo {

class hkpConstraintData : public hkReferencedObject
{
};



struct hknpConstraintFlags
{
    unsigned char m_flags;
};

struct hknpConstraintCinfo
{
    hkRefPtr<hkpConstraintData> m_constraintData;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    hknpConstraintFlags m_flags;
};

namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class T>
    static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x1418dd1f0
template <>
void hkArrayUtil::constructWithArray<hknpConstraintCinfo>(
    hknpConstraintCinfo* t, int n,
    const hknpConstraintCinfo* tcopy, hkTrait::TraitBool<0>)
{
    for (int i = 0; i < n; ++i)
        new (t + i) hknpConstraintCinfo(tcopy[i]);
}
}   // namespace ns_hkArrayUtil_constructWithArray_hknpConstraintCinfo

// @f4 0x1418dd310
namespace ns_hknpRagdollData_dtor {
struct hknpRagdollData;
struct hkMemoryAllocator;

class hkaSkeleton;
struct hknpRagdollData
{
    uint8_t pad0[0x78];
    hkaSkeleton* m_skeleton; // +0x78
    void* m_boneToBodyMap_m_data; // +0x80
    int m_boneToBodyMap_m_size; // +0x88
    int m_boneToBodyMap_m_capacityAndFlags; // +0x8c
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hknpPhysicsSystemData_dtor(hknpRagdollData*);

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hknpRagdollData_dtor(hknpRagdollData* apArg1)
{
    int value = apArg1->m_boneToBodyMap_m_capacityAndFlags;
    apArg1->m_boneToBodyMap_m_size = 0;
    if (value >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_boneToBodyMap_m_data, (value & 0x3fffffff) * 4);
    }
    apArg1->m_boneToBodyMap_m_data = 0;
    (&apArg1->m_boneToBodyMap_m_capacityAndFlags)[0] = 0x80000000;
    if (apArg1->m_skeleton != 0)
    {
        HkRemoveReference(apArg1->m_skeleton);
    }
    apArg1->m_skeleton = 0;
    hknpPhysicsSystemData_dtor(apArg1);
}
}   // namespace ns_hknpRagdollData_dtor

// @f4 0x1418dd3c0  Havok/animation/physicsbridge/ragdoll/hknpRagdoll.h:80
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpRagdoll_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1418dd410  Havok/animation/physicsbridge/ragdoll/hknpRagdoll.h:34
namespace ns_hknpRagdollData_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpRagdollData_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hknpRagdollData_operator_delete

// @f4 0x1418dd460  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_int_hkContainerHeapAllocator_operator_assign_hknpRagdoll {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* memory, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* memory, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get()
    {
        return hkContainerHeapAllocator_s_alloc;
    }
};


template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x1418dd460
template <>
hkArray<int, hkContainerHeapAllocator>&
hkArray<int, hkContainerHeapAllocator>::operator=(const hkArray& a)
{
    const int capacity = m_capacityAndFlags & CAPACITY_MASK;
    if (capacity < a.m_size)
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator::get();
        if (m_capacityAndFlags >= 0)
            allocator.bufFree(m_data, capacity * static_cast<int>(sizeof(int)));

        int numBytes = a.m_size * static_cast<int>(sizeof(int));
        m_data = static_cast<int*>(allocator.bufAlloc(numBytes));
        m_capacityAndFlags = numBytes / static_cast<int>(sizeof(int));
    }

    const int count = a.m_size;
    m_size = count;
    int* dest = m_data;
    const int* source = a.m_data;
    for (int i = 0; i < count; ++i)
        dest[i] = source[i];
    return *this;
}
}   // namespace ns_hkArray_int_hkContainerHeapAllocator_operator_assign_hknpRagdoll

// @f4 0x1418dd510  Havok/common/base/container/array/hkarray.inl:576
namespace ns_hkArray_int_hkContainerHeapAllocator_operator_assign_hkArrayBase {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* memory, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* memory, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get()
    {
        return hkContainerHeapAllocator_s_alloc;
    }
};

template <class T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3fffffff };
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray& operator=(const hkArrayBase<T>& a);
};

// src: PC_PDB_2019 0x1418dd510
template <>
hkArray<int, hkContainerHeapAllocator>&
hkArray<int, hkContainerHeapAllocator>::operator=(const hkArrayBase<int>& a)
{
    const int capacity = m_capacityAndFlags & CAPACITY_MASK;
    if (capacity < a.m_size)
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator::get();
        if (m_capacityAndFlags >= 0)
            allocator.bufFree(m_data, capacity * static_cast<int>(sizeof(int)));

        int numBytes = a.m_size * static_cast<int>(sizeof(int));
        m_data = static_cast<int*>(allocator.bufAlloc(numBytes));
        m_capacityAndFlags = numBytes / static_cast<int>(sizeof(int));
    }

    const int count = a.m_size;
    m_size = count;
    int* dest = m_data;
    const int* source = a.m_data;
    for (int i = 0; i < count; ++i)
        dest[i] = source[i];
    return *this;
}
}   // namespace ns_hkArray_int_hkContainerHeapAllocator_operator_assign_hkArrayBase

// @f4 0x1418dd950  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_hknpConstraintCinfo_hkContainerHeapAllocator_operator_assign {
typedef uint8_t hkUint8;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;


struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template<typename T>
    T* _bufAlloc(int& reqNumInOut)
    {
        const int SIZE_ELEM = sizeof(T);
        int n = reqNumInOut * SIZE_ELEM;
        void* p = bufAlloc(n);
        reqNumInOut = n / SIZE_ELEM;
        return p;
    }
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elemSize);
};

class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}

namespace hkTrait
{
    template<bool B>
    struct TraitBool
    {
    };
}

class hkStringPtr
{
public:
    hkStringPtr();
    hkStringPtr(const hkStringPtr& strRef);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& string);

    const char* m_stringAndFlag;
};



template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            const int cap2 = 2 * capacity;
            const int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return HK_SUCCESS;
    }

    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }

    static __forceinline void constructWithArray(T* t, int n, const T* tcopy)
    {
        for (int i = 0; i < n; ++i)
            new ((t + i)) T(tcopy[i]);
    }

protected:
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<false>)
    {
        const int oldSize = m_size;
        const int newSize = a.getSize();
        const int copiedSize = newSize > oldSize ? oldSize : newSize;
        _reserve(alloc, newSize);
        destruct(m_data + newSize, oldSize - newSize);
        copy(m_data, a.m_data, copiedSize);
        constructWithArray(m_data + copiedSize, newSize - copiedSize, a.m_data + copiedSize);
        m_size = newSize;
        return *this;
    }

public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkArray() {}

    __forceinline hkArray(const hkArray& a) : hkArrayBase<T>()
    {
        int n = a.getSize();
        const int size = n;
        T* p = n ? Allocator::get(this).template _bufAlloc<T>(n) : 0;
        this->m_data = p;
        this->m_size = size;
        this->m_capacityAndFlags = n ? n : int(hkArrayBase<T>::DONT_DEALLOCATE_FLAG);
        hkArrayBase<T>::constructWithArray(p, size, a.m_data);
    }

    __forceinline ~hkArray()
    {
        hkArrayBase<T>::destruct(this->m_data, this->m_size);
        this->m_size = 0;
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get(this).bufFree(this->m_data, this->getCapacity() * int(sizeof(T)));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    // Assigns a's elements: reserve, destroy the surplus, assign the overlap, copy-construct the rest.
    // src: PC_PDB_2019 0x1418dd950
    hkArray& operator=(const hkArray& a)
    {
        const int oldSize = this->m_size;
        const int newSize = a.getSize();
        const int copiedSize = newSize > oldSize ? oldSize : newSize;
        this->_reserve(Allocator::get(this), newSize);
        hkArrayBase<T>::destruct(this->m_data + newSize, oldSize - newSize);
        hkArrayBase<T>::copy(this->m_data, a.m_data, copiedSize);
        hkArrayBase<T>::constructWithArray(this->m_data + copiedSize, newSize - copiedSize, a.m_data + copiedSize);
        this->m_size = newSize;
        return *this;
    }
};

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

class hkQuaternionf
{
public:
    void operator=(const hkQuaternionf& q) { m_vec = q.m_vec; }

    hkVector4f m_vec;
};





class hkUFloat8
{
public:
    hkUint8 m_value;
};

class hkpConstraintData : public hkReferencedObject
{
};



class hknpConstraint
{
public:
    enum FlagsEnum
    {
    };
};

class hknpConstraintCinfo
{
public:
    hknpConstraintCinfo& operator=(const hknpConstraintCinfo& other);

    hkRefPtr<hkpConstraintData> m_constraintData;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    hkFlags<hknpConstraint::FlagsEnum, hkUint8> m_flags;
};

template hkArray<hknpConstraintCinfo, hkContainerHeapAllocator>& hkArray<hknpConstraintCinfo, hkContainerHeapAllocator>::operator=(const hkArray<hknpConstraintCinfo, hkContainerHeapAllocator>& a);
}   // namespace ns_hkArray_hknpConstraintCinfo_hkContainerHeapAllocator_operator_assign

// @f4 0x1418ddaf0  Havok/common/base/types/hkrefptr.inl:73
namespace ns_hkRefPtr_hkReferencedObject_operator_assign_hknpRagdoll {
// src: PC_PDB_2019 0x14165cd30 (twin 0x1418ddaf0)

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr {
    const hkRefObj* m_pntr;

    void hkRefPtr_hkReferencedObject_operator_assign_hknpRagdoll(const hkRefPtr& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call(hkRefPtr* a, const hkRefPtr& b) {
    a->hkRefPtr_hkReferencedObject_operator_assign_hknpRagdoll(b);
}
}   // namespace ns_hkRefPtr_hkReferencedObject_operator_assign_hknpRagdoll

// @f4 0x1418ddb90
namespace ns_hknpConstraintCinfo_operator_assign {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    unsigned char m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    unsigned char m10; // +0x10
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hknpConstraintCinfo_operator_assign(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        HkAddReference(apArg2->m0);
    }
    if (apArg1->m0 != 0)
    {
        HkRemoveReference(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    apArg1->mc = apArg2->mc;
    apArg1->m10 = apArg2->m10;
    return apArg1;
}
}   // namespace ns_hknpConstraintCinfo_operator_assign

// @f4 0x1418ddc40
namespace ns_hknpRagdoll_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpRagdoll_dtor(void* self);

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
    hknpRagdoll_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x58 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpRagdoll_scalar_deleting_dtor

// @f4 0x1418ddca0
namespace ns_hknpRagdollData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpRagdollData_dtor(void* self);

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
    hknpRagdollData_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x90 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpRagdollData_scalar_deleting_dtor

// @f4 0x1418ddd00  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hknpBodyCinfo_reserve {
struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(LocalHashSlot* slot, void* key, LocalHashTable* table, int capacity, int mode);

LocalHashSlot* hkArrayBase_hknpBodyCinfo_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve(slot, alloc, table, n, 0x60);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hknpBodyCinfo_reserve

// @f4 0x1418ddd50  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkRefPtr_hkReferencedObject_reserve_hknpRagdoll {
struct LocalHashSlot;
struct LocalHashTable;

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(LocalHashSlot*,void*,LocalHashTable*,int,int);

HashSlot* hkArrayBase_hkRefPtr_hkReferencedObject_reserve_hknpRagdoll(HashTable* table, HashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((LocalHashSlot*)slot, alloc, (LocalHashTable*)table, n, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkReferencedObject_reserve_hknpRagdoll

// @f4 0x1418ddda0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hknpConstraintCinfo_reserve {
struct LocalHashSlot;
struct LocalHashTable;

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(LocalHashSlot*,void*,LocalHashTable*,int,int);

HashSlot* hkArrayBase_hknpConstraintCinfo_reserve(HashTable* table, HashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((LocalHashSlot*)slot, alloc, (LocalHashTable*)table, n, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hknpConstraintCinfo_reserve

// @f4 0x1418ddf60  Havok/common/base/container/array/hkarray.inl:99
namespace ns_hkArrayBase_hkRefPtr_hkReferencedObject_copy {
// src: PC_PDB_2019 0x1418ddf60

struct hkReferencedObject {
    virtual void v0();
    virtual void v1();
    virtual void getClassType();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = m_memSizeAndRefCount;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal + 1) & 0xFFFF);
                if (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newVal, oldVal) == oldVal) {
                    break;
                }
            }
        }
    }

    void removeReference() const {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = m_memSizeAndRefCount;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        const_cast<hkReferencedObject*>(this)->destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkRefPtr {
    const hkReferencedObject* m_pntr;
    void operator=(const hkRefPtr& other) {
        if (other.m_pntr) {
            other.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = other.m_pntr;
    }
};

void target(hkRefPtr* dst, const hkRefPtr* src, int32_t n) {
    for (int32_t i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkReferencedObject_copy

// @f4 0x1418de020  Havok/common/base/container/array/hkarray.inl:99
namespace ns_hkArrayBase_hknpConstraintCinfo_copy {
typedef uint8_t hkUint8;
typedef int8_t hkInt8;
typedef uint16_t hkUint16;
typedef int16_t hkInt16;
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;






template<typename T>
class hkArrayBase
{
public:
    // Element-wise assignment of n objects.
    // src: PC_PDB_2019 0x1418de020
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};





class hknpConstraint
{
public:
    enum FlagsEnum
    {
    };
};

class hknpConstraintCinfo
{
public:
    hkRefPtr<hkpConstraintData> m_constraintData;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    hkFlags<hknpConstraint::FlagsEnum, hkUint8> m_flags;
};

template void hkArrayBase<hknpConstraintCinfo>::copy(hknpConstraintCinfo* dst, const hknpConstraintCinfo* src, int n);
}   // namespace ns_hkArrayBase_hknpConstraintCinfo_copy

// @f4 0x1418de0f0  Havok/common/base/container/array/hkarray.inl:119
namespace ns_hkArrayBase_int_copyFromArray {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}


struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

// src: PC_PDB_2019 0x1418de0f0
template <>
hkArrayBase<int>& hkArrayBase<int>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>)
{
    if (getCapacity() < a.m_size)
    {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc._bufFree<int>(m_data, getCapacity());
        int n = a.m_size;
        m_data = alloc._bufAlloc<int>(n);
        m_capacityAndFlags = n;
    }
    m_size = a.m_size;
    hkArrayUtil::copy<int>(m_data, a.m_data, m_size);
    return *this;
}
}   // namespace ns_hkArrayBase_int_copyFromArray

// @f4 0x1418de320  Havok/common/base/container/array/hkarray.inl:137
namespace ns_hkArrayBase_hkRefPtr_hkReferencedObject_copyFromArray {

struct hkReferencedObject {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr {
    const hkReferencedObject* m_pntr;

    __forceinline hkRefPtr(const hkRefPtr& rp) {
        const hkReferencedObject* p = rp.m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal + 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
        }
        m_pntr = rp.m_pntr;
    }

    __forceinline ~hkRefPtr() {
        const hkReferencedObject* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((int16_t)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }

    __forceinline void operator=(const hkRefPtr& rp) {
        const hkReferencedObject* p = rp.m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal + 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
        }
        const hkReferencedObject* old = m_pntr;
        if (old && old->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = old->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&old->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((int16_t)nextVal == 0) {
                old->deleteThis();
            }
        }
        m_pntr = rp.m_pntr;
    }
};


extern "C" void hkArrayUtil_reserve(hkResult* outRes, hkMemoryAllocator& alloc, void* arr, int32_t numElem, int32_t sizeElem);

struct hkArrayBase {
    hkRefPtr* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& other);
};

// src: PC_PDB_2019 0x1418de320
hkArrayBase& hkArrayBase::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a) {
    int32_t oldSize = m_size;
    int32_t newSize = a.m_size;
    int32_t minSize = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t doubled = cap + cap;
        int32_t req = (newSize < doubled) ? doubled : newSize;
        hkResult res;
        hkArrayUtil_reserve(&res, alloc, this, req, (int32_t)sizeof(hkRefPtr));
    }
    hkRefPtr* destroyBase = m_data + newSize;
    for (int32_t i = oldSize - newSize - 1; i >= 0; --i) {
        destroyBase[i].~hkRefPtr();
    }
    const hkRefPtr* srcAssign = a.m_data;
    hkRefPtr* dstAssign = m_data;
    for (int32_t i = 0; i < minSize; ++i) {
        dstAssign[i] = srcAssign[i];
    }
    const hkRefPtr* src = a.m_data + minSize;
    hkRefPtr* dst = m_data + minSize;
    int32_t extra = newSize - minSize;
    for (int32_t i = 0; i < extra; ++i) {
        new (dst + i) hkRefPtr(src[i]);
    }
    m_size = newSize;
    return *this;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkReferencedObject_copyFromArray

// @f4 0x1418de520  Havok/common/base/container/array/hkarray.inl:137
namespace ns_hkArrayBase_hknpConstraintCinfo_copyFromArray {






namespace hkTrait {
template <bool B>
struct TraitBool {};
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    static __forceinline void destruct(T* p, int32_t n)
    {
        for (int32_t i = n - 1; i >= 0; --i) {
            p[i].~T();
        }
    }

    static __forceinline void copy(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    static __forceinline void construct(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            new (&dst[i]) T(src[i]);
        }
    }

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<false>);
};

class hknpConstraintCinfo {
public:
    hkRefPtr<hkReferencedObject> m_constraintData;
    uint32_t m_bodyA;
    uint32_t m_bodyB;
    uint8_t m_flags;
    hknpConstraintCinfo& operator=(const hknpConstraintCinfo& other);
};

// src: PC_PDB_2019 0x1418de520
template <>
hkArrayBase<hknpConstraintCinfo>&
hkArrayBase<hknpConstraintCinfo>::copyFromArray(
    hkMemoryAllocator& alloc,
    const hkArrayBase<hknpConstraintCinfo>& a,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = a.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(alloc, this, nextCap, sizeof(hknpConstraintCinfo));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, a.m_data, common);
    construct(m_data + common, a.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace ns_hkArrayBase_hknpConstraintCinfo_copyFromArray
