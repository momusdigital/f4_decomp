// NiCullingProcess: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/NiFrustum.h"
#include "types/NiFrustumPlanes.h"

class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiAVObject;
class NiCamera;
class NiFrustum;
class NiFrustumPlanes;
class NiGeometry;
class NiLight;
class NiNode;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiVisibleArray;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;

class NiCullingProcess
{
public:
    virtual const NiRTTI *GetRTTI() const;
    virtual NiNode *IsNode();
    virtual const NiNode *IsNode() const;
    virtual NiSwitchNode *IsSwitchNode();
    virtual BSFadeNode *IsFadeNode();
    virtual BSMultiBoundNode *IsMultiBoundNode();
    virtual BSGeometry *IsGeometry();
    virtual NiTriStrips *IsTriStrips();
    virtual BSTriShape *IsTriShape();
    virtual BSDynamicTriShape *IsDynamicTriShape();
    virtual BSSegmentedTriShape *IsSegmentedTriShape();
    virtual BSSubIndexTriShape *IsSubIndexTriShape();
    virtual NiGeometry *IsNiGeometry();
    virtual NiTriBasedGeom *IsNiTriBasedGeom();
    virtual NiTriShape *IsNiTriShape();
    virtual NiParticles *IsParticlesGeom();
    virtual NiParticleSystem *IsParticleSystem();
    virtual BSLines *IsLinesGeom();
    virtual NiLight *IsLight();
    virtual bhkNiCollisionObject *IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject *IsBhkBlendCollisionObject();
    virtual bhkRigidBody *IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint *IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject *IsbhkNPCollisionObject();
    virtual ~NiCullingProcess();
    virtual void Process(const NiCamera *, NiAVObject *, NiVisibleArray *);
    virtual void Process(NiAVObject *);
    virtual void AppendVirtual(BSGeometry &);
    void SetFrustum(const NiFrustum &);
    const NiFrustumPlanes &GetFrustumPlanes() const;
    const NiCamera *GetCamera() const;
    void SetCamera(const NiCamera *);
    void SetUseCustomCullPlanes(bool);
    void SetCustomCullPlanes(const NiFrustumPlanes &);
    void DoCulling(NiAVObject *);

    const bool m_bUseVirtualAppend;   // 0x8
    NiVisibleArray *m_pkVisibleSet;   // 0x10
    const NiCamera *m_pkCamera;   // 0x18
    NiFrustum m_kFrustum;   // 0x20
    NiFrustumPlanes m_kPlanes;   // 0x3c
    NiFrustumPlanes kCustomCullPlanes;   // 0xac
    bool m_bCameraRelatedUpdates;   // 0x11c
    bool bUpdateAccumulateFlag;   // 0x11d
    bool bIgnorePreprocess;   // 0x11e
    bool bCustomCullPlanes;   // 0x11f

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool IsExactKindOf(const NiRTTI *) const;
    static bool IsExactKindOf(const NiRTTI *, const NiCullingProcess *);
    void SetAccumulated(NiAVObject &, bool);
    void SetIgnorePreprocess(bool);
    void SetCameraRelatedUpdates(bool);
    bool QUseCustomCullPlanes() const;
    const NiFrustumPlanes &QCustomCullPlanes() const;
    NiFrustumPlanes &QCustomCullPlanes();
};   // 0x120
