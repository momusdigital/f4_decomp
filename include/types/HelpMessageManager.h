// HelpMessageManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"
#include "shared/BSTOptional.h"
#include "types/BSInputEventReceiver.h"

class BGSLoadGameBuffer;
class BGSMessage;
class BGSSaveGameBuffer;
class BSFixedString;
class ControlsRemappedEvent;
class InputEvent;

class HelpMessageManager : public BSTSingletonSDM<HelpMessageManager,BSTSingletonSDMOpStaticBuffer>, public BSInputEventReceiver, public BSTEventSink<ControlsRemappedEvent>
{
public:
    virtual ~HelpMessageManager();
    void AddHelpMessage(const BGSMessage *, const BSFixedString &, float, float, int, const BSFixedString &, int);
    void ResetHelpMessage(const BSFixedString &);
    void UpdateHelpMessages(BSTOptional<BSFixedString> &);
    void SaveGame(BGSSaveGameBuffer *);
    void FinishLoadGame(BGSLoadGameBuffer *);
    virtual void PerformInputProcessing(const InputEvent *);
    void ShowHelpMessage(unsigned int);
    void EndCurrentShowing();
    void DeactivateMessageIndex(unsigned int);

    __declspec(align(8)) uint8_t ActiveArray[0x18];   // BSTArray<HelpMessageManager::Data,BSTArrayHeapAllocator>, 0x20
    unsigned int uiCurrentMessageIndex;   // 0x38
    int iCurrentMessageGroup;   // 0x3c
    BSSpinLock HelpMessageArrayLock;   // 0x40
    bool QueueRefreshDescriptions;   // 0x48

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void DeactivateHelpMessage(const BGSMessage *);
    void ClearHelpMessages();
    void LoadGame(BGSLoadGameBuffer *);
    void Revert(BGSLoadGameBuffer *);
};   // 0x50
