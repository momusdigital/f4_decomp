#include "hkbContext.h"
#include "hkbGeneratorOutput.h"

template <class T> class hkFixedArray {
  protected:
    hkPadSpu<T *> m_data;
    hkPadSpu<int> m_size;

  public:
    T *begin() { return m_data; }
};
template <class T> class hkLocalBuffer : public hkFixedArray<T> {
  public:
    explicit hkLocalBuffer(int count) {
        this->m_data = hkAllocateStack<T>(count);
        this->m_size = count;
    }
    ~hkLocalBuffer() { hkDeallocateStack(this->m_data.val(), this->m_size.val()); }
};

namespace hkbInternal {
struct lua_State;
}
struct hkaSkeleton : hkReferencedObject {
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<class hkaBone> m_bones;
};
class hkbRagdollInterface : public hkReferencedObject {
  public:
    virtual bool isInWorld() const = 0;
    virtual hkbRagdollInterface *clone() const = 0;
    virtual void scaleBy(float scale) = 0;
    virtual void *getRigidBodyOfBone(int index) const = 0;
    virtual void *getConstraintOfBone(int index) const = 0;
    virtual void updateConstraints() = 0;
    virtual const hkaSkeleton *getSkeleton() const = 0;
    virtual void setSkeleton(hkaSkeleton *) = 0;
    virtual void getPoseWorldSpace(hkQsTransformf *) const = 0;
    __forceinline void getPoseModelSpace(hkQsTransformf *pose, const hkQsTransformf &worldFromModel) const {
        getPoseWorldSpace(pose);
        const int numBones = getNumBones();

        hkQsTransformf modelFromWorld;
        modelFromWorld.setInverse(worldFromModel);
        for (int i = 0; i < numBones; ++i) {
            const hkQsTransformf &worldPose = pose[i];
            pose[i].setMul(modelFromWorld, worldPose);
        }
    }
    hkInt16 getNumBones() const { return static_cast<hkInt16>(getSkeleton()->m_bones.getSize()); }
};
struct hkbGeneratorOutput::Tracks {
    char masterHeader[0x10];
    struct TrackHeader {
        short capacity, numData, m_dataOffset;
    } m_trackHeaders[1];

    const hkQsTransformf &worldFromModel() const {
        return *reinterpret_cast<const hkQsTransformf *>(reinterpret_cast<const char *>(this) +
                                                         m_trackHeaders[0].m_dataOffset);
    }
};
class hkbCharacter {
  public:
    char characterData[0x30];
    hkbGeneratorOutput *m_generatorOutput;
    char driverData[0x10];
    hkbRagdollInterface *m_ragdollInterface;
};
extern void hkbLuaBase_checkNumArgs(hkbInternal::lua_State *, int, const char *);
// The returned options pointer is passed as a context.
extern const hkbContext *hkbLuaBase_getOptions(hkbInternal::lua_State *);
// The returned object's first field is the character passed to the pose calculation.
extern const hkbContext *hkbLuaBase_accessContext(hkbInternal::lua_State *, const hkbContext *);
extern int hkbLuaBase_hklua_error(hkbInternal::lua_State *, bool, const char *, ...);
extern int hkbInternal_lua_tointeger(hkbInternal::lua_State *, int);
extern hkbPhysicsInterface *hkbContext_getPhysicsInterface(const hkbContext *);
extern float hkbRagdollUtils_computeRagdollCenterOfMassFromModelPose(hkbPhysicsInterface *, const hkbRagdollInterface *, const hkQsTransformf *,
                           const hkQsTransformf &, hkVector4f &);
extern void hkbRagdollUtils_computeRagdollBalancedCom(hkbPhysicsInterface *, const hkbRagdollInterface *, const hkQsTransformf *,
                          const hkQsTransformf &, int, int, float, hkVector4f &);
extern hkVector4f &hkbLuaBase_hkVector4_push(hkbInternal::lua_State *, const hkVector4f &);
extern const hkVector4f xmm_0000000000000000000000003c75c28f;
extern const char str_Character_must_have_a_ragdollInterface_c[];
class hkbLuaUser {
    static int hklua_hkbGetRagdollBalanceErrorModelSpace(hkbInternal::lua_State *L);
};

// src: PC_PDB_2019 0x141a7ebd0
int hkbLuaUser::hklua_hkbGetRagdollBalanceErrorModelSpace(hkbInternal::lua_State *L) {
    hkbLuaBase_checkNumArgs(L, 3, "getRagdollBalanceErrorModelSpace");
    const hkbContext *options = hkbLuaBase_getOptions(L);
    const hkbContext *context = hkbLuaBase_accessContext(L, options);
    hkbRagdollInterface *ragdoll = context->m_character->m_ragdollInterface;
    hkbGeneratorOutput *output = context->m_character->m_generatorOutput;
    hkbLuaBase_hklua_error(L, ragdoll != 0, str_Character_must_have_a_ragdollInterface_c);
    int leftFoot = hkbInternal_lua_tointeger(L, 1);
    int rightFoot = hkbInternal_lua_tointeger(L, 2);
    int upAxis = hkbInternal_lua_tointeger(L, 3);
    hkLocalBuffer<hkQsTransformf> pose(ragdoll->getNumBones());
    hkQsTransformf *bones = pose.begin();
    ragdoll->getPoseModelSpace(bones, output->m_tracks->worldFromModel());
    hkVector4f desiredCenterOfMassWorldSpace, centerOfMassWorldSpace;
    hkbRagdollUtils_computeRagdollCenterOfMassFromModelPose(hkbContext_getPhysicsInterface(context), ragdoll, bones, output->m_tracks->worldFromModel(), centerOfMassWorldSpace);
    hkbRagdollUtils_computeRagdollBalancedCom(hkbContext_getPhysicsInterface(context), ragdoll, bones, output->m_tracks->worldFromModel(), leftFoot,
                  rightFoot, 0.5f, desiredCenterOfMassWorldSpace);
    hkVector4f biasMS, biasWS;
    biasMS = xmm_0000000000000000000000003c75c28f;
    biasWS.setRotatedDir(output->m_tracks->worldFromModel().m_rotation, biasMS);
    desiredCenterOfMassWorldSpace.add(biasWS);
    hkVector4f centerOfMass2D = centerOfMassWorldSpace;
    hkVector4f desiredCenterOfMass2D = desiredCenterOfMassWorldSpace;
    centerOfMass2D(upAxis) = 0.0f;
    desiredCenterOfMass2D(upAxis) = 0.0f;
    hkVector4f errWS, balanceErrMS;
    errWS.setSub(centerOfMass2D, desiredCenterOfMass2D);
    balanceErrMS.setRotatedInverseDir(output->m_tracks->worldFromModel().m_rotation, errWS);
    hkbLuaBase_hkVector4_push(L, balanceErrMS);
    return 1;
}
