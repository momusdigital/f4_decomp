// BSiStateTaggingStateListener: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbStateListener.h"

class hkClass;
class hkbContext;
class hkbStateListener;
class hkbStateMachine;

class BSiStateTaggingStateListener : public hkbStateListener
{
public:
    virtual ~BSiStateTaggingStateListener();
    static const hkClass &staticClass();
    virtual const hkClass *getClassType() const;
    virtual hkbStateListener *clone();
    virtual void onEnterImplementation(const hkbContext &, hkbStateMachine &);
    virtual void onExitImplementation(const hkbContext &, hkbStateMachine &);

    int m_iStateToSetAs;   // 0x10
    int m_iPriority;   // 0x14
};   // 0x18
