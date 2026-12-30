// hkbContext.h: hkbContext (havok/behavior/behavior/context/hkbcontext.h, class, 0x60)
// Prep wave, 6 Dec 2026: written from the PC_PDB_2019 facts (credit: mathisto, with the 1.10.155 names). The compiler's own
// layout of this header (VS2012, /d1reportSingleClassLayout) equals the PDB field by field: every offset and the size.
// The verified sources that declared it privately agree with it. Flag-only under Q5: a private copy stays accepted
// (counted as Q5 debt); including this header is preferred. Data members only: static members and methods are left
// out (call a method you need through its FUN_<address> name).
// Havok type: it uses the shared hkPlanarPrelude.h (the Havok 2014.1 SDK text). Include this header (or the prelude) before
// havok_base.h, never after it (havok_base.h then adds only what the prelude lacks; the other order is a C2011).
// m_physicsInterface is the SDK's hkRefPtr: constructing or destroying an hkbContext needs hkbPhysicsInterface complete.
#pragma once
#include "f4_common.h"
#include "hkPlanarPrelude.h"

class hkbAttachmentManager;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbEventQueue;
class hkbGeneratorOutputListener;
class hkbNode;
class hkbNodeInternalStateInfo;
class hkbPhysicsInterface;
class hkbSharedEventQueue;
struct hkbSyncVariableSetup;

class hkVector4f;
class hkbEvent;
class hkbSymbolIdMap;
class hkClass;
class hkbRagdollInterface;
class hkbContext
{
public:
    hkbCharacter* m_character;   // 0x0
    hkbBehaviorGraph* m_rootBehavior;   // 0x8
    hkbBehaviorGraph* m_behavior;   // 0x10
    const hkPointerMap<const hkbNode*, int, hkContainerHeapAllocator>* m_nodeToIndexMap;   // 0x18
    hkbEventQueue* m_eventQueue;   // 0x20
    hkbSharedEventQueue* m_sharedEventQueue;   // 0x28
    hkbGeneratorOutputListener* m_generatorOutputListener;   // 0x30
    hkbSyncVariableSetup* m_syncVariableSetup;   // 0x38
    hkBool m_eventTriggeredTransition;   // 0x40
    hkPointerMap<short, const hkbNodeInternalStateInfo*, hkContainerHeapAllocator>* m_nodeIdToInternalState;   // 0x48
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;   // 0x50
    hkbAttachmentManager* m_attachmentManager;   // 0x58

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    hkbCharacter *getCharacter() const;
    hkbPhysicsInterface *getPhysicsInterface() const;
    const hkVector4f &getWorldUpWS() const;
    hkbAttachmentManager *getAttachmentManager() const;
    hkbBehaviorGraph *getRootBehavior() const;
    hkbBehaviorGraph *getBehavior() const;
    hkbEventQueue *getEventQueue() const;
    bool isActive(hkbNode *) const;
    void sendEventToCharacter(hkbEvent, hkbCharacter *, hkbSymbolIdMap *) const;
    void unmarkPhysicsForWrite() const;
    void assertNotMultithreading() const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
    hkbRagdollInterface *getRagdollInterface() const;
    void setPhysicsInterface(hkbPhysicsInterface *);
    void markPhysicsForWrite() const;
};
