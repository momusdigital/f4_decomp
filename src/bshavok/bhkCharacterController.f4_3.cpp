// Functions of bshavok/bhkCharacterController in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_bhkCharacterController
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "hknpCollisionTypes.h"
#include "types/BSBound.h"

// @f4 0x141d9c8d0  bshavok/bhkCharacterController.cpp:1419
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_bhkCharacterController
#define HKMASKALIGN_SPECIAL_MEMBERS
#define g_vectorfConstants g_vectorfConstants_2
#define HK_DISABLE_MATH_CONSTRUCTORS

extern __declspec(thread) unsigned etMemContextS;
extern unsigned bhkCharacterController_uiBumperMaterialIDS;

struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContext() { etMemContextS = previous; }
};



class hknpShapeInstance {
public:
    hkTransformf m_transform;
    hkVector4f m_scale;
    hkRefPtr<const hknpShape> m_shape;
    hkUint16 m_shapeTag, m_destructionTag;
    hkUint8 m_padding[30];

    bool isFree() const { return m_padding[4] != 0; }
    bool isEnabled() const {
        const unsigned flags = static_cast<unsigned>(m_transform.getColumn(0).getInt24W());
        return ((flags >> 6) & 1) != 0;
    }
    void calculateAabb(hkAabb& aabbOut) const;
};

class hknpCompoundShape : public hknpShape {
public:
    unsigned char compositeData[0x60 - sizeof(hknpShape)];
    hkArray<hknpShapeInstance> m_instances;

    struct Iterator {
        const hknpCompoundShape& shape;
        int index;

        Iterator(const hknpCompoundShape& s) : shape(s), index(-1) { next(); }
        void next() {
            while (++index < shape.m_instances.getSize())
                if (!get().isFree())
                    return;
            index = -1;
        }
        bool isValid() const { return index != -1; }
        const hknpShapeInstance& get() const { return shape.m_instances[static_cast<short>(index)]; }
    };
};

namespace bhkUtilFunctions {
    unsigned GetMaterialForShape(const hknpShape* apShape, unsigned aKey);
}

enum SHAPE_TYPES { kShapeCount = 2 };
class bhkCharacterControllerCinfo {
public:
    struct Methods {
        void* setup[4];
        float (*GetRadius)(const bhkCharacterControllerCinfo*);
        void (*SetRadius)(const bhkCharacterControllerCinfo*, float);
    };
    const Methods* methods;
    unsigned char initialState[0x48 - 8];
    SHAPE_TYPES eShapeType;
    unsigned char dimensions[0x80 - 0x4c];
    hkRefPtr<hknpShape> spShapes[kShapeCount];
};

class bhkCharacterController {
    struct Methods {
        void* inherited[51];
        void (*GetPosition)(bhkCharacterController*, hkVector4f&, bool);
        void* movement[15];
        void (*SetShape)(bhkCharacterController*, hknpShape*, const hkVector4f&);
    };
    const Methods* methods;
    unsigned char collisionState[0x1a0 - 8];
public:
    hkVector4f RotCenter;
private:
    unsigned char controllerSetup[0x1f0 - 0x1b0];
    BSBound CollisionBound, BumperCollisionBound;
    unsigned char movementState[0x354 - 0x250];
    SHAPE_TYPES eShapeType, eSizedShapeType;
    hkRefPtr<hknpShape> spShapes[kShapeCount];
    float fRadius;
    unsigned char controllerState[0x441 - 0x374];
    bool bHasBumper;
public:
    hknpShape* GetShape() const;
protected:
    void InitShapes(const bhkCharacterControllerCinfo& arInfo);
};

static const float fHk2BSScaleSC_bhkCharacterController = 69.9912491f;

// Both calls pass the controller first, followed by the source box and destination bound.
// @f4-second-body 0x141d9cc10
void bhkCharacterController_CreateBoundFromAABB(bhkCharacterController* self, const hkAabb& arAABB, BSBound& arBound)
{
    hkVector4f center;
    hkVector4f halfExtents;
    arAABB.getHalfExtents(halfExtents);
    arAABB.getCenter(center);
    center.add(self->RotCenter);
    NiPoint3 sceneCenter;
    sceneCenter.x = center.getComponent(0).getReal() * fHk2BSScaleSC_bhkCharacterController;
    sceneCenter.y = center.getComponent(1).getReal() * fHk2BSScaleSC_bhkCharacterController;
    sceneCenter.z = center.getComponent(2).getReal() * fHk2BSScaleSC_bhkCharacterController;
    arBound.Center = sceneCenter;
    NiPoint3 sceneExtents;
    sceneExtents.x = halfExtents.getComponent(0).getReal() * fHk2BSScaleSC_bhkCharacterController;
    sceneExtents.y = halfExtents.getComponent(1).getReal() * fHk2BSScaleSC_bhkCharacterController;
    sceneExtents.z = halfExtents.getComponent(2).getReal() * fHk2BSScaleSC_bhkCharacterController;
    arBound.Extents = sceneExtents;
}

static inline bool isBumper(const hknpShape* child) {
    if (!child)
        return false;
    const unsigned bumper = bhkCharacterController_uiBumperMaterialIDS;
    return bhkUtilFunctions::GetMaterialForShape(child, ~0u) == bumper;
}

// src: PC_PDB_2019 0x141d9c8d0
void bhkCharacterController::InitShapes(const bhkCharacterControllerCinfo& arInfo)
{
    MemoryContext context(0x38);
    for (int i = 0; i < kShapeCount; ++i)
        spShapes[i] = arInfo.spShapes[i].val();

    SHAPE_TYPES type = arInfo.eShapeType;
    if (eShapeType != type && type < kShapeCount && spShapes[type].val()) {
        eShapeType = type;
        hkVector4f position;
        methods->GetPosition(this, position, false);
        hknpShape* active = GetShape();
        methods->SetShape(this, active, position);
    }
    const float radius = arInfo.methods->GetRadius(&arInfo);
    // The fallback also runs when the radius comparison is unordered.
    if (!(radius >= fRadius))
        arInfo.methods->SetRadius(&arInfo, fRadius);

    hkAabb collisionAABB, bumperAABB;
    collisionAABB.m_min = hkVector4f::getConstant<HK_QUADREAL_0>();
    collisionAABB.m_max = hkVector4f::getConstant<HK_QUADREAL_0>();
    bumperAABB.m_min = hkVector4f::getConstant<HK_QUADREAL_0>();
    bumperAABB.m_max = hkVector4f::getConstant<HK_QUADREAL_0>();
    hknpShape* shape = GetShape();
    if (shape) {
        if (bHasBumper && shape->getType() == 8) {
            const hknpCompoundShape& compound = *static_cast<const hknpCompoundShape*>(shape);
            for (hknpCompoundShape::Iterator it(compound); it.isValid(); it.next()) {
                const hknpShapeInstance& instance = it.get();
                hkAabb shapeAABB;
                if (isBumper(instance.m_shape.val())) {
                    instance.calculateAabb(shapeAABB);
                    bumperAABB.includeAabb(shapeAABB);
                } else if (instance.isEnabled()) {
                    instance.calculateAabb(shapeAABB);
                    collisionAABB.includeAabb(shapeAABB);
                }
            }
        } else {
            shape->calcAabb(hkTransformf::getIdentity(), collisionAABB);
        }
        bumperAABB.includeAabb(collisionAABB);
    }
    bhkCharacterController_CreateBoundFromAABB(this, collisionAABB, CollisionBound);
    bhkCharacterController_CreateBoundFromAABB(this, bumperAABB, BumperCollisionBound);
}
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")
