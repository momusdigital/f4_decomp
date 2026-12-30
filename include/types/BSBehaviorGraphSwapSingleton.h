// BSBehaviorGraphSwapSingleton: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTSingletonSDM.h"
#include "shared/IBehaviorGraphSwapSingleton.h"
#include "shared/IBehaviorGraphSymbolSwapSingleton.h"

class BSAnimationGraphManager;
class BSBehaviorGraphSwapGenerator;
class BSSpinLock;
class BShkbAnimationGraph;
struct SubgraphHandle;
struct SubgraphIdentifier;
class hkbAnimationBindingWithTriggers;
class hkbBehaviorGraph;
class hkbContext;
class hkbSymbolIdMap;

class BSBehaviorGraphSwapSingleton : public IBehaviorGraphSwapSingleton, public IBehaviorGraphSymbolSwapSingleton, public BSTSingletonSDM<BSBehaviorGraphSwapSingleton,BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~BSBehaviorGraphSwapSingleton();
    static void InitSDM();
    void UpdateForManager(const BSAnimationGraphManager &);
    bool InitializeGraphSwapData(BShkbAnimationGraph &, BSSpinLock &, const hkbContext &);
    int IsSubGraphLoaded(BShkbAnimationGraph &, const SubgraphHandle &, const int &) const;
    bool ReleaseSubGraph(BShkbAnimationGraph &, const SubgraphHandle &, SubgraphIdentifier &, const bool);
    hkbAnimationBindingWithTriggers *GetClipGeneratorBinding(BShkbAnimationGraph &, unsigned __int64, const char *);
    bool GetSubGraphID(BShkbAnimationGraph &, unsigned __int64, SubgraphIdentifier &);
    bool PerformQueuedGlobalTransitionRelink(BShkbAnimationGraph &);
    int GetInternalEventID(const hkbBehaviorGraph &, hkbBehaviorGraph &, int);
    virtual void OnActivateImpl(const hkbContext &, BSBehaviorGraphSwapGenerator &);
    virtual void OnDeactivateImpl(const hkbContext &, BSBehaviorGraphSwapGenerator &);
    virtual void OnCloneImpl(const hkbBehaviorGraph &, const hkbBehaviorGraph &, hkbBehaviorGraph &);
    virtual void OnSubBehaviorActivateImpl(const hkbContext &, hkbBehaviorGraph &);
    virtual void OnSubBehaviorDeactivateImpl(const hkbContext &, hkbBehaviorGraph &);
    hkbSymbolIdMap *GetEventSymbolMapHelper(const hkbBehaviorGraph &, hkbBehaviorGraph &);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void KillSDM();
    void ReleaseAllSubGraphs(BShkbAnimationGraph &);
};   // 0x18
