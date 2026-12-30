#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"
#include "havok_base.h"

struct hkDiagonalizedMassProperties {
    float m_volume, m_mass;
    hkVector4f m_centerOfMass, m_inertiaTensor;
    hkQuaternionf m_majorAxisSpace;
};
class hkCompressedMassProperties {
    unsigned short m_centerOfMass[4], m_inertia[4], m_majorAxisSpace[4];
    float m_mass, m_volume;

  public:
    void unpack(hkDiagonalizedMassProperties *) const;
    void pack(const hkDiagonalizedMassProperties &);
};
class hknpShapeMassProperties : public hkReferencedObject {
  public:
    hkCompressedMassProperties m_compressedMassProperties;
};
class hkRefCountedProperties {
    struct Entry {
        hkReferencedObject *m_object;
        unsigned short m_key;
    };
    hkArray<Entry> m_entries;

  public:
    enum ReferenceCountHandling { INCREMENT_REFERENCE_COUNT };
    hkRefCountedProperties();
    hkReferencedObject *accessProperty(unsigned short) const;

  protected:
    friend class hknpShape;
    void addPropertyInternal(unsigned short, hkReferencedObject *, ReferenceCountHandling);

  public:
    void *operator new(size_t n) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)n); }
    void operator delete(void *p) {
        hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkRefCountedProperties));
    }
};

template <class T> class hkSignal1 {
  public:
    void fire(T);
    void *m_slots;
};
struct hknpShapeSignals {
    hkSignal1<hkUint8> m_shapeMutated;
    hkSignal1<void *> m_shapeDestroyed;
};
struct hknpShapeType {
    enum Enum { DYNAMIC_COMPOUND = 8, SCALED_CONVEX = 11 };
};
class hknpShape : public hkReferencedObject {
  public:
    enum ScaleMode { SCALE_SURFACE };
    struct MassConfig {
        MassConfig() : m_massOrNegativeDensity(-1.0f) {
            m_inertiaFactor = 1.5f;
            m_quality = 2;
        }
        int m_quality;
        float m_inertiaFactor, m_massOrNegativeDensity;
    };
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void unresolved_vfunc_06();
    virtual hknpShapeSignals *getMutationSignals();
    virtual void unresolved_vfunc_08();
    virtual void unresolved_vfunc_09();
    virtual void unresolved_vfunc_0a();
    virtual void unresolved_vfunc_0b();
    virtual void unresolved_vfunc_0c();
    virtual void unresolved_vfunc_0d();
    virtual void unresolved_vfunc_0e();
    virtual void unresolved_vfunc_0f();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_1a();

    virtual void buildMassProperties(const MassConfig &, hkDiagonalizedMassProperties &) const;
    hknpShapeMassProperties *getMassProperties() const {
        if (!m_properties)
            return 0;
        return static_cast<hknpShapeMassProperties *>(m_properties->accessProperty(0xf100));
    }
    __forceinline void setMassProperties(const hkDiagonalizedMassProperties &props) {
        hknpShapeMassProperties *old = getMassProperties();
        hknpShapeMassProperties *mass = old ? old : new hknpShapeMassProperties;
        mass->m_compressedMassProperties.pack(props);
        if (!m_properties)
            m_properties = new hkRefCountedProperties;
        m_properties->addPropertyInternal(0xf100, mass,
                                          hkRefCountedProperties::INCREMENT_REFERENCE_COUNT);
        if (!old)
            mass->removeReference();
    }
    enum { IS_CONVEX = 1 };
    hkReal getConvexRadius() const { return m_convexRadius; }
    bool isConvex() const { return (m_flags & IS_CONVEX) != 0; }
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits, m_dispatchType;
    float m_convexRadius;
    hkUlong m_userData;
    hkRefCountedProperties *m_properties;
    hkUint8 m_padding[8];
};
template <class T> class hkRelArray {
  public:
    const T *begin() const {
        return reinterpret_cast<const T *>(reinterpret_cast<const char *>(this) + m_offset);
    }
    hkUint16 m_size;
    hkUint16 m_offset;
};

