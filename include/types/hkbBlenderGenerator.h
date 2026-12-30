// hkbBlenderGenerator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkbGenerator.h"

class hkClass;
class hkReferencedObject;
class hkStringPtr;
class hkbBindableCollector;
class hkbBlenderGeneratorChild;
class hkbCharacter;
class hkbContext;
class hkbGenerator;
class hkbGeneratorOutput;

class hkbBlenderGenerator : public hkbGenerator
{
public:
    virtual ~hkbBlenderGenerator();
    static const hkClass &staticClass();
    virtual void collectBindables(hkbBindableCollector &);
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual void deactivate(const hkbContext &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    virtual void updateSync(const hkbContext &);
    virtual void startEcho(float);
    hkbGenerator *getGenerator(int) const;
    void setGenerator(int, hkbGenerator *);
    void setBoneWeight(int, int, float);
    virtual hkReferencedObject *createInternalState();
    virtual void setInternalState(const hkReferencedObject &);
    hkbBlenderGeneratorChild *getChild(int) const;
    bool updateChildrenActiveFlags();
    void computeEndInterval();

    float m_referencePoseWeightThreshold;   // 0x88
    float m_blendParameter;   // 0x8c
    float m_minCyclicBlendParameter;   // 0x90
    float m_maxCyclicBlendParameter;   // 0x94
    short m_indexOfSyncMasterChild;   // 0x98
    short m_flags;   // 0x9a
    hkBool m_subtractLastChild;   // 0x9c
    __declspec(align(8)) uint8_t m_children[0x10];   // hkArray<hkbBlenderGeneratorChild *,hkContainerHeapAllocator>, 0xa0
    __declspec(align(8)) uint8_t m_childrenInternalStates[0x10];   // hkArray<hkbBlenderGenerator::ChildInternalState,hkContainerHeapAllocator>, 0xb0
    __declspec(align(8)) uint8_t m_sortedChildren[0x10];   // hkArray<short,hkContainerHeapAllocator>, 0xc0
    float m_endIntervalWeight;   // 0xd0
    int m_numActiveChildren;   // 0xd4
    short m_beginIntervalIndex;   // 0xd8
    short m_endIntervalIndex;   // 0xda
    hkBool m_initSync;   // 0xdc
    hkBool m_doSubtractiveBlend;   // 0xdd
};   // 0xe0
