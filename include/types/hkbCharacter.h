// hkbCharacter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkStringPtr.h"

class hkQsTransformf;
class hkStringPtr;
class hkbAnimationBindingSet;
class hkbBehaviorGraph;
class hkbBehaviorGraphInternalState;
class hkbCharacterSetup;
class hkbContext;
class hkbDockingDriver;
class hkbEvent;
class hkbEventQueue;
class hkbFootIkDriver;
class hkbGeneratorOutput;
class hkbHandIkDriver;
class hkbProjectAssetManager;
class hkbProjectData;
class hkbRagdollInterface;
class hkbSpatialQueryInterface;
class hkbWorld;

class hkbCharacter : public hkReferencedObject
{
public:
    virtual ~hkbCharacter();
    virtual void getNearbyRigidBodies();
    virtual void getNearbyCharacters();
    hkStringPtr getName() const;
    hkbSpatialQueryInterface *getSpatialQueryInterface() const;
    void setWorld(hkbWorld *);
    hkbWorld *getWorld() const;
    void setBehavior(hkbBehaviorGraph *);
    hkbBehaviorGraph *getBehavior() const;
    void activate();
    void activateWithInternalState(const hkbBehaviorGraphInternalState &);
    void deactivate(bool);
    void handleEvent(const hkbEvent);
    hkbEventQueue *getEventQueue() const;
    void setSetup(hkbCharacterSetup *);
    const hkbCharacterSetup *getSetup() const;
    hkbCharacterSetup *accessSetup() const;
    void allocateOutput();
    hkbGeneratorOutput *getGeneratorOutput() const;
    void setWorldFromModel(const hkQsTransformf &);
    const hkQsTransformf &getWorldFromModel() const;
    hkQsTransformf &accessWorldFromModel() const;
    const hkQsTransformf *getPoseLocal() const;
    hkbFootIkDriver *getFootIkDriver() const;
    hkbHandIkDriver *getHandIkDriver() const;
    hkbDockingDriver *getDockingDriver() const;
    void setCapabilities(int);
    void optimizeCapabilities();
    void setAssetManager(hkbProjectAssetManager *);
    const hkbProjectData *getProjectData() const;
    const hkbAnimationBindingSet *getAnimationBindingSet() const;
    hkbAnimationBindingSet *accessAnimationBindingSet();
    void setAnimationBindingSet(hkbAnimationBindingSet *);
    void setRagdollInterface(hkbRagdollInterface *);
    hkbRagdollInterface *getRagdollInterface() const;
    void clearLuaState();
    void initializeLua();
    void initScriptFiles();
    void clearUnsupportedBits(int &, bool) const;
    void ensureDriversSupportCapabilities(int) const;
    void refreshOutput();
    void activateInternal(const hkbContext *);
    void deactivateInternal(const hkbContext *);

    __declspec(align(8)) uint8_t m_nearbyCharacters[0x10];   // hkArray<hkbCharacter *,hkContainerHeapAllocator>, 0x10
    unsigned __int64 m_userData;   // 0x20
    short m_currentLod;   // 0x28
    short m_numTracksInLod;   // 0x2a
    hkbGeneratorOutput *m_generatorOutput;   // 0x30
    hkStringPtr m_name;   // 0x38
    __declspec(align(8)) uint8_t m_ragdollDriver[0x8];   // hkRefPtr<hkbRagdollDriver>, 0x40
    __declspec(align(8)) uint8_t m_ragdollInterface[0x8];   // hkRefPtr<hkbRagdollInterface>, 0x48
    __declspec(align(8)) uint8_t m_characterControllerDriver[0x8];   // hkRefPtr<hkbCharacterControllerDriver>, 0x50
    __declspec(align(8)) uint8_t m_footIkDriver[0x8];   // hkRefPtr<hkbFootIkDriver>, 0x58
    __declspec(align(8)) uint8_t m_handIkDriver[0x8];   // hkRefPtr<hkbHandIkDriver>, 0x60
    __declspec(align(8)) uint8_t m_dockingDriver[0x8];   // hkRefPtr<hkbDockingDriver>, 0x68
    __declspec(align(8)) uint8_t m_aiControlDriver[0x8];   // hkRefPtr<hkReferencedObject>, 0x70
    __declspec(align(8)) uint8_t m_setup[0x8];   // hkRefPtr<hkbCharacterSetup>, 0x78
    __declspec(align(8)) uint8_t m_behaviorGraph[0x8];   // hkRefPtr<hkbBehaviorGraph>, 0x80
    __declspec(align(8)) uint8_t m_projectData[0x8];   // hkRefPtr<hkbProjectData>, 0x88
    __declspec(align(8)) uint8_t m_animationBindingSet[0x8];   // hkRefPtr<hkbAnimationBindingSet>, 0x90
    hkbSpatialQueryInterface *m_spatialQueryInterface;   // 0x98
    hkbWorld *m_world;   // 0xa0
    __declspec(align(8)) uint8_t m_boneAttachments[0x10];   // hkArray<hkaBoneAttachment *,hkContainerHeapAllocator>, 0xa8
    hkbEventQueue *m_eventQueue;   // 0xb8
    void *m_characterLuaState;   // 0xc0
    hkbProjectAssetManager *m_assetManager;   // 0xc8
    int m_capabilities;   // 0xd0
    int m_effectiveCapabilities;   // 0xd4

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    int getCapabilities() const;
    bool isCapableOf(int) const;
    void *getLuaState() const;
    void rebuildLuaScripts();
    bool connectLuaDebugger();
    void disconnectLuaDebugger();
    bool isLuaDebuggerConnected() const;
    hkStringPtr getFilenameFromFunction(const hkStringPtr &) const;
    int getLineNumberFromFunction(const hkStringPtr &) const;
};   // 0xd8