class hkcdVertex : public hkVector4f {};
class hknpConvexShape : public hknpShape {
  public:
    const hkcdVertex *getVertices() const { return m_vertices.begin(); }
    int getNumVertices() const { return m_vertices.m_size; }
    hkRelArray<hkcdVertex> m_vertices;
};
class hknpShapeUtil {
  public:
    static void calcScalingParameters(hknpShapeType::Enum, const hkcdVertex *__restrict, int,
                                      hknpShape::ScaleMode, hkVector4f *__restrict, float *__restrict,
                                      hkVector4f *__restrict);
};
class hknpDecoratorShape : public hknpShape {
  protected:
    const hknpShape *m_coreShape;
    int m_coreShapeSize;
};
class hknpScaledConvexShapeBase : public hknpDecoratorShape {
  public:
    const hkVector4f &getScale() const { return m_scale; }
    const hknpConvexShape *getChildShape() const {
        return static_cast<const hknpConvexShape *>(m_coreShape);
    }
    __forceinline void setScale(const hkVector4f &scale) {
        m_scale = scale;
        const hknpConvexShape *child = getChildShape();
        m_convexRadius = child->getConvexRadius();
        hknpShapeUtil::calcScalingParameters(child->getType(), child->getVertices(),
                                             child->getNumVertices(), SCALE_SURFACE, &m_scale,
                                             &m_convexRadius, &m_translation);
        hkVector4f x;
        x.setBroadcast<0>(m_scale);
        m_scale.setInt24W(x.equal(m_scale).allAreSet<hkVector4ComparisonMask::MASK_XYZ>());
        if (getMutationSignals())
            getMutationSignals()->m_shapeMutated.fire(3);
    }
    hkVector4f m_scale, m_translation;
};
class hknpScaledConvexShape : public hknpScaledConvexShapeBase {
  public:
    hknpScaledConvexShape(const hknpConvexShape *, const hkVector4f &, ScaleMode);
    hknpShapeSignals m_mutationSignals;
};

struct hknpShapeInstance {
    void setScale(const hkVector4f &, hknpShape::ScaleMode);
    const hkVector4f &getScale() const { return m_scale; }
    // A free slot stores the next index in the first four bytes and marks the fifth.
    bool isEmpty() const { return m_padding[4] != 0; }
    hkTransformf m_transform;
    hkVector4f m_scale;
    hkRefPtr<const hknpShape> m_shape;
    hkUint16 m_shapeTag, m_destructionTag;
    hkUint8 m_padding[30];
};
struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<hkInt16, 0x7fff, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

class hknpCompositeShape : public hknpShape {
    hkUint8 m_edgeWeldingMap[40];
    hkUint32 m_shapeTagCodecInfo;
};
template <typename T, typename Id, int Growth, typename Operations> class hkFreeListArray {
    hkArray<T> m_elements;
    int m_firstFree;

  public:
    int getCapacity() const { return m_elements.getSize(); }
    bool isAllocated(Id id) const { return !m_elements[id.value()].isEmpty(); }
    const T &operator[](Id id) const { return m_elements[id.value()]; }
};
class hknpCompoundShape : public hknpCompositeShape {
  public:
    const hknpShapeInstance &getInstance(hknpShapeInstanceId id) const { return m_instances[id]; }
    int getCapacity() const { return m_instances.getCapacity(); }
    bool isAllocated(hknpShapeInstanceId id) const { return m_instances.isAllocated(id); }
    __forceinline void getAllInstanceIds(hkArray<hknpShapeInstanceId> &instanceIdsOut) const {
        const int capacity = getCapacity();
        instanceIdsOut.reserve(capacity);
        for (int i = 0; i < capacity; ++i) {
            if (isAllocated(hknpShapeInstanceId(i))) {
                instanceIdsOut.pushBackUnchecked(hknpShapeInstanceId(i));
            }
        }
    }
    hkFreeListArray<hknpShapeInstance, hknpShapeInstanceId, 8, hknpShapeInstance> m_instances;
};

