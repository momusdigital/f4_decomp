// Functions of Havok/behavior/behavior/modifier/eventdriven/hkbEventDrivenModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141ed39f0  Havok/behavior/behavior/modifier/eventdriven/hkbEventDrivenModifier.cpp:87
struct hkbContext;
struct hkbGeneratorSyncInfo;
struct hkbCharacter;
struct hkbBehaviorGraph;
struct hkbNode;
struct hkbModifier;

struct hkbModifier
{
    uint8_t pad0[0x50];
    char m_enable;
};

struct hkbCharacter
{
    uint8_t pad0[0x80];
    hkbBehaviorGraph* m_behaviorGraph;
};

struct hkbContext
{
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;

    hkbBehaviorGraph* getBehaviorGraph() const
    {
        return m_rootBehavior != nullptr ? m_rootBehavior : m_character->m_behaviorGraph;
    }

    hkbCharacter* getCharacter() const
    {
        return m_character;
    }
};

struct hkbBehaviorGraph
{
    uint8_t pad0[0x1ae];
    char m_checkNodeValidity;
};

struct hkbNode
{
    virtual void tag00() = 0;
    virtual void tag01() = 0;
    virtual void tag02() = 0;
    virtual void tag03() = 0;
    virtual void tag04() = 0;
    virtual void tag05() = 0;
    virtual void tag06() = 0;
    virtual void tag07() = 0;
    virtual void tag08() = 0;
    virtual void tag09() = 0;
    virtual void tag10() = 0;
    virtual void tag11() = 0;
    virtual void tag12() = 0;
    virtual bool isValid(hkbCharacter* character, hkStringPtr& errorString) = 0;
    virtual void tag14() = 0;
    virtual void tag15() = 0;
    virtual void tag16() = 0;
    virtual void tag17() = 0;
    virtual void tag18() = 0;
    virtual void tag19() = 0;
    virtual void tag20() = 0;
    virtual void tag21() = 0;
    virtual void tag22() = 0;
    virtual void tag23() = 0;
    virtual void tag24() = 0;
    virtual void modifySyncInfo(const hkbContext& context, hkbGeneratorSyncInfo& syncInfo) = 0;
};

struct hkbEventDrivenModifier
{
    uint8_t pad0[0x50];
    hkbModifier* m_modifier;
    uint8_t pad60[9];
    char m_isActive;

    virtual void modifySyncInfo(const hkbContext& context, hkbGeneratorSyncInfo& syncInfo);
};

hkbNode* hkbBehaviorGraph_getNodeClone(hkbBehaviorGraph* graph, hkbModifier* modifier);

// src: PC_PDB_2019 0x141ed39f0
void hkbEventDrivenModifier::modifySyncInfo(const hkbContext& context, hkbGeneratorSyncInfo& syncInfo)
{
    if (m_isActive == 0)
        return;

    if (m_modifier->m_enable == 0)
        return;

    hkbNode* node = hkbBehaviorGraph_getNodeClone(context.getBehaviorGraph(), m_modifier);
    hkStringPtr errorString;

    if (context.getBehaviorGraph()->m_checkNodeValidity == 0 || node->isValid(context.getCharacter(), errorString))
        node->modifySyncInfo(context, syncInfo);
}
