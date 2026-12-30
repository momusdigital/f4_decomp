// hkbBindable: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"

class hkClass;
class hkbBehaviorGraph;
class hkbBindableCollector;
struct hkbSyncVariableSetup;
class hkbVariableBindingSet;

class hkbBindable : public hkReferencedObject
{
public:
    virtual ~hkbBindable();
    virtual void collectBindables(hkbBindableCollector &);
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup &, hkbBehaviorGraph &, bool);
    virtual void copyVariableToEnable(hkbSyncVariableSetup &, hkbBehaviorGraph &);
    static const hkClass &staticClass();
    void setVariableBindings(hkbVariableBindingSet *);
    static unsigned int copyVariablesToMembersInternal(hkbBindable *, hkbSyncVariableSetup &, hkbVariableBindingSet &, hkbBehaviorGraph &, bool);
    void cacheBindables();

    __declspec(align(8)) uint8_t m_variableBindingSet[0x8];   // hkRefPtr<hkbVariableBindingSet>, 0x10
    __declspec(align(8)) uint8_t m_cachedBindables[0x10];   // hkArray<hkbBindable *,hkContainerHeapAllocator>, 0x18
    hkBool m_areBindablesCached;   // 0x28
    hkBool m_hasEnableChanged;   // 0x29

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void copyVariableToEnableInternal(hkbBindable *, hkbSyncVariableSetup &, hkbVariableBindingSet &, hkbBehaviorGraph &);
};   // 0x30