class hknpDynamicCompoundShape : public hknpCompoundShape {
  public:
    void updateInstances(const hknpShapeInstanceId *, int, const hknpShapeInstance *);
    void optimize();
};
class hkLocalFrame : public hkReferencedObject {
  public:
    virtual void getTransform(hkTransformf &) const;
    virtual void setTransform(const hkTransformf &);
    virtual void unresolved_vfunc_06();
    virtual void unresolved_vfunc_07();
    virtual void unresolved_vfunc_08();
    virtual void unresolved_vfunc_09();
    virtual void unresolved_vfunc_0a();

    virtual int getNumChildFrames() const;
    virtual hkLocalFrame *getChildFrame(int);
};

typedef hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdDiscriminant> hknpBodyId;
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, struct hknpMotionIdBaseDiscriminant> {
    hknpMotionId() {}
    explicit hknpMotionId(int id) : hkHandle(id) {}
};
struct hknpMotionPropertiesId
    : hkHandle<hkUint16, 0xffff, struct hknpMotionPropertiesIdBaseDiscriminant> {
    hknpMotionPropertiesId() {}
    explicit hknpMotionPropertiesId(int id) : hkHandle(id) {}
    static hknpMotionPropertiesId invalid() { return hknpMotionPropertiesId(InvalidValue); }
};
struct hknpBodyCinfo {
    const hknpShape *m_shape;
    hknpBodyId m_reservedBodyId;
    hknpMotionId m_motionId;
    hkHandle<hkUint8, 255, struct hknpBodyQualityIdBaseDiscriminant> m_qualityId;
    hkHandle<hkUint16, 65535, struct hknpMaterialIdBaseDiscriminant> m_materialId;
    unsigned m_collisionFilterInfo, m_flags;
    float m_collisionLookAheadDistance;
    hkStringPtr m_name;
    hkUlong m_userData;
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    hkUint8 m_spuFlags;
    hkRefPtr<hkLocalFrame> m_localFrame;
};
struct hknpMotionCinfo {
    hknpMotionCinfo();
    void initializeAsKeyFramed(const hknpBodyCinfo *, int);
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

class hkpConstraintData : public hkReferencedObject {
  public:
    enum ConstraintType { LIMITED_HINGE = 2, RAGDOLL = 7, BREAKABLE = 12, FIXED = 23 };
    virtual int getType() const;
    hkUint64 m_userData;
};
class hkpWrappedConstraintData : public hkpConstraintData {
  public:
    virtual void unresolved_vfunc_05();
    virtual void unresolved_vfunc_06();
    virtual void unresolved_vfunc_07();
    virtual void unresolved_vfunc_08();
    virtual void unresolved_vfunc_09();
    virtual void unresolved_vfunc_0a();
    virtual void unresolved_vfunc_0b();
    virtual void unresolved_vfunc_0c();
    virtual void unresolved_vfunc_0d();
    virtual void unresolved_vfunc_0e();
    virtual void unresolved_vfunc_0f();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();

    virtual hkpConstraintData *getWrappedConstraintData();

