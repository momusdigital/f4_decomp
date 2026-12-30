// hkbJigglerModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkbModifier.h"

class hkQsTransformf;
class hkQuaternionf;
class hkReferencedObject;
class hkStringPtr;
class hkVector4f;
class hkaPose;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbGeneratorOutput;
class hkbJigglerGroup;
class hkbNode;

class hkbJigglerModifier : public hkbModifier
{
public:
    virtual ~hkbJigglerModifier();
    virtual void activate(const hkbContext &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode *cloneNode(hkbBehaviorGraph &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    virtual void predictiveModify(const hkbContext &, hkbGeneratorOutput &, float);
    void addJigglerGroup(hkbJigglerGroup *);
    virtual hkReferencedObject *createInternalState();
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);
    void initialize(const hkaPose &, const hkbGeneratorOutput &);
    void jiggleBone(const hkVector4f &, const hkbJigglerGroup &, hkVector4f &, hkVector4f &);
    void preserveBoneLength(const float, const hkVector4f &, const hkbJigglerGroup &, hkVector4f &);
    void computeJiggleBoneTransform(const hkQsTransformf &, const hkbJigglerGroup &, const hkQuaternionf &, const hkQsTransformf *, const hkQsTransformf *, hkQsTransformf &);
    void computeJiggleBoneTransformIgnoreSiblings(const hkQsTransformf &, const hkbJigglerGroup &, const hkQuaternionf &, const bool, hkQsTransformf &, bool &);
    void computeJiggleBoneOrientation(const hkQsTransformf &, const hkQsTransformf &, const hkQsTransformf &, const hkQsTransformf &, hkQuaternionf &);
    void computeRotation(const hkVector4f &, const hkVector4f &, const hkVector4f &, hkQuaternionf &);
    void rotateModelFromBone(const hkQuaternionf &, const hkQsTransformf &, hkQsTransformf &);

    __declspec(align(8)) uint8_t m_jigglerGroups[0x10];   // hkArray<hkbJigglerGroup *,hkContainerHeapAllocator>, 0x58
    uint8_t m_jiggleCoordinates[0x1];   // hkEnum<enum hkbJigglerModifier::JiggleCoordinates,signed char>, 0x68
    __declspec(align(8)) uint8_t m_currentVelocitiesWS[0x10];   // hkArray<hkVector4f,hkContainerHeapAllocator>, 0x70
    __declspec(align(8)) uint8_t m_currentPositions[0x10];   // hkArray<hkVector4f,hkContainerHeapAllocator>, 0x80
    float m_timeStep;   // 0x90
    hkBool m_initNextModify;   // 0x94
};   // 0x98
