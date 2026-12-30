// hkbBehaviorClient: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkRemoteObjectClientSideListener.h"

class hkAabb;
class hkQsTransformf;
class hkVector4f;
class hkbBehaviorEventsInfo;
class hkbBehaviorGraph;
class hkbBehaviorGraphInternalStateInfo;
class hkbBehaviorInfo;
class hkbCharacterAddedInfo;
class hkbCharacterInfo;
class hkbCharacterSteppedInfo;
class hkbClientCharacterState;
class hkbEventRaisedInfo;
class hkbGenerator;
class hkbLinkedSymbolInfo;
class hkbVariableValue;

class hkReferencedObject;
class hkbBehaviorClientListener;
class hkbCharacterSelectedInfo;
class hkbCharacterSkinInfo;
class hkbEvent;
class hkbSimulationStateInfo;
class hkbBehaviorClient : public hkReferencedObject, public hkRemoteObjectClientSideListener
{
public:
    virtual ~hkbBehaviorClient();
    int getVariableIdFromName(unsigned __int64, const char *) const;
    void setVariableValueWord(unsigned __int64, const char *, const hkbVariableValue &, int);
    void setVariableValueQuadForAll(const char *, const hkVector4f &, int);
    void setBehavior(unsigned __int64, hkbBehaviorGraph *, hkbGenerator *, int, bool);
    void setNodeProperty(unsigned __int64, const char *, const char *, hkbVariableValue);
    hkbClientCharacterState *getCharacterStateById(unsigned __int64) const;
    void clearCharacters();
    void rebuildScripts(unsigned __int64);
    void computeAabb(unsigned __int64, hkAabb &);
    void computeWorldSpaceTransform(unsigned __int64, unsigned short, hkQsTransformf &);
    void aiControlPathTo(unsigned __int64, const hkVector4f &);
    void aiControlCancelPath(unsigned __int64);
    void handleCharacterAddedInfo(const hkbCharacterAddedInfo &);
    void handleCharacterInfo(const hkbCharacterInfo &);
    void handleCharacterSteppedInfo(const hkbCharacterSteppedInfo &);
    void handleBehaviorInfo(const hkbBehaviorInfo &);
    void handleEventRaisedInfo(const hkbEventRaisedInfo &);
    void handleBehaviorGraphInternalStateInfo(const hkbBehaviorGraphInternalStateInfo &);
    void handleLinkedSymbolInfo(const hkbLinkedSymbolInfo &);
    void handleBehaviorEventsInfo(const hkbBehaviorEventsInfo &);

    __declspec(align(8)) uint8_t m_characters[0x10];   // hkArray<hkRefPtr<hkbClientCharacterState>,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_listeners[0x10];   // hkArray<hkbBehaviorClientListener *,hkContainerHeapAllocator>, 0x30
    __declspec(align(8)) uint8_t m_linkedSymbolInfo[0x8];   // hkRefPtr<hkbLinkedSymbolInfo const >, 0x40
    __declspec(align(8)) uint8_t m_eventNameToIdMap[0x18];   // hkStringMap<int,hkContainerHeapAllocator>, 0x48
    __declspec(align(8)) uint8_t m_variableNameToIdMap[0x18];   // hkStringMap<int,hkContainerHeapAllocator>, 0x60
    uint8_t m_simulationState[0x1];   // hkEnum<enum hkbWorldEnums::SimulationState,unsigned char>, 0x78
    unsigned __int64 m_selectedCharacterId;   // 0x80

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void playAll();
    void pauseAll();
    void stopAll();
    void accumulateMotionAll(bool);
    void enqueueEvent(unsigned __int64, hkbEvent);
    void enqueueEventForAll(hkbEvent);
    void setVariableValueWordForAll(const char *, const hkbVariableValue &, int);
    void setVariableValueQuad(unsigned __int64, const char *, const hkVector4f &, int);
    void setLocalTimeOfClipGenerator(unsigned __int64, unsigned short, float);
    void addListener(hkbBehaviorClientListener *);
    hkbClientCharacterState *getCharacterStateByIndex(int) const;
    void showCharacter(unsigned __int64);
    void hideCharacter(unsigned __int64);
    void selectCharacter(unsigned __int64);
    void rebuildScriptsAll();
    hkReferencedObject *getNodeInternalState(unsigned __int64, unsigned short);
    void handleCharacterSkinInfo(const hkbCharacterSkinInfo &);
    void handleSimulationStateInfo(const hkbSimulationStateInfo &);
    void handleCharacterSelectedInfo(const hkbCharacterSelectedInfo &);
};   // 0x88
