// hclClothInstance: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hclBuffer;
class hclClothData;
class hclOperatorExecutionData;
class hclTransformSet;
class hclWorld;
class hkAabb;
class hkBool;

class hclAction;
class hclClothInstance : public hkReferencedObject
{
public:
    // src: PC_PDB_2019
    enum AabbType
    {
        PARTICLES_AABB,
        COLLISION_PARTICLES_AABB,
        LANDSCAPE_COLLISION_PARTICLES_AABB,
    };

    virtual ~hclClothInstance();
    void setCurrentState(unsigned int);
    void setBuffer(unsigned int, hclBuffer *);
    void setTransformSet(unsigned int, hclTransformSet *);
    hkBool getAabb(hkAabb &, int) const;
    hkBool _checkInstanceValidity() const;
    void _preExecuteCloth(hclOperatorExecutionData &);
    void _postExecuteCloth(hclOperatorExecutionData &);
    void *_prepareTempBuffers(const hclWorld *, void *) const;

    const hclClothData *m_clothData;   // 0x10
    unsigned int m_currentState;   // 0x18
    float m_stateTiming;   // 0x1c
    __declspec(align(8)) uint8_t m_simClothInstances[0x10];   // hkArray<hclSimClothInstance *,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_buffers[0x10];   // hkArray<hclBuffer *,hkContainerHeapAllocator>, 0x30
    __declspec(align(8)) uint8_t m_transformSets[0x10];   // hkArray<hclTransformSet *,hkContainerHeapAllocator>, 0x40
    __declspec(align(8)) uint8_t m_actions[0x10];   // hkArray<hclAction const *,hkContainerHeapAllocator>, 0x50

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int getCurrentState() const;
    void addAction(const hclAction *);
};   // 0x60
