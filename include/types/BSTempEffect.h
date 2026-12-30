// BSTempEffect: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiObject.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiAVObject;
class NiGeometry;
class NiLight;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class TESObjectCELL;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;

class BSTempEffect : public NiObject
{
public:
    virtual ~BSTempEffect();
    virtual void Initialize();
    virtual void Attach();
    virtual void Detach();
    virtual bool Update(float);
    virtual NiAVObject *Get3D() const;
    virtual bool GetManagerHandlesSaveLoad() const;
    virtual bool GetClearWhenCellIsUnloaded() const;
    virtual int GetType() const;
    virtual void SaveGame(BGSSaveGameBuffer *);
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual void FinishLoadGame(BGSLoadGameBuffer *);
    virtual bool IsInterfaceEffect() const;
    virtual void SetInterfaceEffect(bool);
    virtual bool GetStackable() const;
    virtual bool GetStackableMatch(BSTempEffect *) const;
    virtual void Push();
    virtual void Pop();
    virtual void HandleDeferredDeleteImpl();
    virtual const NiRTTI *GetRTTI() const;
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
    static BSTempEffect *CreateEffectForLoadGame(int);

    float fLifetime;   // 0x10
    TESObjectCELL *pCell;   // 0x18
    float fAge;   // 0x20
    bool bInitialized;   // 0x24
    unsigned int uiEffectID;   // 0x28

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool IsExactKindOf(const NiRTTI *) const;
    static bool IsExactKindOf(const NiRTTI *, const BSTempEffect *);
    bool IsKindOf(const NiRTTI *) const;
    static bool IsKindOf(const NiRTTI *, const BSTempEffect *);
    float GetAge() const;
    TESObjectCELL *GetCell() const;
    unsigned int QEffectID() const;
    void HandleDeferredDelete();
};   // 0x30
