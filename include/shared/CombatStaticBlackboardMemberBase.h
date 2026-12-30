#pragma once
#include "f4_common.h"

// One member of a combat behavior's static blackboard: knows how to manage the member stored at uiOffset.
class CombatStaticBlackboardMemberBase
{
public:
    virtual ~CombatStaticBlackboardMemberBase();
    virtual void Construct(void* pMember) const = 0;
    virtual void Copy(void* pMember, const void* pSource) const = 0;
    virtual void Save(const void* pMember) const = 0;
    virtual void Destruct(void* pMember) const = 0;

    void* pName;
    unsigned int uiOffset;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetOffset(unsigned int);
};
