// Functions of shared/nvflex/utility in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_utility
#include "f4_common.h"
#include <stdio.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "hknpCollisionTypes.h"
#include "types/bhkPhysicsSystem.h"
#include "types/hkRefCountedProperties.h"
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_utility[16 * 4]; }

// @f4 0x14027a760  shared/nvflex/utility.cpp:1523
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_NVFlex_printHknpBodyInfo {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_utility
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree


class TESObjectCELL;
class TESObjectREFR;
class ExtraDataList;
class bhkWorld;
class hknpBSWorld;
class hknpBody;
class PlayerCharacter;
struct hknpShapeCollector;

extern PlayerCharacter* pPlayer_2;
extern float fHk2BSScaleSC_utility;
extern float fBS2HkScaleSC_utility;
extern bool bhkNPCollisionObjectBase_bAlwaysReportTransform;
extern const char str_tri_d_conv_d_caps_d_poly_d_scal_d_sphe_d[];
extern const char str_empty_17[];
extern const char str_empty_18[];
extern const char str_s_3[];
extern const char str_u_3[];
extern const char str_empty_12[];

typedef hkUint32 hknpShapeKey;

struct hknpShapeKeyPath {
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}
    void reset() { m_key = 0xffffffff; m_size = 0; }
    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeKeyIteratorState {
    hknpShapeKeyIteratorState() : m_path(), m_node(0), m_index(0) {}
    hknpShapeKeyPath m_path;
    const void* m_node;
    int m_index;
};

template <class T>
class hkRelArray {
public:
    T* begin() { return reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset); }
    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpShape : public hkReferencedObject {
public:
    virtual int getType() const;
    virtual void calcSize();
    virtual void calcAabb();
    virtual void getMutationSignals();
    virtual void getNumberOfSupportVertices();
    virtual void getSupportVertices();
    virtual void getSupportingVertex();
    virtual void convertVertexIdsToVertices();
    virtual void getNumberOfFaces();
    virtual void getFaceInfo();
    virtual void getFaceVertices();
    virtual void getSupportingFace();
    virtual void calcMinAngleBetweenFaces();
    virtual void getSignedDistances();
    virtual void getSignedDistanceContacts();
    virtual void createShapeKeyMask();
    virtual int getNextShapeKeys(hknpShapeKey* keysOut, int maxKeys, hknpShapeKey previousKey, hknpShapeKeyIteratorState* state) const;
    virtual int getLeafShapes(const hknpShapeKey* keys, int numKeys, hknpShapeCollector* collector) const;

    hkUint16 m_flags;
    hkReal m_convexRadius;
    hkUlong m_userData;
    hkRefCountedProperties* m_properties;
};

struct hknpShapeInstance {
    bool isEmpty() const { return m_padding[4] != 0; }
    hkTransformf m_transform;
    hkVector4f m_scale;
    const hknpShape* m_shape;
    hkUint16 m_shapeTag;
    hkUint16 m_destructionTag;
    hkUint8 m_padding[30];
};

struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<hkInt16, 0x7fff, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

class hknpCompoundShape : public hknpShape {
public:
    int getCapacity() const { return m_instances.getSize(); }
    bool isAllocated(hknpShapeInstanceId id) const { return !m_instances[id.value()].isEmpty(); }
    hkUint32 m_shapeTagCodecInfo;
    hkAabb m_aabb;
    hkVector4f m_boundingSphere;
    hkArray<hknpShapeInstance> m_instances;
};

class hknpCompressedMeshShape : public hknpShape {
public:
    char m_meshData[0x98 - 0x28];
    int m_numTriangles;
};

class hknpTriangleShape : public hknpShape {
public:
    hkVector4f* getVertices() { return m_vertices.begin(); }
    hkVector4f* getPlanes() { return m_planes.begin(); }

    __forceinline void _setVertices(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, const hkVector4f& d) {
        hkVector4f* vertices = getVertices();
        hkVector4f* planes = getPlanes();
        hkVector4f normal;
        hkVector4Util::setNormalOfTriangle(normal, a, b, c);
        const hkSimdFloat32 invLength = normal.lengthInverse<3>();
        hkVector4f plane;
        plane.setXYZ_W(normal, -a.dot<3>(normal));
        plane.mul(invLength);
        vertices[0] = a;
        vertices[1] = b;
        vertices[2] = c;
        vertices[3] = d;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);
        vertices[3].setInt24W(3);
        planes[0] = plane;
        planes[1].setNeg<4>(plane);
        planes[2] = plane;
        planes[3] = plane;
    }

    char m_convexData[8];
    hkRelArray<hkVector4f> m_vertices;
    char m_polytopeData[0xc];
    hkRelArray<hkVector4f> m_planes;
};

