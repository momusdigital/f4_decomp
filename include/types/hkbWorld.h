// hkbWorld: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"
#include "types/hkVector4f.h"
#include "types/hkbSymbolLinker.h"

class hkCriticalSection;
class hkJobQueue;
class hkThreadPool;
class hkVector4f;
class hkbAttachmentManager;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbEventQueue;
class hkbGeneratorOutput;
class hkbPhysicsInterface;
class hkbSharedEventQueue;

class hkbWorldListener;
class hkbWorld : public hkReferencedObject
{
public:
    virtual ~hkbWorld();
    virtual void step(float, hkJobQueue *, hkThreadPool *);
    const hkVector4f &getUp() const;
    void setUp(const hkVector4f &);
    void addCharacter(hkbCharacter *, bool);
    void removeCharacter(hkbCharacter *, bool, bool);
    void stepSingleThreaded(float);
    bool getMoreJobsMultithreaded(hkJobQueue &);
    hkbPhysicsInterface *getPhysicsInterface() const;
    void setPhysicsInterface(hkbPhysicsInterface *);
    hkbAttachmentManager *getAttachmentManager() const;
    void link(hkbCharacter *);
    void link(hkbCharacter *, hkbBehaviorGraph *);
    int getEventId(const char *) const;
    int getVariableId(const char *) const;
    void allocateWorkingData(float);
    void deallocateWorkingData();
    void updateAllCharacters(float);
    void applySceneModifiers(hkbContext *, hkbGeneratorOutput *, float, int);
    void copyPoseToCharacters(hkbContext *, hkbGeneratorOutput *, float, int);
    void notifyListenersOfEvents(hkbCharacter &, hkbEventQueue &, bool);
    void transferSharedEvents();
    void singleStepCharacter(hkbCharacter *, float);

    __declspec(align(8)) uint8_t m_sceneModifiers[0x10];   // hkArray<hkRefPtr<hkbSceneModifier>,hkContainerHeapAllocator>, 0x10
    __declspec(align(8)) uint8_t m_characters[0x10];   // hkArray<hkbCharacter *,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_listeners[0x10];   // hkArray<hkbWorldListener *,hkContainerHeapAllocator>, 0x30
    hkbSymbolLinker m_eventLinker;   // 0x40
    hkbSymbolLinker m_variableLinker;   // 0x68
    hkbSymbolLinker m_attributeLinker;   // 0x90
    hkbSymbolLinker m_characterPropertyLinker;   // 0xb8
    hkVector4f m_up;   // 0xe0
    hkbAttachmentManager *m_attachmentManager;   // 0xf0
    __declspec(align(8)) uint8_t m_physicsInterface[0x8];   // hkRefPtr<hkbPhysicsInterface>, 0xf8
    void *m_workingData;   // hkbWorld::StepWorkingData *, 0x100
    hkCriticalSection *m_notifyListenersCriticalSection;   // 0x108
    hkbSharedEventQueue *m_sharedEventQueue;   // 0x110
    hkBool m_enableMultithreadedUpdate;   // 0x118
    uint8_t m_multithreadingStage[0x1];   // hkEnum<enum hkbWorld::MultithreadingStage,signed char>, 0x119
    hkBool m_isMultithreading;   // 0x11a
    int m_scriptDebuggerPort;   // 0x11c
    __declspec(align(8)) uint8_t m_unloadedAnimationListener[0x8];   // hkRefPtr<hkbUnloadedAnimationListener>, 0x120
    float m_baseTimestep;   // 0x128
    float m_previousTimestep;   // 0x12c
    uint8_t m_simulationState[0x1];   // hkEnum<enum hkbWorldEnums::SimulationState,unsigned char>, 0x130
    uint8_t m_accumulateMotionState[0x1];   // hkEnum<enum hkbWorldEnums::AccumulateMotionState,unsigned char>, 0x131

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void activateAllCharacters() const;
    void deactivateAllCharacters() const;
    void addListener(hkbWorldListener *);
    void stepMultithreaded(float, hkJobQueue &, hkThreadPool &);
    void beginStepMultithreaded(float);
    void unlink(hkbCharacter *);
    const char *getEventName(int) const;
    const char *getVariableName(int) const;
    static void updateCharacter(float, const hkbContext &, hkbCharacter &, hkbWorld *);
};   // 0x140
