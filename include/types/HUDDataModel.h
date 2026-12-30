// HUDDataModel: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTSingletonSDM.h"
#include "types/BSInputEventReceiver.h"
#include "types/CalculateCompassMarkersFunctor.h"
#include "types/HUDAmmoCountModel.h"
#include "types/HUDDirectionalHitIndicatorDataModel.h"
#include "types/HUDExplosivesDataModel.h"
#include "types/HUDPerkVaultBoyModel.h"

class InputEvent;

class HUDDataModel : public BSTSingletonSDM<HUDDataModel,BSTSingletonSDMOpStaticBuffer>, public BSInputEventReceiver
{
public:
    virtual ~HUDDataModel();
    virtual void PerformInputProcessing(const InputEvent *);
    void UpdateCompassModel();

    __declspec(align(8)) uint8_t RolloverModel[0x5a8];   // HUDRolloverModel, 0x18
    __declspec(align(8)) uint8_t TargetHealthModel[0xd8];   // HUDTargetHealthModel, 0x5c0
    __declspec(align(8)) uint8_t RadiationModel[0x278];   // HUDRadiationModel, 0x698
    HUDExplosivesDataModel ExplosivesDataModel;   // 0x910
    HUDDirectionalHitIndicatorDataModel DirectionalHitIndicatorDataModel;   // 0x968
    HUDAmmoCountModel AmmoCountModel;   // 0x9e0
    __declspec(align(8)) uint8_t MessagesModel[0x160];   // HUDMessagesModel, 0xa08
    HUDPerkVaultBoyModel PerkVaultBoyModel;   // 0xb68
    __declspec(align(8)) uint8_t NotificationsModel[0x280];   // HUDNotificationsModel, 0xc40
    __declspec(align(8)) uint8_t ActiveEffectsModel[0x460];   // HUDActiveEffectsModel, 0xec0
    __declspec(align(8)) uint8_t ConditionBoy[0x20];   // BSTValueEventSource<ConditionBoyEvent>, 0x1320
    CalculateCompassMarkersFunctor CompassMarkerFunctor;   // 0x1340
    BSSpinLock CompassMarkerArrayLock;   // 0x1398

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void UpdateHUDModels();
};   // 0x13a0