class hknpInplaceTriangleShape {
public:
    hknpInplaceTriangleShape(hkReal radius);
    __declspec(align(16)) hkUint8 m_buffer[0xf0];
};

struct hknpShapeCollector {
    enum { IS_IDENTITY = 1, ROTATION_IDENTITY = 4, SCALE_IDENTITY = 8, TRIANGLES = 0x10 };

    hknpShapeCollector(hknpTriangleShape* prototype) : m_triangleShapePrototype(prototype), m_numShapeTags(0) {}

    __forceinline void reset(const hkTransformf& transform, int numShapes) {
        m_shapeOut = 0;
        m_parentShape = 0;
        m_shapeKeyPath.reset();
        m_transformOut = transform;
        m_scaleOut = hkVector4f::getConstant<HK_QUADREAL_1>();
        m_numShapeTags = 0;
        m_flags = SCALE_IDENTITY;
        if (transform.getRotation().isApproximatelyEqualSimd(hkRotationf::getIdentity(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
            m_flags |= ROTATION_IDENTITY;
            if (transform.getTranslation().allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_0>(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
                m_flags |= IS_IDENTITY;
            }
        }
        for (int i = 0; i < numShapes; ++i) {
            m_shapeTags[i] = 0xffff;
        }
    }

    __forceinline void prepareShape(int index) {
        if (m_flags & TRIANGLES) {
            hknpTriangleShape* triangle = m_triangleShapePrototype;
            const hkUint16 triangleFlags = m_trianglesFlags[index];
            triangle->_setVertices(m_vertices[index * 4], m_vertices[index * 4 + 1], m_vertices[index * 4 + 2], m_vertices[index * 4 + 3]);
            triangle->m_flags = triangleFlags;
            triangle->m_convexRadius = m_convexRadius;
            triangle->m_userData = m_parentShape->m_userData;
            if (!(triangleFlags & 0x1000)) {
                hkVector4f* vertices = triangle->getVertices();
                vertices[3] = vertices[0];
            }
            m_shapeOut = triangle;
            m_shapeTagOut = m_shapeTags[index];
        } else {
            m_shapeTagOut = m_shapeTags[0];
        }
    }

    hkTransformf m_transformOut;
    hkVector4f m_scaleOut;
    hkUint32 m_flags;
    const hknpShape* m_shapeOut;
    hkUint16 m_shapeTagOut;
    hknpTriangleShape* m_triangleShapePrototype;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    char m_shapeTagPath[0x100];
    int m_numShapeTags;
    hkVector4f m_vertices[40];
    hkUint16 m_shapeTags[10];
    hkUint16 m_trianglesFlags[10];
    hkReal m_convexRadius;
};

struct hknpShapeCollectorWithInplaceTriangle : hknpShapeCollector {
    hknpShapeCollectorWithInplaceTriangle()
        : hknpShapeCollector(reinterpret_cast<hknpTriangleShape*>(&m_inplaceTriangle)), m_inplaceTriangle(0.01f) {}
    char m_leafData[0xc50 - 0x440];
    hknpInplaceTriangleShape m_inplaceTriangle;
};

template <class T>
class hkLocalArray : public hkArray<T> {
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity) {
        this->m_data = hkAllocateStack<T>(capacity);
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline hkBool wasReallocated() const { return m_localMemory != this->m_data; }
    __forceinline ~hkLocalArray() {
        if (!wasReallocated()) {
            this->clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }
    T* m_localMemory;
    int m_initialCapacity;
};

class hknpBody {
public:
    enum FlagsEnum {
        IS_STATIC = 1,
        IS_DYNAMIC = 2,
        IS_KEYFRAMED = 4,
        IS_ACTIVE = 8,
        DONT_COLLIDE = 0x100,
        DONT_BUILD_CONTACT_JACOBIANS = 0x200,
        RAISE_TRIGGER_EVENTS = 0x10,
        RAISE_MANIFOLD_STATUS_EVENTS = 0x20,
        RAISE_MANIFOLD_PROCESSED_EVENTS = 0x40,
        RAISE_CONTACT_IMPULSE_EVENTS = 0x80,
        ENABLE_RESTITUTION = 0x100000,
        ENABLE_TRIGGER_MODIFIER = 0x200000,
        ENABLE_IMPULSE_CLIPPING = 0x400000,
        ENABLE_MASS_CHANGER = 0x800000,
        ENABLE_SOFT_CONTACTS = 0x1000000,
        ENABLE_SURFACE_VELOCITY = 0x2000000,
        TEMP_REBUILD_COLLISION_CACHES = 0x400,
        TEMP_DROP_NEW_CVX_CVX_COLLISIONS = 0x800,
        TEMP_BODY_OR_AABB_IS_MODIFIED = 0x1000,
        TEMP_REBUILD_CONTACT_CACHES = 0x2000,
        IS_NON_RUNTIME = 0x4000,
        IS_BREAKABLE = 0x8000,
        USER_FLAG_0 = 0x10000,
        USER_FLAG_1 = 0x20000,
        USER_FLAG_2 = 0x40000,
        USER_FLAG_3 = 0x80000,
        USER_FLAG_4 = 0x4000000,
        USER_FLAG_5 = 0x8000000,
        USER_FLAG_6 = 0x10000000
    };
    typedef hkFlags<FlagsEnum, hkUint32> Flags;
    const hkTransformf& getTransform() const { return m_transform; }
    hkBool32 isValid() const { return m_flags.anyIsSet(IS_STATIC | IS_DYNAMIC); }
    hkBool32 isAddedToWorld() const { return m_broadPhaseId - 0xffffffff; }
    hkBool32 isStatic() const { return m_flags.anyIsSet(IS_STATIC); }
    hkBool32 isDynamic() const { return m_flags.anyIsSet(IS_DYNAMIC); }
    hkBool32 isKeyframed() const { return m_flags.anyIsSet(IS_KEYFRAMED); }
    hkBool32 isActive() const { return m_flags.anyIsSet(IS_ACTIVE); }
    bool isInactive() const { return Flags(m_flags.get(IS_ACTIVE | IS_STATIC)) == Flags(0); }

    hkTransformf m_transform;
    Flags m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkUint16 m_aabbMin[4];
    hkUint16 m_aabbMax[4];
    hkUint32 m_id;
    hkUint32 m_nextAttachedBodyId;
    hkUint32 m_motionId;
    hkUint32 m_broadPhaseId;
};


class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};

class bhkWorld {
public:
    char m_base[0x60];
    hknpBSWorld* spWorldNP;
};

class ExtraDismemberedLimbs {
public:
    char m_base[0x30];
    unsigned int uiLimbs;
};

class TESObjectREFR {
public:
    const char* GetBaseFullName() const;
    char m_form[0x14];
    unsigned int iFormID;
    unsigned char cFormFlags[2];
    unsigned char cFormType;
    char m_ref[0xb8 - 0x1b];
    TESObjectCELL* pParentCell;
    char m_ref2[0x100 - 0xc0];
    ExtraDataList* spExtraList;
};

class Actor : public TESObjectREFR {};

class PlayerCharacter : public Actor {
public:
    char m_player[0x700 - 0x108];
    NiPoint3A LastKnownGoodPosition;
};

class bhkNPCollisionObject {
public:
    static bhkNPCollisionObject* Getbhk(const hknpBody& arBody);
    bool IsTrigger() const;
    bool IsBodyConstrained() const;
    bool IsCompoundBody() const;
    bool IsBodyFirstAttachedToMotion() const;
    bool IsPendingAddToWorld() const;
    bool GetFlagBit(int bit) const { return (m_uFlags >> bit) & 1; }
    char m_base[0x18];
    unsigned short m_uFlags;
    bhkPhysicsSystem* spSystem;
    unsigned int uiSystemBodyIdx;
};

class CFilter {
public:
    bool GetNoCollision() const { return (filter >> 14) & 1; }
    bool GetMoppScaled() const { return (filter >> 13) & 1; }
    unsigned int GetLayer() const { return layer; }
    union {
        unsigned int filter;
        struct {
            unsigned int layer : 7;
            unsigned int reserved7 : 1;
            unsigned int bipedPart : 5;
            unsigned int moppScaled : 1;
            unsigned int noCollision : 1;
            unsigned int reserved15 : 1;
            unsigned int group : 16;
        };
    };
};

namespace TESHavokUtilities {
TESObjectREFR* FindBodyIdRef(const hknpBSWorld& arWorld, hknpBodyId aBodyId);
}

extern const char* NVFlex_shapeString(int shapeType);
extern const char* NVFlex_printBipedPart(unsigned int bipedPart);
extern ExtraDismemberedLimbs* ExtraDataList_GetDismembermentExtra(ExtraDataList* self);
extern bool bhkNPCollisionObject_IsBodyConstrainedToWorld(const bhkNPCollisionObject* self);
extern bool bhkNPCollisionObject_IsBodyConstrainedChild(const bhkNPCollisionObject* self);
extern bool bhkNPCollisionObject_HasInstance(const bhkNPCollisionObject* self);

namespace NVFlex {
void printHknpBodyInfo(const hknpBody& b, bool prtBody, bool prtFilter, bool prtLayer, bool prtObj);
}

// src: PC_PDB_2019 0x14027a760
void NVFlex::printHknpBodyInfo(const hknpBody& b, bool prtBody, bool prtFilter, bool prtLayer, bool prtObj) {
    NiPoint3 playerPos = pPlayer_2->LastKnownGoodPosition;
    hkVector4f bPos;
    bPos.set(0.0f, 0.0f, 0.0f, 0.0f);
    hkTransformf trans = b.getTransform();
    bPos.setTransformedPos(trans, bPos);
    const hknpShape* shape = b.m_shape;
    hkUint32 id = b.m_id;
    NiPoint3 bodyPos;
    bodyPos.x = bPos.getComponent(0).getReal() * fHk2BSScaleSC_utility;
    bodyPos.y = bPos.getComponent(1).getReal() * fHk2BSScaleSC_utility;
    bodyPos.z = bPos.getComponent(2).getReal() * fHk2BSScaleSC_utility;
    NiPoint3 offset;
    offset.x = bodyPos.x - playerPos.x;
    offset.y = bodyPos.y - playerPos.y;
    offset.z = bodyPos.z - playerPos.z;
    float dist = sqrtf(offset.x * offset.x + offset.y * offset.y + offset.z * offset.z) * fBS2HkScaleSC_utility;
    printf("id %u, player dist %f m, shape %s, ", id, dist, NVFlex_shapeString(shape->getType()));

    if (shape->getType() == 7 || shape->getType() == 8) {
        hkLocalArray<hknpShapeInstanceId> ids(16);
        const hknpCompoundShape* compound = static_cast<const hknpCompoundShape*>(shape);
        int capacity = compound->getCapacity();
        ids.reserve(capacity);
        for (int i = 0; i < capacity; ++i) {
            if (compound->isAllocated(hknpShapeInstanceId(i))) {
                ids.pushBackUnchecked(hknpShapeInstanceId(i));
            }
        }
        printf("#comp %d, ", ids.getSize());
    }

    if (shape->getType() == 5) {
        int numConvex = 0;
        int numCapsule = 0;
        int numPolytope = 0;
        int numScaled = 0;
        int numSphere = 0;
        int numOther = 0;
        hknpShapeKey shapeKey = 0xffffffff;
        for (int more = shape->getNextShapeKeys(&shapeKey, 1, 0xffffffff, &hknpShapeKeyIteratorState());
             more && shapeKey != 0xffffffff;
             more = shape->getNextShapeKeys(&shapeKey, 1, shapeKey, &hknpShapeKeyIteratorState())) {
            hknpShapeCollectorWithInplaceTriangle collector;
            collector.reset(trans, 10);
            int numShapes = shape->getLeafShapes(&shapeKey, 1, &collector);
            for (int i = 0; i < numShapes; ++i) {
                collector.prepareShape(i);
                switch (collector.m_shapeOut->getType()) {
                case 0:
                    ++numConvex;
                    break;
                case 3:
                    ++numCapsule;
                    break;
                case 1:
                    ++numPolytope;
                    break;
                case 11:
                    ++numScaled;
                    break;
                case 2:
                    ++numSphere;
                    break;
                case 4:
                    break;
                default:
                    ++numOther;
                    break;
                }
            }
        }
        printf(str_tri_d_conv_d_caps_d_poly_d_scal_d_sphe_d, static_cast<const hknpCompressedMeshShape*>(shape)->m_numTriangles, numConvex, numCapsule,
               numPolytope, numScaled, numSphere, numOther);
    }

    PlayerCharacter* player = pPlayer_2;
    if (player && player->pParentCell) {
        bhkWorld* world = player->pParentCell->GetHavokWorld();
        if (world && world->spWorldNP) {
            hknpBodyId id;
            id.m_value = b.m_id;
            TESObjectREFR* ref = TESHavokUtilities::FindBodyIdRef(*world->spWorldNP, id);
            if (ref) {
                const char* name = ref->GetBaseFullName();
                if (name && name[0]) {
                    printf("name %s, ", name);
                }
                printf("formID: %u, ", ref->iFormID);
                Actor* actor = ref->cFormType == 0x41 ? static_cast<Actor*>(ref) : 0;
                if (actor) {
                    printf("Actor, ");
                    ExtraDismemberedLimbs* limbs = ExtraDataList_GetDismembermentExtra(actor->spExtraList);
                    if (limbs) {
                        printf("dislimbs %u, ", limbs->uiLimbs);
                    }
                }
            }
        }
    }

    if (prtBody) {
        printf("is{ ");
        if (b.isValid()) printf("valid ");
        if (b.isAddedToWorld()) printf("added ");
        if (b.isStatic()) printf("static ");
        if (b.isDynamic()) printf("dynamic ");
        if (b.isKeyframed()) printf("keyframed ");
        if (b.isActive()) printf("active ");
        if (b.isInactive()) printf("inactive ");
        if (b.m_flags.anyIsSet(hknpBody::DONT_COLLIDE)) printf("DONT_COLLIDE ");
        if (b.m_flags.anyIsSet(hknpBody::DONT_BUILD_CONTACT_JACOBIANS)) printf("DONT_BUILD_CONTACT_JACOBIANS ");
        if (b.m_flags.anyIsSet(hknpBody::RAISE_TRIGGER_EVENTS)) printf("RAISE_TRIGGER_EVENTS ");
        if (b.m_flags.anyIsSet(hknpBody::RAISE_MANIFOLD_STATUS_EVENTS)) printf("RAISE_MANIFOLD_STATUS_EVENTS ");
        if (b.m_flags.anyIsSet(hknpBody::RAISE_MANIFOLD_PROCESSED_EVENTS)) printf("RAISE_MANIFOLD_PROCESSED_EVENTS ");
        if (b.m_flags.anyIsSet(hknpBody::RAISE_CONTACT_IMPULSE_EVENTS)) printf("RAISE_CONTACT_IMPULSE_EVENTS ");
        if (b.m_flags.anyIsSet(hknpBody::ENABLE_RESTITUTION)) printf("ENABLE_RESTITUTION ");
        if (b.m_flags.anyIsSet(hknpBody::ENABLE_TRIGGER_MODIFIER)) printf("ENABLE_TRIGGER_MODIFIER ");
        if (b.m_flags.anyIsSet(hknpBody::ENABLE_IMPULSE_CLIPPING)) printf("ENABLE_IMPULSE_CLIPPING ");
        if (b.m_flags.anyIsSet(hknpBody::ENABLE_MASS_CHANGER)) printf("ENABLE_MASS_CHANGER ");
        if (b.m_flags.anyIsSet(hknpBody::ENABLE_SOFT_CONTACTS)) printf("ENABLE_SOFT_CONTACTS ");
        if (b.m_flags.anyIsSet(hknpBody::ENABLE_SURFACE_VELOCITY)) printf("ENABLE_SURFACE_VELOCITY ");
        if (b.m_flags.anyIsSet(hknpBody::TEMP_REBUILD_COLLISION_CACHES)) printf("TEMP_REBUILD_COLLISION_CACHES ");
        if (b.m_flags.anyIsSet(hknpBody::TEMP_DROP_NEW_CVX_CVX_COLLISIONS)) printf("TEMP_DROP_NEW_CVX_CVX_COLLISIONS ");
        if (b.m_flags.anyIsSet(hknpBody::TEMP_BODY_OR_AABB_IS_MODIFIED)) printf("TEMP_BODY_OR_AABB_IS_MODIFIED ");
        if (b.m_flags.anyIsSet(hknpBody::TEMP_REBUILD_CONTACT_CACHES)) printf("TEMP_REBUILD_CONTACT_CACHES ");
        if (b.m_flags.anyIsSet(hknpBody::IS_NON_RUNTIME)) printf("IS_NON_RUNTIME ");
        if (b.m_flags.anyIsSet(hknpBody::IS_BREAKABLE)) printf("IS_BREAKABLE ");
        if (b.m_flags.anyIsSet(hknpBody::USER_FLAG_0)) printf("USER_FLAG_0 ");
        if (b.m_flags.anyIsSet(hknpBody::USER_FLAG_1)) printf("USER_FLAG_1 ");
        if (b.m_flags.anyIsSet(hknpBody::USER_FLAG_2)) printf("USER_FLAG_2 ");
        if (b.m_flags.anyIsSet(hknpBody::USER_FLAG_3)) printf("USER_FLAG_3 ");
        if (b.m_flags.anyIsSet(hknpBody::USER_FLAG_4)) printf("USER_FLAG_4 ");
        if (b.m_flags.anyIsSet(hknpBody::USER_FLAG_5)) printf("USER_FLAG_5 ");
        if (b.m_flags.anyIsSet(hknpBody::USER_FLAG_6)) printf("USER_FLAG_6 ");
        printf(str_empty_17);
    }

    CFilter filter;
    filter.filter = b.m_collisionFilterInfo;
    if (prtFilter) {
        printf("collision filter[ ");
        if (filter.GetNoCollision()) printf("NOCOLFLAG ");
        if (filter.GetMoppScaled()) printf("MOPPSCALEDFLAG ");
        if (filter.layer == 30 && filter.bipedPart == 31) printf("CC_BUMPER ");
        printf(str_empty_18);
        printf("biped part[ ");
        printf(str_s_3, NVFlex_printBipedPart(filter.bipedPart));
        printf(str_empty_18);
        printf("group[ ");
        printf(str_u_3, filter.group);
        printf(str_empty_18);
    }

    if (prtLayer) {
        printf("collision layer[ ");
        if (filter.GetLayer() == 0) printf("L_UNIDENTIFIED ");
        if (filter.GetLayer() == 1) printf("L_STATIC ");
        if (filter.GetLayer() == 2) printf("L_ANIMSTATIC ");
        if (filter.GetLayer() == 3) printf("L_TRANSPARENT ");
        if (filter.GetLayer() == 4) printf("L_CLUTTER ");
        if (filter.GetLayer() == 5) printf("L_WEAPON ");
        if (filter.GetLayer() == 6) printf("L_PROJECTILE ");
        if (filter.GetLayer() == 7) printf("L_SPELL ");
        if (filter.GetLayer() == 8) printf("L_BIPED ");
        if (filter.GetLayer() == 9) printf("L_TREES ");
        if (filter.GetLayer() == 10) printf("L_PROPS ");
        if (filter.GetLayer() == 11) printf("L_WATER ");
        if (filter.GetLayer() == 12) printf("L_TRIGGER ");
        if (filter.GetLayer() == 13) printf("L_TERRAIN ");
        if (filter.GetLayer() == 14) printf("L_TRAP ");
        if (filter.GetLayer() == 15) printf("L_NONCOLLIDABLE ");
        if (filter.GetLayer() == 16) printf("L_CLOUDTRAP ");
        if (filter.GetLayer() == 17) printf("L_GROUND ");
        if (filter.GetLayer() == 18) printf("L_PORTAL ");
        if (filter.GetLayer() == 19) printf("L_DEBRIS_SMALL ");
        if (filter.GetLayer() == 20) printf("L_DEBRIS_LARGE ");
        if (filter.GetLayer() == 21) printf("L_ACOUSTIC_SPACE ");
        if (filter.GetLayer() == 22) printf("L_UNIDENTIL_ACTORZONEFIED ");
        if (filter.GetLayer() == 23) printf("L_PROJECTILEZONE ");
        if (filter.GetLayer() == 24) printf("L_GASTRAP ");
        if (filter.GetLayer() == 25) printf("L_SHELLCASING ");
        if (filter.GetLayer() == 26) printf("L_TRANSPARENT_SMALL ");
        if (filter.GetLayer() == 27) printf("L_INVISIBLE_WALL ");
        if (filter.GetLayer() == 28) printf("L_TRANSPARENT_SMALL_ANIM ");
        if (filter.GetLayer() == 29) printf("L_CLUTTER_LARGE ");
        if (filter.GetLayer() == 30) printf("L_CHARCONTROLLER ");
        if (filter.GetLayer() == 31) printf("L_STAIRHELPER ");
        if (filter.GetLayer() == 32) printf("L_DEADBIP ");
        if (filter.GetLayer() == 33) printf("L_BIPED_NO_CC ");
        if (filter.GetLayer() == 34) printf("L_AVOIDBOX ");
        if (filter.GetLayer() == 35) printf("L_COLLISIONBOX ");
        if (filter.GetLayer() == 36) printf("L_CAMERASPHERE ");
        if (filter.GetLayer() == 37) printf("L_DOORDETECTION ");
        if (filter.GetLayer() == 38) printf("L_CONEPROJECTILE ");
        if (filter.GetLayer() == 39) printf("L_CAMERA ");
        if (filter.GetLayer() == 40) printf("L_ITEMPICKER ");
        if (filter.GetLayer() == 41) printf("L_LOS ");
        if (filter.GetLayer() == 42) printf("L_PATHINGPICK ");
        if (filter.GetLayer() == 43) printf("L_UNUSED_0 ");
        if (filter.GetLayer() == 44) printf("L_UNUSED_1 ");
        if (filter.GetLayer() == 45) printf("L_SPELLEXPLOSION ");
        if (filter.GetLayer() == 46) printf("L_DROPPINGPICK ");
        if (filter.GetLayer() == 47) printf("NUMFILTERLAYERS ");
        printf(str_empty_18);
    }

    bhkNPCollisionObject* obj = bhkNPCollisionObject::Getbhk(b);
    if (prtObj && obj) {
        printf("hknpObj{[%u], ", obj->uiSystemBodyIdx);
        if (obj->IsTrigger()) printf("trigger ");
        if (bhkNPCollisionObject_IsBodyConstrainedToWorld(obj)) printf("ConstrainedToWorld ");
        if (obj->IsBodyConstrained()) printf("Constrained ");
        if (bhkNPCollisionObject_IsBodyConstrainedChild(obj)) printf("ConstrainedChild ");
        if (obj->IsCompoundBody()) printf("CompoundBody ");
        if (obj->IsBodyFirstAttachedToMotion()) printf("FirstAttachedToMotion ");
        if (obj->IsPendingAddToWorld()) printf("PendingAddToWorld ");
        if (bhkNPCollisionObject_HasInstance(obj)) printf("HasInstance ");
        if (bhkNPCollisionObjectBase_bAlwaysReportTransform) printf("AlwaysReportTransform ");
        if (obj->GetFlagBit(2)) printf("Notify ");
        if (obj->GetFlagBit(3)) printf("SetLocal ");
        if (obj->GetFlagBit(6)) printf("Reset ");
        if (obj->GetFlagBit(7)) printf("SyncOnUpdate ");
        if (obj->GetFlagBit(11)) printf("DismemberedLimb ");
        if (obj->GetFlagBit(10)) printf("AnimTargeted ");
        printf(str_empty_17);
    }
    printf(str_empty_12);
}
}   // namespace ns_NVFlex_printHknpBodyInfo
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
