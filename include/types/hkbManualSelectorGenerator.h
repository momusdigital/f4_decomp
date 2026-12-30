// hkbManualSelectorGenerator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkbGenerator.h"

class hkReferencedObject;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbGenerator;
class hkbTransitionEffect;

class hkbManualSelectorGenerator : public hkbGenerator
{
public:
    virtual ~hkbManualSelectorGenerator();
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual int getMaxNumChildren(int);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual void getInternalStateUser(const hkbBehaviorGraph &, hkReferencedObject &) const;
    virtual void updateSync(const hkbContext &);
    void setGenerator(int, hkbGenerator *);
    short getSelectedGeneratorIndex(const hkbContext &);
    virtual hkReferencedObject *createInternalState();
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);

    __declspec(align(8)) uint8_t m_generators[0x10];   // hkArray<hkbGenerator *,hkContainerHeapAllocator>, 0x88
    short m_selectedGeneratorIndex;   // 0x98
    __declspec(align(8)) uint8_t m_indexSelector[0x8];   // hkRefPtr<hkbCustomIdSelector>, 0xa0
    hkBool m_selectedIndexCanChangeAfterActivate;   // 0xa8
    hkbTransitionEffect *m_generatorChangedTransitionEffect;   // 0xb0
    short m_currentGeneratorIndex;   // 0xb8
    short m_generatorIndexAtActivate;   // 0xba
    __declspec(align(8)) uint8_t m_activeTransitions[0x10];   // hkArray<hkbStateMachine::ActiveTransitionInfo,hkContainerHeapAllocator>, 0xc0
};   // 0xd0
