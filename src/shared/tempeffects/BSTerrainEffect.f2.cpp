// Functions of shared/tempeffects/BSTerrainEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x14073aa90  shared/tempeffects/BSTerrainEffect.cpp:165
namespace ns_BSTerrainEffect_BoneAdjustment_SampleOrientation {
struct NiPoint3 {
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3 cross(const NiPoint3 &p) const {
        return NiPoint3(y * p.z - z * p.y, z * p.x - x * p.z, x * p.y - y * p.x);
    }
    void unitize() {
        float square = y * y;
        square += x * x;
        square += z * z;
        float length = sqrtf(square);
        if (length > 1e-6f) {
            float scale = 1.0f / length;
            x *= scale;
            y *= scale;
            z *= scale;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
    }
};

struct __declspec(align(16)) NiMatrix3 {
    float entry[3][4];
    NiPoint3 rotate(const NiPoint3 &p) const {
        return NiPoint3(entry[1][0] * p.y + entry[0][0] * p.x + entry[2][0] * p.z,
                        entry[1][1] * p.y + entry[0][1] * p.x + entry[2][1] * p.z,
                        entry[1][2] * p.y + entry[0][2] * p.x + entry[2][2] * p.z);
    }
};

extern const NiPoint3 NiPoint3_UNIT_Z, NiPoint3_ZERO;
struct Terrain;
extern Terrain* tes_2;
bool TES_GetLandNormal(Terrain*, const NiPoint3&, NiPoint3&, NiPoint3&);
struct NiAVObject {
    char transformData[160];
    NiPoint3 m_kWorld_m_Translate;
};
struct BoneAdjustment {
    NiMatrix3 Rotation;
    NiAVObject* pBone;
    void SampleOrientation(const NiMatrix3& basis);
};
void NiMatrix3_MakeRotation_utility(NiMatrix3*, float, float, float, float);

void BoneAdjustment::SampleOrientation(const NiMatrix3& arWorldToSkin) {
    NiPoint3 sampleNormal, sampleFaceNormal;
    TES_GetLandNormal(tes_2, pBone->m_kWorld_m_Translate, sampleNormal, sampleFaceNormal);
    NiPoint3 direction = arWorldToSkin.rotate(sampleFaceNormal);
    NiPoint3 axis = direction.cross(NiPoint3_UNIT_Z);
    axis.unitize();
    if (axis.x != NiPoint3_ZERO.x || axis.y != NiPoint3_ZERO.y || axis.z != NiPoint3_ZERO.z) {
        float dot = direction.x * NiPoint3_UNIT_Z.x;
        dot += direction.y * NiPoint3_UNIT_Z.y;
        dot += direction.z * NiPoint3_UNIT_Z.z;
        float angle = dot > -1.0f ? (dot < 1.0f ? acosf(dot) : 0.0f) : 3.14159274f;
        NiMatrix3_MakeRotation_utility(&Rotation, angle, axis.x, axis.y, axis.z);
    }
}
}   // namespace ns_BSTerrainEffect_BoneAdjustment_SampleOrientation

// @f4 0x14073d140  shared/tempeffects/BSTerrainEffect.cpp:53
namespace ns_PhysicsWorldHandler_AddToWorld {
struct NiPoint3 {
    float x;
    float y;
    float z;

    bool operator==(const NiPoint3& other) const { return x == other.x && y == other.y && z == other.z; }
};

struct hkVector4f {
    hkVector4f(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}

    float x;
    float y;
    float z;
    float w;
};

// The body's id, returned by value.
struct Unknown_Id {
    ~Unknown_Id() {}

    uint32_t value;
};

struct Unknown_World;
class bhkNPCollisionObject {
public:
    Unknown_Id bhkNPCollisionObject_GetBodyId();
};
struct Unknown_Entity;

extern NiPoint3 NiPoint3_ZERO;
extern float fBS2HkScaleSC_BSTerrainEffect;
extern hkVector4f g_vectorfConstants_31_m128_f32_0;

void bhkWorld_AddObjects(Unknown_World* world, Unknown_Entity* entity, bool arg2, bool arg3, uint32_t arg4, bool arg5, void* arg6);
bhkNPCollisionObject* bhkNPCollisionObject_GetbhkNPCollisionObject(Unknown_Entity* entity);
bool bhkNPCollisionObject_IsTrigger(bhkNPCollisionObject* body);
void bhkNPCollisionObject_SetLinearVelocity(bhkNPCollisionObject* body, const hkVector4f* linear);
void bhkNPCollisionObject_SetAngularVelocity(bhkNPCollisionObject* body, const hkVector4f* angular);

class PhysicsWorldHandler {
public:
    uint64_t unk00;
    Unknown_World* spWorld;
    uint32_t uiCollisionGroup;

    void PhysicsWorldHandler_AddToWorld(Unknown_Entity* entity, const NiPoint3* linear, const NiPoint3* angular);
};

// Sets the entity's linear and angular velocity, scaled to the physics world.
void PhysicsWorldHandler::PhysicsWorldHandler_AddToWorld(Unknown_Entity* arObject, const NiPoint3* arLinearVelocity, const NiPoint3* arAngularVelocity)
{
    if (!spWorld) {
        return;
    }
    bhkWorld_AddObjects(spWorld, arObject, true, true, uiCollisionGroup, true, nullptr);
    bhkNPCollisionObject* body = bhkNPCollisionObject_GetbhkNPCollisionObject(arObject);
    if (!body) {
        return;
    }
    if (body->bhkNPCollisionObject_GetBodyId().value == 0x7fffffff) {
        return;
    }
    if (bhkNPCollisionObject_IsTrigger(body)) {
        return;
    }
    if (*arLinearVelocity == NiPoint3_ZERO && *arAngularVelocity == NiPoint3_ZERO) {
        bhkNPCollisionObject_SetLinearVelocity(body, &g_vectorfConstants_31_m128_f32_0);
    } else {
        float scale = fBS2HkScaleSC_BSTerrainEffect;
        hkVector4f linVel(arLinearVelocity->x * scale, arLinearVelocity->y * scale, arLinearVelocity->z * scale, 0.0f);
        hkVector4f angVel(arAngularVelocity->x * scale, arAngularVelocity->y * scale, arAngularVelocity->z * scale, 0.0f);
        bhkNPCollisionObject_SetLinearVelocity(body, &linVel);
        bhkNPCollisionObject_SetAngularVelocity(body, &angVel);
    }
}
}   // namespace ns_PhysicsWorldHandler_AddToWorld
