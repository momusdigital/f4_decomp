// BSInputEnableManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSingletonSDM.h"

class BSFixedString;
class BSStorage;
class InputEnableLayerDestroyedEvent;
class OtherEventEnabledEvent;
class UserEventEnabledEvent;

class BSInputEnableManager : public BSTSingletonSDM<BSInputEnableManager,BSTSingletonSDMOpStaticBuffer>, public BSTEventSource<UserEventEnabledEvent>, public BSTEventSource<OtherEventEnabledEvent>, public BSTEventSource<InputEnableLayerDestroyedEvent>
{
public:
    void RegisterForUserEventEnabled(BSTEventSink<UserEventEnabledEvent> *);
    void UnregisterForUserEventEnabled(BSTEventSink<UserEventEnabledEvent> *);
    void RegisterForOtherEventEnabled(BSTEventSink<OtherEventEnabledEvent> *);
    void UnregisterForOtherEventEnabled(BSTEventSink<OtherEventEnabledEvent> *);
    bool IsLayerInUse(unsigned int);
    bool UserEventEnabled(unsigned int, unsigned int) const;
    bool UserEventEnabled(unsigned int) const;
    bool OtherEventEnabled(unsigned int, unsigned int) const;
    bool OtherEventEnabled(unsigned int) const;
    void EndSaveLoad();
    bool SaveGame(BSStorage &) const;
    bool LoadGame(const BSStorage &);
    void Revert();
    void LayerFreed(unsigned int);
    void EnableUserEvent(unsigned int, unsigned int, bool, int);
    void EnableOtherEvent(unsigned int, unsigned int, bool, int);
    void GetLayerDebugName(unsigned int, BSFixedString &) const;
    void UpdateCachedResults();

    BSSpinLock kCacheLock;   // 0x110
    unsigned int uiCachedInputUserEventsFlags;   // 0x118
    unsigned int uiCachedOtherInputEventsFlags;   // 0x11c
    unsigned int uiForceEnableInputUserEventsFlags;   // 0x120
    unsigned int uiForceOtherInputEventsFlags;   // 0x124
    BSSpinLock kLayerLock;   // 0x128
    __declspec(align(8)) uint8_t kLayers[0x18];   // BSTArray<BSInputEnableManager::EnableLayer,BSTArrayHeapAllocator>, 0x130
    __declspec(align(8)) uint8_t kLayerWrappers[0x18];   // BSTArray<BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeap, 0x148
    BSTArray<BSFixedString,BSTArrayHeapAllocator> kDebugNames;   // 0x160
    bool IsCurrentlyInSaveLoad;   // 0x178

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void RegisterForLayerDestroyed(BSTEventSink<InputEnableLayerDestroyedEvent> *);
    void UnregisterForLayerDestroyed(BSTEventSink<InputEnableLayerDestroyedEvent> *);
    void ForceUserEventEnabled(unsigned int, bool);
    void ForceOtherEventEnabled(unsigned int, bool);
    void ClearForcedState();
    void StartSaveLoad();
    void ResetLayer(unsigned int);
};   // 0x180
