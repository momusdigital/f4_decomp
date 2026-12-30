// hkbVariableBindingSet: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"

class hkbBehaviorGraph;
class hkbBindable;
struct hkbSyncVariableSetup;

class hkbVariableBindingSet : public hkReferencedObject
{
public:
    virtual ~hkbVariableBindingSet();
    void copyVariablesToMembers(hkbSyncVariableSetup &, bool, hkbBindable *, hkbBehaviorGraph *);
    void copyVariableToEnable(hkbSyncVariableSetup &, hkbBindable *, hkbBehaviorGraph *);
    void addBinding(const char *, int, int, int);
    void removeBinding(const char *, int, int, int);
    void removeBinding(int);
    void removeBindingsByType(int);
    int numBindings();
    int getIndexOfBindingToEnable();
    unsigned int hasOutputBinding();
    void initMemberOffsets(hkbBindable *);

    __declspec(align(8)) uint8_t m_bindings[0x10];   // hkArray<hkbVariableBindingSet::Binding,hkContainerHeapAllocator>, 0x10
    int m_indexOfBindingToEnable;   // 0x20
    hkBool m_hasOutputBinding;   // 0x24
    hkBool m_initializedOffsets;   // 0x25

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void removeAllBindings();
    void *findBindingByMemberPath(const char *) const;
};   // 0x28
