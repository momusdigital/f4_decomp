// Functions of bsmain/BSMultiBoundSphere in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x141cc7270  bsmain/BSMultiBoundSphere.cpp:46
extern MemoryManager MemoryManager_Instance_cbuffer;extern int MemoryManager_Instance_uiinitFence;void MemoryManager_UpdateInitState(MemoryManager*,int*);
struct Clone;struct Vector {float x,y,z;};
struct __declspec(novtable) Base_BSMultiBoundShape_ctor {
virtual void slot0();
virtual void DeleteThis();
virtual void GetRTTI();
virtual void slot3();
virtual void slot4();
virtual void IsSwitchNode();
virtual void IsFadeNode();
virtual void IsMultiBoundNode();
virtual void IsGeometry();
virtual void IsTriStrips();
virtual void IsTriShape();
virtual void IsDynamicTriShape();
virtual void IsSegmentedTriShape();
virtual void IsSubIndexTriShape();
virtual void IsNiGeometry();
virtual void IsNiTriBasedGeom();
virtual void IsNiTriShape();
virtual void IsParticlesGeom();
virtual void IsParticleSystem();
virtual void IsLinesGeom();
virtual void IsLight();
virtual void IsBhkNiCollisionObject();
virtual void IsBhkBlendCollisionObject();
virtual void IsBhkRigidBody();
virtual void IsBhkLimitedHingeConstraint();
virtual void IsbhkNPCollisionObject();
virtual void CreateClone();
virtual void LoadBinary();
virtual void LinkObject();
virtual void RegisterStreamables();
virtual void SaveBinary();
virtual void IsEqual();
virtual void ProcessClone();
virtual void PostLinkObject();
virtual void StreamCanSkip();
virtual void GetStreamableRTTI();
virtual void GetBlockAllocationSize();
virtual void GetGroup();
virtual void SetGroup();
virtual void IsNiControllerManager();
virtual void QType();
virtual void QMultiBoundRadius();
virtual void slot42();
virtual void slot43();
virtual void WithinFrustum();
virtual void CompletelyWithinFrustum();
virtual void GetNiBound();
virtual void GetPointWithin();
virtual void SetCenter(const Vector*);void* field8;void* field10;Base_BSMultiBoundShape_ctor();};
// src: RTTI BSMultiBoundSphere in original vtable installation.
struct BSMultiBoundSphere:Base_BSMultiBoundShape_ctor {Vector center;unsigned radius;BSMultiBoundSphere(){};void BSMultiBoundShape_CopyMembers(BSMultiBoundSphere*,Clone*);BSMultiBoundSphere* CreateClone(Clone*);};
BSMultiBoundSphere* BSMultiBoundSphere::CreateClone(Clone* arCloneData){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);void* storage=MemoryManager_Instance_cbuffer.Allocate(sizeof(BSMultiBoundSphere),0,false);BSMultiBoundSphere* result=storage?new(storage)BSMultiBoundSphere:0;BSMultiBoundShape_CopyMembers(result,arCloneData);result->SetCenter(&center);result->radius=radius;return result;}