    hkRefPtr<hkpConstraintData> m_constraintData;
};
class hknpBreakableConstraintData : public hkpWrappedConstraintData {
  public:
    void setBreakingThreshold(float);
    float m_threshold;
};
// The caller multiplies the floating-point return value before setting the threshold.
extern float hknpBreakableConstraintData_getBreakingThreshold(hknpBreakableConstraintData const *self);
struct hkpSetLocalTransformsConstraintAtom {
    hkUint16 m_type;
    hkTransformf m_transformA, m_transformB;
    hkTransformf &getTransformA() { return m_transformA; }
    hkTransformf &getTransformB() { return m_transformB; }
};
// These three joint types all start their atom block with the two local transforms.
class hkpLimitedHingeConstraintData : public hkpConstraintData {
  public:
    struct Atoms {
        hkpSetLocalTransformsConstraintAtom m_transforms;
    } m_atoms;
    Atoms &getAtoms() { return m_atoms; }
};
class hkpRagdollConstraintData : public hkpConstraintData {
  public:
    struct Atoms {
        hkpSetLocalTransformsConstraintAtom m_transforms;
    } m_atoms;
    Atoms &getAtoms() { return m_atoms; }
};
class hkpFixedConstraintData : public hkpConstraintData {
  public:
    struct Atoms {
        hkpSetLocalTransformsConstraintAtom m_transforms;
    } m_atoms;
    Atoms &getAtoms() { return m_atoms; }
};
struct hknpConstraintCinfo {
    hkRefPtr<hkpConstraintData> m_constraintData;
    hknpBodyId m_bodyA, m_bodyB;
    hkUint8 m_flags;
};
class hknpPhysicsSystemData : public hkReferencedObject {
  public:
    hkArray<class hknpMaterial> m_materials;
    hkArray<class hknpMotionProperties> m_motionProperties;
    hkArray<hknpMotionCinfo> m_motionCinfos;
    hkArray<hknpBodyCinfo> m_bodyCinfos;
    hkArray<hknpConstraintCinfo> m_constraintCinfos;
};
class hkbRagdollInterface : public hkReferencedObject {};
class hkbnpRagdollInterface : public hkbRagdollInterface {
  protected:
    hkRefPtr<class hkbnpPhysicsInterface> m_physicsInterface;
    hkRefPtr<class hknpRagdoll> m_ragdoll;
    hkArray<hkReferencedObject *> m_scaledObjects;
    void scalePhysicsData(hknpPhysicsSystemData *data, hkReal scaleBy);
};

// src: PC_PDB_2019 0x1417374f0
void hkbnpRagdollInterface::scalePhysicsData(hknpPhysicsSystemData *data, hkReal scaleBy) {
    // At constant density, mass scales with volume and inertia adds two powers of length.
    hkSimdFloat32 scale = hkSimdFloat32::fromFloat(scaleBy);
    hkSimdFloat32 scale2;
    scale2.m_real = _mm_mul_ps(scale.m_real, scale.m_real);
    hkSimdFloat32 s_3;
    s_3.setMul(scale2, scale);
    hkSimdFloat32 s_3_inv, s_5_inv;
    s_3_inv.setReciprocal(s_3);
    hkSimdFloat32 s_5 = s_3 * scale2;
    s_5_inv.setReciprocal(s_5);
    hkVector4f uniformScaleBy;
    uniformScaleBy.setAll(scale);
    {
        hkPointerMap<const hknpShape *, hknpShape *> localDoneShapes;
        for (int i = 0; i < data->m_bodyCinfos.getSize(); ++i) {
            hknpBodyCinfo &body = data->m_bodyCinfos[i];
            hknpShape *scaled = 0;
            if (!body.m_shape)
                continue;
            if (localDoneShapes.hasKey(body.m_shape)) {
                localDoneShapes.get(body.m_shape, &scaled);
            } else {
                if (body.m_shape->getType() == hknpShapeType::SCALED_CONVEX) {
                    hknpScaledConvexShape *shape =
                        static_cast<hknpScaledConvexShape *>(const_cast<hknpShape *>(body.m_shape));
                    hkVector4f newScale;
                    newScale.setMul(shape->getScale(), uniformScaleBy);
                    shape->setScale(newScale);
                    shape->addReference();
                    scaled = shape;
                } else {
                    const hknpShape *original = body.m_shape;
                    if (original->isConvex()) {
                        scaled =
                            new hknpScaledConvexShape(static_cast<const hknpConvexShape *>(original),
                                                      uniformScaleBy, hknpShape::SCALE_SURFACE);
                    } else if (original->getType() == hknpShapeType::DYNAMIC_COMPOUND) {
                        hknpDynamicCompoundShape *compound = static_cast<hknpDynamicCompoundShape *>(
                            const_cast<hknpShape *>(body.m_shape));
                        hkArray<hknpShapeInstanceId> instancesOut;
                        compound->getAllInstanceIds(instancesOut);
                        for (int j = 0; j < instancesOut.getSize(); ++j) {
                            hknpShapeInstance shapeInstance = compound->getInstance(instancesOut[j]);
                            hkVector4f newScale;
                            newScale.setMul(shapeInstance.getScale(), uniformScaleBy);
                            shapeInstance.setScale(newScale, hknpShape::SCALE_SURFACE);
                            compound->updateInstances(&instancesOut[j], 1, &shapeInstance);
                        }
                        compound->optimize();
                        compound->addReference();
                        scaled = compound;
                    } else
                        continue;
                }
                if (hknpShapeMassProperties *mass = scaled->getMassProperties()) {
                    hkDiagonalizedMassProperties massProperties;
                    mass->m_compressedMassProperties.unpack(&massProperties);
                    massProperties.m_centerOfMass.mul(scale);
                    scaled->setMassProperties(massProperties);
                } else {
                    hknpShape::MassConfig massConfig;

                    hkDiagonalizedMassProperties massProperties;
                    scaled->buildMassProperties(massConfig, massProperties);
                    scaled->setMassProperties(massProperties);
                }
                m_scaledObjects.pushBack(scaled);
                localDoneShapes.insert(body.m_shape, scaled);
            }
            body.m_shape = scaled;
            if (!body.m_motionId.isValid()) {
                hknpMotionCinfo newCinfo;
                newCinfo.initializeAsKeyFramed(&body, 1);
                newCinfo.m_motionPropertiesId = hknpMotionPropertiesId::invalid();
                body.m_motionId = hknpMotionId(data->m_motionCinfos.getSize());
                data->m_motionCinfos.expandOne() = newCinfo;
            } else {
                hknpMotionCinfo &newCinfo = data->m_motionCinfos[body.m_motionId.value()];
                if (newCinfo.m_inverseMass != 0.0f) {
                    newCinfo.m_inverseMass *= s_3_inv.getReal();
                    newCinfo.m_inverseInertiaLocal.mul(s_5_inv);
                }
                hkTransformf transform;
                transform.setRotation(body.m_orientation);
                transform.setTranslation(body.m_position);
                hkVector4f comLocal;
                comLocal.setTransformedInversePos(transform, newCinfo.m_centerOfMassWorld);
                comLocal.mul(scale);
                transform.getTranslation().mul(scale);
                newCinfo.m_centerOfMassWorld.setTransformedPos(transform, comLocal);
            }
            body.m_position.mul(scale);
            if (body.m_localFrame) {
                hkArray<hkLocalFrame *> lfStack;
                lfStack.pushBack(body.m_localFrame);
                while (lfStack.getSize()) {
                    hkLocalFrame *frame = lfStack.back();
                    lfStack.popBack();
                    hkTransformf transform;
                    frame->getTransform(transform);
                    transform.getTranslation().mul(scale);
                    frame->setTransform(transform);
                    for (int child = 0; child < frame->getNumChildFrames(); ++child)
                        lfStack.pushBack(frame->getChildFrame(child));
                }
            }
        }
    }
    for (int i = 0; i < data->m_constraintCinfos.getSize(); ++i) {
        hkpConstraintData *constraint = data->m_constraintCinfos[i].m_constraintData;
        bool more = true;
        while (more) {
            more = false;
            switch (constraint->getType()) {
            case hkpConstraintData::BREAKABLE: {
                hknpBreakableConstraintData *breakable =
                    static_cast<hknpBreakableConstraintData *>(constraint);
                breakable->setBreakingThreshold((scale * scale * scale).getReal() *
                                                hknpBreakableConstraintData_getBreakingThreshold(breakable));
                constraint = breakable->getWrappedConstraintData();
                more = true;
                break;
            }
            case hkpConstraintData::LIMITED_HINGE: {
                hkpLimitedHingeConstraintData *joint =
                    static_cast<hkpLimitedHingeConstraintData *>(constraint);
                joint->getAtoms().m_transforms.getTransformA().getTranslation().mul(scale);
                joint->getAtoms().m_transforms.getTransformB().getTranslation().mul(scale);
                break;
            }
            case hkpConstraintData::RAGDOLL: {
                hkpRagdollConstraintData *joint = static_cast<hkpRagdollConstraintData *>(constraint);
                joint->getAtoms().m_transforms.getTransformA().getTranslation().mul(scale);
                joint->getAtoms().m_transforms.getTransformB().getTranslation().mul(scale);
                break;
            }
            case hkpConstraintData::FIXED: {
                hkpFixedConstraintData *joint = static_cast<hkpFixedConstraintData *>(constraint);
                joint->getAtoms().m_transforms.getTransformA().getTranslation().mul(scale);
                joint->getAtoms().m_transforms.getTransformB().getTranslation().mul(scale);
                break;
            }
            }
        }
    }
}
