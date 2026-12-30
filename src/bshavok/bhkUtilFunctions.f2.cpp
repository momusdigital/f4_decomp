// Functions of bshavok/bhkUtilFunctions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hknpThreadSafetyCheck.h"

// @f4 0x141d90130  bshavok/bhkUtilFunctions.cpp:729
struct hknpBodyId
{
    int m_value;
};


class hknpReadAccess
{
public:
    explicit hknpReadAccess(hknpThreadSafetyCheck& check) : m_check(check)
    {
        m_check.acquireReadAccess();
    }

    ~hknpReadAccess()
    {
        m_check.releaseReadAccess();
    }

private:
    hknpThreadSafetyCheck& m_check;
};

struct hknpBody
{
    unsigned char pad00[0x60];
    hknpBodyId m_id;
    unsigned char pad64[4];
    int m_motionId;
    unsigned char pad6C[0x24];
};

struct hknpMotion
{
    hkVector4f m_centerOfMass;
    unsigned char pad10[0x10];
    hkHalf m_inverseInertiaAndMass[4];
    hknpBodyId m_firstAttachedBodyId;
    unsigned char pad2C[0x54];

    hkSimdFloat32 getMass() const
    {
        hkVector4f inverseInertiaAndMass;
        inverseInertiaAndMass.load<4, HK_IO_NATIVE_ALIGNED>(m_inverseInertiaAndMass);
        const hkSimdFloat32 invMass = inverseInertiaAndMass.getComponent<3>();
        hkSimdFloat32 mass;
        mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(invMass);
        return mass;
    }
};

class hknpBSWorld
{
public:
    const hknpBody& getBody(hknpBodyId id)
    {
        hknpReadAccess access(m_threadSafetyCheck);
        return m_bodies[id.m_value];
    }

    const hknpMotion& getMotion(int id)
    {
        hknpReadAccess access(m_threadSafetyCheck);
        return m_motions[id];
    }

private:
    unsigned char pad00[0x20];
    hknpBody* m_bodies;
    unsigned char pad28[0xB8];
    hknpMotion* m_motions;
    unsigned char padE8[0x5A8];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

class bhkNPCollisionObject
{
public:
    hknpBodyId GetBodyId() const;
    bool IsTrigger() const;
};

extern "C" hknpBSWorld* bhkNPCollisionObject_GetWorld(bhkNPCollisionObject*);

struct lambda_b4a1bce699ae2103dfbf5a0517b8dc94
{
    float& totalMass;
    hkVector4f& centerOfMass;

    int operator()(bhkNPCollisionObject* apColObj) const;
};

// src: PC_PDB_2019 0x141d90130
int lambda_b4a1bce699ae2103dfbf5a0517b8dc94::operator()(bhkNPCollisionObject* apColObj) const
{
    hknpBSWorld* world = bhkNPCollisionObject_GetWorld(apColObj);
    if (world && !apColObj->IsTrigger()) {
        const hknpBody& body = world->getBody(apColObj->GetBodyId());
        const hknpMotion& motion = world->getMotion(body.m_motionId);
        if (motion.m_firstAttachedBodyId.m_value == body.m_id.m_value) {
            const hkSimdFloat32 mass = motion.getMass();
            const hkReal fMass = mass.getReal();
            const hkVector4f motionCenter = motion.m_centerOfMass;
            const hkReal fTotal = fMass + totalMass;
            totalMass = fTotal;
            hkReal fFraction = 0.0f;
            if (fTotal != 0.0f)
                fFraction = fMass / fTotal;
            const hkSimdFloat32 weightS(fFraction);
            const __m128 weight = weightS.m_real;
            const __m128 currentCenter = centerOfMass.m_quad;
            const __m128 delta = _mm_sub_ps(motionCenter.m_quad, currentCenter);
            centerOfMass.m_quad = _mm_add_ps(_mm_mul_ps(delta, weight), currentCenter);
        }
    }
    return 0;
}

// @f4 0x141d91060  bshavok/bhkUtilFunctions.cpp:899
namespace ns_GetDirectionUp_lambda_51162b4a {
// True when the named object under `root` (or `root` itself when no name is given or nothing has that name) has a
// positive value at +0x88. Looks the name up with the node's virtual GetObjectByName (slot 46). Real names unknown.

// src: symbol map (BSFixedString constructor and destructor are bound)
class BSFixedString
{
public:
    BSFixedString(const char* string) throw();
    ~BSFixedString() throw();

    const char* data;
};

// src: RTTI (NiAVObject)
class NiAVObject
{
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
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
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual NiAVObject* GetObjectByName(const BSFixedString& name) throw();   // slot 46

    char unk08[0x88 - 0x08];
    float unk88;   // 88
};

struct Query
{
    bool IsPositive(NiAVObject* root, const char* name) throw();
};

bool Query::IsPositive(NiAVObject* apRoot, const char* apName) throw()
{
    if (apRoot) {
        NiAVObject* object;
        if (apName) {
            object = apRoot->GetObjectByName(BSFixedString(apName));
            if (!object)
                object = apRoot;
        } else {
            object = apRoot;
        }
        if (object->unk88 > 0.0f)
            return true;
        return false;
    }
    return false;
}
}   // namespace ns_GetDirectionUp_lambda_51162b4a

// @f4 0x141d910d0  bshavok/bhkUtilFunctions.cpp:899
namespace ns_GetDirectionUp_lambda_bbfe5385 {
class Str_BSFixedString_dtor;
Str_BSFixedString_dtor* BSFixedString_ctor_char(Str_BSFixedString_dtor* self, const char* s) throw();
class Str_BSFixedString_dtor
{
public:
    const char* data;
};

void BSFixedString_dtor(Str_BSFixedString_dtor* self) throw();

class Node
{
public:
    char pad[0x98];
    float value;    // 0x98
};

class NiAVObject
{
public:
    virtual void v00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v03();
    virtual void v04();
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
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual Node* Lookup(Str_BSFixedString_dtor* name) throw();   // slot 46
};

bool GetDirectionUp_lambda_bbfe5385(void* aFunc, NiAVObject* obj, const char* apName)
{
    bool result = false;
    if (obj)
    {
        Node* node;
        if (apName)
        {
            Str_BSFixedString_dtor tmp;
            node = obj->Lookup(BSFixedString_ctor_char(&tmp, apName));
            BSFixedString_dtor(&tmp);
            if (!node)
                node = (Node*)obj;
        }
        else
            node = (Node*)obj;
        result = 0.0f < node->value;
    }
    return result;
}
}   // namespace ns_GetDirectionUp_lambda_bbfe5385
