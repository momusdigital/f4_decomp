// Functions of Havok/behavior/behavior/modifier/hkbModifierUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <intrin.h>
#include "hkbContext.h"

// @f4 0x1418e1030  Havok/behavior/behavior/modifier/hkbModifierUtils.cpp:208
class hkbNodeInfo {
public:
    char pad00[0x3c];
    signed char m_flags;         // 0x3c
    bool isActive() const { return ((unsigned)m_flags >> 6) & 1; }
};


class hkbNode {
public:
    virtual void v00(); virtual void v01(); virtual void getClassType(); virtual void deleteThisReferencedObject(); virtual void collectBindables();
    virtual void copyVariablesToMembers(); virtual void copyVariableToEnable();
    virtual void unrefNodeA(const hkbContext& context);      // 0x38
    virtual void update(); virtual void handleEvent();
    virtual void unrefNodeB(const hkbContext& context);      // 0x50
    char pad08[0x40];
    hkbNodeInfo* m_nodeInfo;     // 0x48
};

class hkbModifier : public hkbNode {
};

class hkbModifierUtils {
public:
    static bool disableModifier(const hkbContext& context, hkbModifier& modifier);
};

// src: PC_PDB_2019 0x1418e1030
bool hkbModifierUtils::disableModifier(const hkbContext& context, hkbModifier& modifier)
{
    hkbNodeInfo* info = modifier.m_nodeInfo;
    if (info->isActive()) {
        modifier.unrefNodeB(context);
        modifier.unrefNodeA(context);
        info->m_flags &= ~0x40;
        return true;
    }
    return false;
}
