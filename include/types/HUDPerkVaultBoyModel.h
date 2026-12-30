// HUDPerkVaultBoyModel: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTEventSink.h"
#include "shared/BSTValueEventSink.h"
#include "types/CountdownTimer.h"
#include "types/ShowingPerkVaultBoyState.h"

struct HUDPerkVaultBoyData;
class ShowingDialogueSpeechChallengeAnim;
class ShowingVATSCritAnim;

class HUDPerkVaultBoyModel : public BSTEventSink<HUDPerkVaultBoyData>
{
public:
    virtual ~HUDPerkVaultBoyModel();

    __declspec(align(8)) uint8_t DisplayDataA[0x38];   // BSTObjectArena<HUDPerkVaultBoyData,BSTObjectArenaHeapAlloc,32>, 0x8
    __declspec(align(8)) uint8_t CurrentPerkVB[0x30];   // BSTValueEventSource<HUDPerkVaultBoySwfDisplayEvent>, 0x40
    BSTValueEventSink<ShowingPerkVaultBoyState> HUDShowingVaultBoy;   // 0x70
    BSTValueEventSink<ShowingVATSCritAnim> VATSShowingAnim;   // 0x88
    BSTValueEventSink<ShowingDialogueSpeechChallengeAnim> ShowingSpeechChallenge;   // 0xa0
    CountdownTimer CooldownTimer;   // 0xb8
    BSSpinLock DataLock;   // 0xd0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void UpdateHUDModel();
};   // 0xd8
