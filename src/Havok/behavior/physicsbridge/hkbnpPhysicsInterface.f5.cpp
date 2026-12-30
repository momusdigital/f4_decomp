// Functions of Havok/behavior/physicsbridge/hkbnpPhysicsInterface in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"
#include "shared/hkbnpRefCountedId.h"
#include "types/hkLocalFrame.h"
#include "types/hkbRagdollInterface.h"

// @f4 0x1418d67f0  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:1016
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkbnpPhysicsInterface_setRigidBodyTypeImpl {
// src: PC_PDB_2019 0x1418d67f0
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS

extern hkError* hkSingleton_hkError_s_instance;
extern const float real_3f800000;
// Q14: hkDisableError with the error singleton named by its data address (the shared map does not bind hkSingleton<hkError>::s_instance)
class hkbnpDisableError {
public:
    hkbnpDisableError(int id) {
        hkError& error=*hkSingleton_hkError_s_instance;
        m_id=id;
        m_wasEnabled=error.isEnabled(id);
        error.setEnabled(id,false);
    }
    ~hkbnpDisableError() {
        hkError& error=*hkSingleton_hkError_s_instance;
        error.setEnabled(m_id,m_wasEnabled);
    }
    int m_id;
    hkBool m_wasEnabled;
};
struct hknpBodyCinfo {
    const hknpShape* m_shape;
    hknpBodyId m_reservedBodyId;
    hknpMotionId m_motionId;
    hkUint8 m_qualityId;
    hkUint16 m_materialId;
    unsigned m_collisionFilterInfo, m_flags;
    float m_collisionLookAheadDistance;
    hkStringPtr m_name;
    hkUint64 m_userData;
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    hkUint8 m_spuFlags;
    hkRefPtr<hkLocalFrame> m_localFrame;
    hknpBodyCinfo();
    inline ~hknpBodyCinfo() {}
};
struct hknpMotionCinfo {
    hknpMotionPropertiesId m_motionPropertiesId;
    hkBool m_enableDeactivation;
    float m_inverseMass, m_massFactor;
    float m_maxLinearAccelerationDistancePerStep, m_maxRotationToPreventTunneling;
    hkVector4f m_inverseInertiaLocal, m_centerOfMassWorld;
    hkQuaternionf m_orientation;
    hkVector4f m_linearVelocity, m_angularVelocity;
    hknpMotionCinfo();
    void initializeWithMass(const hknpBodyCinfo*,int,float);
    void initializeWithDensity(const hknpBodyCinfo*,int,float);
    void initializeAsKeyFramed(const hknpBodyCinfo*,int);
};
struct hknpBody {
    hkTransformf m_transform;
    unsigned m_flags,m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkUint8 m_aabb[16];
    hknpBodyId m_id,m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    hkUint32 unk6c; hkUint64 unk70; hkUint64 unk78; hkUint64 unk80; hkUint64 unk88;
};
namespace {
    struct hkbnpStoredMotionInfo {
        char m_motionType;
        hkHalf m_inverseInertia[4];
        hknpMotionPropertiesId m_motionPropId;
    };
}
struct hkBitField {
    hkArray<unsigned> m_words;
    int m_numBits;
    inline bool get(int i) const { return (m_words[i>>5]>>(i&31))&1; }
};
class hknpBodyManager {
public:
    struct PropertyBuffer {
        int m_bufferSize,m_propertySize;
        hkBitField m_occupancy;
        void* m_properties;
    };
    hkUint64 unk00; hkUint64 unk08;
    hkArray<hknpBody> m_bodies;
    hkUint64 unk20; hkUint64 unk28; hkUint64 unk30; hkUint64 unk38; hkUint64 unk40;
    hkMap<hkUint16,PropertyBuffer*> m_propertyMap;
    hkUint64 unk58; hkUint64 unk60; hkUint64 unk68; hkUint64 unk70; hkUint64 unk78; hkUint64 unk80; hkUint64 unk88; hkUint64 unk90; hkUint64 unk98; hkUint64 unka0; hkUint64 unka8; hkUint64 unkb0; hkUint64 unkb8; hkUint64 unkc0;
    template<typename T> void setProperty(hknpBodyId,hkUint16,const T&);
    void clearProperty(hknpBodyId,hkUint16);
    template<typename T> inline const T* getProperty(hknpBodyId id,hkUint16 key) const {
        const PropertyBuffer* buffer=m_propertyMap.getWithDefault(key,0);
        const unsigned i=id.value();
        if (buffer && unsigned(buffer->m_occupancy.m_numBits)>i && buffer->m_occupancy.get(int(i)))
            return static_cast<const T*>(buffer->m_properties)+i;
        return 0;
    }
};
struct hknpMotionManager {
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion> m_motions;
    hkUint64 unk18; hkUint64 unk20; hkUint64 unk28; hkUint64 unk30; hkUint64 unk38; hkUint64 unk40;
};
class hknpThreadSafetyCheck {
public:
    hkUint64 unk00; hkUint64 unk08; hkUint64 unk10; hkUint64 unk18; hkUint64 unk20; hkUint64 unk28; hkUint64 unk30;
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
};
class hknpWorld : public hkReferencedObject {
public:
    struct ReadScope {
        hknpThreadSafetyCheck& m_check;
        __forceinline ReadScope(hknpThreadSafetyCheck& c) : m_check(c) { m_check.acquireReadAccess(); }
        __forceinline ~ReadScope() { m_check.releaseReadAccess(); }
    };
    struct WriteScope {
        hknpThreadSafetyCheck& m_check;
        __forceinline WriteScope(hknpThreadSafetyCheck& c) : m_check(c) { m_check.acquireWriteAccess(); }
        __forceinline ~WriteScope() { m_check.releaseWriteAccess(); }
    };
    enum RebuildCachesMode { REBUILD=0 };
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    hkUint64 unk120; hkUint64 unk128; hkUint64 unk130; hkUint64 unk138; hkUint64 unk140; hkUint64 unk148; hkUint64 unk150; hkUint64 unk158; hkUint64 unk160; hkUint64 unk168; hkUint64 unk170; hkUint64 unk178; hkUint64 unk180; hkUint64 unk188; hkUint64 unk190; hkUint64 unk198; hkUint64 unk1a0; hkUint64 unk1a8; hkUint64 unk1b0; hkUint64 unk1b8; hkUint64 unk1c0; hkUint64 unk1c8; hkUint64 unk1d0; hkUint64 unk1d8; hkUint64 unk1e0; hkUint64 unk1e8; hkUint64 unk1f0; hkUint64 unk1f8; hkUint64 unk200; hkUint64 unk208; hkUint64 unk210; hkUint64 unk218; hkUint64 unk220; hkUint64 unk228; hkUint64 unk230; hkUint64 unk238; hkUint64 unk240; hkUint64 unk248; hkUint64 unk250; hkUint64 unk258; hkUint64 unk260; hkUint64 unk268; hkUint64 unk270; hkUint64 unk278; hkUint64 unk280; hkUint64 unk288; hkUint64 unk290; hkUint64 unk298; hkUint64 unk2a0; hkUint64 unk2a8; hkUint64 unk2b0; hkUint64 unk2b8; hkUint64 unk2c0; hkUint64 unk2c8; hkUint64 unk2d0; hkUint64 unk2d8; hkUint64 unk2e0; hkUint64 unk2e8; hkUint64 unk2f0; hkUint64 unk2f8; hkUint64 unk300; hkUint64 unk308; hkUint64 unk310; hkUint64 unk318; hkUint64 unk320; hkUint64 unk328; hkUint64 unk330; hkUint64 unk338; hkUint64 unk340; hkUint64 unk348; hkUint64 unk350; hkUint64 unk358; hkUint64 unk360; hkUint64 unk368; hkUint64 unk370; hkUint64 unk378; hkUint64 unk380; hkUint64 unk388; hkUint64 unk390; hkUint64 unk398; hkUint64 unk3a0; hkUint64 unk3a8; hkUint64 unk3b0; hkUint64 unk3b8; hkUint64 unk3c0; hkUint64 unk3c8; hkUint64 unk3d0; hkUint64 unk3d8; hkUint64 unk3e0; hkUint64 unk3e8; hkUint64 unk3f0; hkUint64 unk3f8; hkUint64 unk400; hkUint64 unk408; hkUint64 unk410; hkUint64 unk418; hkUint64 unk420; hkUint64 unk428; hkUint64 unk430; hkUint64 unk438; hkUint64 unk440; hkUint64 unk448; hkUint64 unk450; hkUint64 unk458; hkUint64 unk460; hkUint64 unk468; hkUint64 unk470; hkUint64 unk478; hkUint64 unk480; hkUint64 unk488; hkUint64 unk490; hkUint64 unk498; hkUint64 unk4a0; hkUint64 unk4a8; hkUint64 unk4b0; hkUint64 unk4b8; hkUint64 unk4c0; hkUint64 unk4c8; hkUint64 unk4d0; hkUint64 unk4d8; hkUint64 unk4e0; hkUint64 unk4e8; hkUint64 unk4f0; hkUint64 unk4f8; hkUint64 unk500; hkUint64 unk508; hkUint64 unk510; hkUint64 unk518; hkUint64 unk520; hkUint64 unk528; hkUint64 unk530; hkUint64 unk538; hkUint64 unk540; hkUint64 unk548; hkUint64 unk550; hkUint64 unk558; hkUint64 unk560; hkUint64 unk568; hkUint64 unk570; hkUint64 unk578; hkUint64 unk580; hkUint64 unk588; hkUint64 unk590; hkUint64 unk598; hkUint64 unk5a0; hkUint64 unk5a8; hkUint64 unk5b0; hkUint64 unk5b8; hkUint64 unk5c0; hkUint64 unk5c8; hkUint64 unk5d0; hkUint64 unk5d8; hkUint64 unk5e0; hkUint64 unk5e8; hkUint64 unk5f0; hkUint64 unk5f8; hkUint64 unk600; hkUint64 unk608; hkUint64 unk610; hkUint64 unk618; hkUint64 unk620; hkUint64 unk628; hkUint64 unk630; hkUint64 unk638; hkUint64 unk640; hkUint64 unk648; hkUint64 unk650; hkUint64 unk658; hkUint64 unk660; hkUint64 unk668; hkUint64 unk670; hkUint64 unk678; hkUint64 unk680; hkUint64 unk688;
    hknpThreadSafetyCheck m_threadSafetyCheck;
    hkUint64 unk6c8;
    void setBodyMotion(hknpBodyId,hknpMotionId,RebuildCachesMode mode=REBUILD);
    void setBodyMass(hknpBodyId,float);
    void rebuildBodyCollisionCaches(hknpBodyId);
    hknpMotionId createMotion(const hknpMotionCinfo&);
    __forceinline int isBodyValid(hknpBodyId id) {
        ReadScope scope(m_threadSafetyCheck);
        const hkArray<hknpBody>& bodies=m_bodyManager.m_bodies;
        int valid=id.value()<unsigned(bodies.getCapacity()) && (bodies[id.value()].m_flags&3);
        return valid;
    }
    __forceinline const hknpBody& getBody(hknpBodyId id) {
        ReadScope scope(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[id.value()];
    }
    template<typename T> __forceinline const T* getBodyProperty(hknpBodyId id,hkUint16 key) {
        ReadScope scope(m_threadSafetyCheck);
        return m_bodyManager.getProperty<T>(id,key);
    }
    template<typename T> __forceinline void setBodyProperty(hknpBodyId id,hkUint16 key,const T& value) {
        WriteScope scope(m_threadSafetyCheck);
        m_bodyManager.setProperty(id,key,value);
    }
    __forceinline void clearBodyProperty(hknpBodyId id,hkUint16 key) {
        WriteScope scope(m_threadSafetyCheck);
        m_bodyManager.clearProperty(id,key);
    }
    __forceinline const hknpMotion& getMotion(hknpMotionId id) {
        ReadScope scope(m_threadSafetyCheck);
        return m_motionManager.m_motions[id.value()];
    }
    __forceinline hknpMotion& accessMotion(hknpMotionId id) {
        WriteScope scope(m_threadSafetyCheck);
        m_threadSafetyCheck.acquireReadAccess();
        m_threadSafetyCheck.releaseReadAccess();
        return m_motionManager.m_motions[id.value()];
    }
};
class hkbRigidBodySetup {
public:
    enum Type { KEYFRAMED, DYNAMIC, FIXED };
};
class hkbnpRagdollInterface : public hkbRagdollInterface {
public:
    hkUint64 unk10; hkUint64 unk18; hkUint64 unk20; hkUint64 unk28; hkUint64 unk30; hkUint64 unk38; hkUint64 unk40; hkUint64 unk48; hkUint64 unk50; hkUint64 unk58;
    float getOriginalMassOfBody(hknpBodyId) const;
};
// Q14: stand-in for the bridge interface; only the vtable slots, the world pointer and the two type methods are used
class hkbnpPhysicsInterface {
public:
    virtual void virtualSlot00();
    virtual void virtualSlot01();
    virtual void virtualSlot02();
    virtual void virtualSlot03();
    virtual void virtualSlot04();
    virtual void virtualSlot05();
    virtual void virtualSlot06();
    virtual void virtualSlot07();
    virtual void virtualSlot08();
    virtual void virtualSlot09();
    virtual void virtualSlot10();
    virtual void virtualSlot11();
    virtual void virtualSlot12();
    virtual void virtualSlot13();
    virtual void virtualSlot14();
    virtual void virtualSlot15();
    virtual void virtualSlot16();
    virtual void virtualSlot17();
    virtual void virtualSlot18();
    virtual void virtualSlot19();
    virtual void virtualSlot20();
protected:
    virtual hkbRigidBodySetup::Type getRigidBodyTypeImpl(hkReferencedObject* handle) const;
    virtual void setRigidBodyTypeImpl(hkReferencedObject* handle,hkbRigidBodySetup::Type type,hkbRagdollInterface* ragdollInterface) const;
    hkUint64 m_memSizeAndRefCount;
    hkUint64 m_unk10;
    hkRefPtr<hknpWorld> m_world;
};
static_assert(sizeof(hknpBodyCinfo)==96 && sizeof(hknpMotionCinfo)==112,"construction");
static_assert(sizeof(hknpBody)==144 && sizeof(hknpMotion)==128,"physics");
static_assert(sizeof(hknpBodyManager::PropertyBuffer)==40 && sizeof(hkbnpStoredMotionInfo)==12,"properties");
static_assert(sizeof(hknpWorld)==1744 && sizeof(hkbnpPhysicsInterface)>=32,"world");

void hkbnpPhysicsInterface::setRigidBodyTypeImpl(hkReferencedObject* handle,hkbRigidBodySetup::Type type,hkbRagdollInterface* ragdollInterface) const
{
    if (!m_world) return;
    const hknpBodyId id=static_cast<hkbnpRefCountedId<hknpBodyId>*>(handle)->m_id;
    if (!id.isValid() || !m_world->isBodyValid(id)) return;

    hkbnpDisableError disableWarning(0x972a1f28);
    const hknpBody& body=m_world->getBody(id);
    const hkUint16 key=0x1402;
    const hkbnpStoredMotionInfo* stored=m_world->getBodyProperty<hkbnpStoredMotionInfo>(id,key);
    if (stored && stored->m_motionType==type) {
        if (stored->m_motionType!=hkbRigidBodySetup::FIXED) {
            hknpMotion& motion=m_world->accessMotion(body.m_motionId);
            const hkHalf& inverseMass=stored->m_inverseInertia[3];
            m_world->setBodyMass(id,inverseMass.getFloat32()!=0.0f?real_3f800000/inverseMass.getFloat32():0.0f);
            hkString::memCpy4(motion.m_inverseInertia,stored->m_inverseInertia,2);
            motion.m_motionPropertiesId=stored->m_motionPropId;
        } else {
            m_world->setBodyMotion(id,hknpMotionId(0));
        }
        m_world->clearBodyProperty(id,key);
    } else {
        const hkbRigidBodySetup::Type oldType=getRigidBodyTypeImpl(handle);
        if (!stored) {
            hkbnpStoredMotionInfo motionInfo;
            motionInfo.m_motionType=char(oldType);
            if (oldType!=hkbRigidBodySetup::FIXED) {
                const hknpMotion& motion=m_world->getMotion(body.m_motionId);
                // Q14: the game copies the four halves as one 8-byte move addressed through the field's byte offset within the motion
                { const char* s=(const char*)motion.m_inverseInertia; int n=1; do { *(hkUint64*)((char*)motionInfo.m_inverseInertia-offsetof(hknpMotion,m_inverseInertia)+hkGetByteOffset(&motion,s))=*(const hkUint64*)s; s+=8; } while(--n); }
                motionInfo.m_motionPropId=motion.m_motionPropertiesId;
            }
            m_world->setBodyProperty(id,key,motionInfo);
        }
        if (type==hkbRigidBodySetup::FIXED) {
            m_world->setBodyMotion(id,hknpMotionId(0));
        } else {
            float mass;
            if (type==hkbRigidBodySetup::DYNAMIC)
                mass=ragdollInterface?static_cast<hkbnpRagdollInterface*>(ragdollInterface)->getOriginalMassOfBody(id):real_3f800000;
            else mass=0.0f;
            if (oldType==hkbRigidBodySetup::FIXED) {
                hknpMotionCinfo motionCinfo;
                {
                    hknpBodyCinfo b;
                    b.m_shape=body.m_shape;
                    b.m_position=body.m_transform.getTranslation();
                    b.m_orientation.set(body.m_transform.getRotation());
                    if (mass>0) motionCinfo.initializeWithMass(&b,1,mass);
                    else if (mass<0) motionCinfo.initializeWithDensity(&b,1,-mass);
                    else motionCinfo.initializeAsKeyFramed(&b,1);
                }
                hknpMotionId newMotionId=m_world->createMotion(motionCinfo);
                m_world->setBodyMotion(id,newMotionId);
            } else {
                m_world->setBodyMass(id,mass);
                m_world->rebuildBodyCollisionCaches(id);
            }
        }
    }
}
}   // namespace ns_hkbnpPhysicsInterface_setRigidBodyTypeImpl
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418dab50  Havok/physics/physics/dynamics/motion/hknpMotionCinfo.inl:10
namespace ns_hknpMotionCinfo_initializeFromBody {

class hkLocalFrame : public hkReferencedObject {
};


struct hknpBodyCinfo {
    hknpBodyCinfo();

    const hknpShape* m_shape;                // 0x00
    hkUint32 m_reservedBodyId;               // 0x08
    hkUint32 m_motionId;                     // 0x0c
    hkUint8 m_qualityId;                     // 0x10
    hkUint16 m_materialId;                   // 0x12
    hkUint32 m_collisionFilterInfo;          // 0x14
    hkUint32 m_flags;                        // 0x18
    hkReal m_collisionLookAheadDistance;     // 0x1c
    hkStringPtr m_name;                      // 0x20
    hkUlong m_userData;                      // 0x28
    hkVector4f m_position;                   // 0x30
    hkQuaternionf m_orientation;             // 0x40
    hkUint8 m_spuFlags;                      // 0x50
    hkRefPtr<hkLocalFrame> m_localFrame;     // 0x58
};

struct hknpMotionCinfo {
    void initializeFromBody(const hknpBody& body, hkReal massOrNegativeDensity);
    void initializeWithMass(const hknpBodyCinfo* bodyCinfos, int numBodyCinfos, hkReal mass);
    void initializeWithDensity(const hknpBodyCinfo* bodyCinfos, int numBodyCinfos, hkReal density);
    void initializeAsKeyFramed(const hknpBodyCinfo* bodyCinfos, int numBodyCinfos);

    hkUint16 m_motionPropertiesId;
    hkBool m_enableDeactivation;
};

// src: PC_PDB_2019 0x1418dab50
void hknpMotionCinfo::initializeFromBody(const hknpBody& body, hkReal massOrNegativeDensity)
{
    hknpBodyCinfo cinfo;
    cinfo.m_shape = body.m_shape;
    cinfo.m_position = body.m_transform.getTranslation();
    cinfo.m_orientation.set(body.m_transform.getRotation());

    if (massOrNegativeDensity > 0.0f)
        initializeWithMass(&cinfo, 1, massOrNegativeDensity);
    else if (massOrNegativeDensity < 0.0f)
        initializeWithDensity(&cinfo, 1, -massOrNegativeDensity);
    else
        initializeAsKeyFramed(&cinfo, 1);
}
}   // namespace ns_hknpMotionCinfo_initializeFromBody
