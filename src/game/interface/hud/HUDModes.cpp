// Functions of game/interface/hud/HUDModes in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <stdlib.h>
#include "BSFixedString.h"
#include <intrin.h>
#include "shared/FixedString.h"
#include "shared/PointerEntry.h"
#include "shared/StringHandle.h"
#include "types/HUDModeType.h"

// @f4 0x140a4ede0  game/interface/hud/HUDModes.cpp:512
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool ContainsHUDMode(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}

// @f4 0x140a4ee40  game/interface/hud/HUDModes.cpp:517
namespace ns_GetTopMode {
extern "C" void BSFixedString_ctor_char(void* self, const char* str);
extern "C" void atexit_atonexit(void* self);
extern "C" uint32_t S3_HUDModes;
extern "C" char AllMode;
extern "C" char str_All;
extern "C" char atexit_HUDMode_QAll_AllMode;

struct Cls {
    void* data;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t size;
};

extern "C" void* GetTopMode(Cls* arModesA)
{
    uint32_t count = arModesA->size;
    if (count == 0) {
        uint32_t flags = S3_HUDModes;
        if ((flags & 1) == 0) {
            S3_HUDModes = flags | 1;
            BSFixedString_ctor_char(&AllMode, &str_All);
            atexit_atonexit(&atexit_HUDMode_QAll_AllMode);
        }
        return &AllMode;
    }
    void** data = static_cast<void**>(arModesA->data);
    return &data[count - 1];
}
}   // namespace ns_GetTopMode

// @f4 0x140a4eeb0  game/interface/hud/HUDModes.cpp:483
namespace ns_HUDModes_ctor {
// The allocator constructor at 0x141b10fd0: clears the block pointer and capacity.  src: shared header note
extern "C" void* BSTArrayHeapAllocator_ctor(void* allocator);

// The array-base constructor at 0x141b10d00: clears the element count.  src: shared header note
extern "C" void* BSTArrayBase_ctor(void* base);

// The object built here: a heap-backed array header, then a count and a flag.  src: reasoned name
struct ArrayHolder {
    BSTArrayHeapAllocator heap;  // 0x00
    BSTArrayBase base;           // 0x10
    char pad14[4];               // 0x14
    uint32_t field18;            // 0x18
    uint8_t field1c;             // 0x1c
};

// Initializes the array header and clears the holder's count and flag.  src: reasoned name
void* InitArrayHolder(ArrayHolder* self)
{
    BSTArrayHeapAllocator_ctor(&self->heap);
    BSTArrayBase_ctor(&self->base);
    self->field18 = 0;
    self->field1c = 0;
    return self;
}
}   // namespace ns_HUDModes_ctor

// @f4 0x140a4f4a0  game/interface/hud/HUDModes.cpp:556
namespace ns_nsHUDModes_GetCharGenHUDMode {
class BSFixedString
{
public:
    BSFixedString(char const* text);
};

class HUDModeType
{
public:
    BSFixedString ModeString;
};

extern HUDModeType InvalidMode;
extern unsigned int S37_HUDModes;
extern void* atexit_HUDMode_QInvalid_InvalidMode;

namespace HUDMode
{
    HUDModeType const& QCharGen_Init();
    HUDModeType const& QCharGen_WalkingToVault();
    HUDModeType const& QEndingVideo();
}

namespace nsHUDModes
{
    HUDModeType const& GetCharGenHUDMode(unsigned int aModeIndex);
}

// src: PC_PDB_2019 0x140a4f4a0
HUDModeType const& nsHUDModes::GetCharGenHUDMode(unsigned int aModeIndex)
{
    unsigned int state = S37_HUDModes;
    if (!(state & 1u)) {
        S37_HUDModes = state | 1u;
        InvalidMode.ModeString.BSFixedString::BSFixedString("Invalid");
        atexit((void (*)(void))&atexit_HUDMode_QInvalid_InvalidMode);
    }

    HUDModeType const* mode = &InvalidMode;
    switch (aModeIndex) {
    case 1:
        mode = &HUDMode::QCharGen_Init();
        break;
    case 2:
        mode = &HUDMode::QCharGen_WalkingToVault();
        break;
    case 3:
        mode = &HUDMode::QEndingVideo();
        break;
    }
    return *mode;
}
}   // namespace ns_nsHUDModes_GetCharGenHUDMode

// @f4 0x140a4f520  game/interface/hud/HUDModes.cpp:465
namespace ns_nsHUDModes_QHealthMeterModesA {
extern int HealthMeterModesSC_NumHUDModes;
extern int HealthMeterModesSC_ePowerArmorHUDVisibilityRule;
extern int S52_HUDModes;
extern unsigned char pHealthMeterModesA[];
extern void* HealthMeterModesSC;

void* nsHUDModes_QHealthMeterModesA()
{
    if ((S52_HUDModes & 1) == 0)
    {
        HealthMeterModesSC_NumHUDModes = 8;
        HealthMeterModesSC_ePowerArmorHUDVisibilityRule = 2;
        S52_HUDModes = S52_HUDModes | 1;
        HealthMeterModesSC = pHealthMeterModesA;
    }
    return &HealthMeterModesSC;
}
}   // namespace ns_nsHUDModes_QHealthMeterModesA

// @f4 0x140a4f570  game/interface/hud/HUDModes.cpp:451
namespace ns_nsHUDModes_QActionPointsMeterModesA {
extern int ActionPointsMeterModesSC_NumHUDModes;
extern int ActionPointsMeterModesSC_ePowerArmorHUDVisibilityRule;
extern int S38_HUDModes;
extern unsigned char pActionPointsMeterModesA[];
extern void* ActionPointsMeterModesSC;

void* nsHUDModes_QActionPointsMeterModesA()
{
    if ((S38_HUDModes & 1) == 0)
    {
        ActionPointsMeterModesSC_NumHUDModes = 7;
        ActionPointsMeterModesSC_ePowerArmorHUDVisibilityRule = 2;
        S38_HUDModes = S38_HUDModes | 1;
        ActionPointsMeterModesSC = pActionPointsMeterModesA;
    }
    return &ActionPointsMeterModesSC;
}
}   // namespace ns_nsHUDModes_QActionPointsMeterModesA

// @f4 0x140a4f5c0  game/interface/hud/HUDModes.cpp:452
namespace ns_nsHUDModes_QActiveEffectsWidgetModesA {
extern unsigned char pActiveEffectsWidgetModesA[];
extern void* ActiveEffectsWidgetModesSC;
extern uint64_t ActiveEffectsWidgetModesSC_NumHUDModes;
extern uint32_t S39_HUDModes;

void* nsHUDModes_QActiveEffectsWidgetModesA()
{
    if ((S39_HUDModes & 1) == 0) {
        ActiveEffectsWidgetModesSC_NumHUDModes = 9;
        S39_HUDModes |= 1;
        ActiveEffectsWidgetModesSC = pActiveEffectsWidgetModesA;
    }
    return &ActiveEffectsWidgetModesSC;
}
}   // namespace ns_nsHUDModes_QActiveEffectsWidgetModesA

// @f4 0x140a4f600  game/interface/hud/HUDModes.cpp:453
namespace ns_nsHUDModes_QAmmoTextModesA {
extern int AmmoTextModesSC_NumHUDModes;
extern int AmmoTextModesSC_ePowerArmorHUDVisibilityRule;
extern int S40_HUDModes;
extern unsigned char pAmmoTextModesA[];
extern void* AmmoTextModesSC;

void* nsHUDModes_QAmmoTextModesA()
{
    if ((S40_HUDModes & 1) == 0)
    {
        AmmoTextModesSC_NumHUDModes = 8;
        AmmoTextModesSC_ePowerArmorHUDVisibilityRule = 2;
        S40_HUDModes = S40_HUDModes | 1;
        AmmoTextModesSC = pAmmoTextModesA;
    }
    return &AmmoTextModesSC;
}
}   // namespace ns_nsHUDModes_QAmmoTextModesA

// @f4 0x140a4f650  game/interface/hud/HUDModes.cpp:454
namespace ns_nsHUDModes_QCompassModesA {
extern int CompassModesSC_NumHUDModes;
extern int CompassModesSC_ePowerArmorHUDVisibilityRule;
extern int S41_HUDModes;
extern unsigned char pCompassModesA[];
extern void* CompassModesSC;

void* nsHUDModes_QCompassModesA()
{
    if ((S41_HUDModes & 1) == 0)
    {
        CompassModesSC_NumHUDModes = 4;
        CompassModesSC_ePowerArmorHUDVisibilityRule = 2;
        S41_HUDModes = S41_HUDModes | 1;
        CompassModesSC = pCompassModesA;
    }
    return &CompassModesSC;
}
}   // namespace ns_nsHUDModes_QCompassModesA

// @f4 0x140a4f6a0  game/interface/hud/HUDModes.cpp:455
namespace ns_nsHUDModes_QCritMeterModesA {
extern unsigned char pCritMeterModesA[];
extern void* CritMeterModesSC;
extern uint64_t CritMeterModesSC_NumHUDModes;
extern uint32_t S42_HUDModes;

void* nsHUDModes_QCritMeterModesA()
{
    if ((S42_HUDModes & 1) == 0) {
        CritMeterModesSC_NumHUDModes = 3;
        S42_HUDModes |= 1;
        CritMeterModesSC = pCritMeterModesA;
    }
    return &CritMeterModesSC;
}
}   // namespace ns_nsHUDModes_QCritMeterModesA

// @f4 0x140a4f6e0  game/interface/hud/HUDModes.cpp:456
namespace ns_nsHUDModes_QCrosshairModesA {
// src: reasoned name. A table and its entry count, built once.
struct HUDModeInitParams {
    const void* pValidHUDModes;  // 00
    uint64_t count;     // 08
};

extern uint32_t S43_HUDModes;          // initialization flags of the view below (bit 0 once built)
extern HUDModeInitParams CrosshairModesSC;   // the view
extern const char pCrosshairModesA[];      // the table (0xa  entries)

// src: reasoned name (one instance of a function-local static). Returns the view of the table, building it the
// first time.
HUDModeInitParams* nsHUDModes_QCrosshairModesA()
{
    if (!(S43_HUDModes & 1)) {
        S43_HUDModes |= 1;
        CrosshairModesSC.pValidHUDModes = pCrosshairModesA;
        CrosshairModesSC.count = 0xa ;
    }
    return &CrosshairModesSC;
}
}   // namespace ns_nsHUDModes_QCrosshairModesA

// @f4 0x140a4f720  game/interface/hud/HUDModes.cpp:457
namespace ns_nsHUDModes_QDefaultModesA {
// src: reasoned name. A table and its entry count, built once.
struct HUDModeInitParams {
    const void* pValidHUDModes;  // 00
    uint64_t count;     // 08
};

extern uint32_t S44_HUDModes;          // initialization flags of the view below (bit 0 once built)
extern HUDModeInitParams DefaultModesSC;   // the view
extern const char pDefaultModesA[];      // the table (0x1  entries)

// src: reasoned name (one instance of a function-local static). Returns the view of the table, building it the
// first time.
HUDModeInitParams* nsHUDModes_QDefaultModesA()
{
    if (!(S44_HUDModes & 1)) {
        S44_HUDModes |= 1;
        DefaultModesSC.pValidHUDModes = pDefaultModesA;
        DefaultModesSC.count = 0x1 ;
    }
    return &DefaultModesSC;
}
}   // namespace ns_nsHUDModes_QDefaultModesA

// @f4 0x140a4f760  game/interface/hud/HUDModes.cpp:458
namespace ns_nsHUDModes_QDirectionalHitIndicatorsModesA {
// src: reasoned name. A table and its entry count, built once.
struct HUDModeInitParams {
    const void* pValidHUDModes;  // 00
    uint64_t count;     // 08
};

extern uint32_t S45_HUDModes;          // initialization flags of the view below (bit 0 once built)
extern HUDModeInitParams DirectionalHitIndicatorsModesSC;   // the view
extern const char pDirectionalHitIndicatorsModesA[];      // the table (0x5  entries)

// src: reasoned name (one instance of a function-local static). Returns the view of the table, building it the
// first time.
HUDModeInitParams* nsHUDModes_QDirectionalHitIndicatorsModesA()
{
    if (!(S45_HUDModes & 1)) {
        S45_HUDModes |= 1;
        DirectionalHitIndicatorsModesSC.pValidHUDModes = pDirectionalHitIndicatorsModesA;
        DirectionalHitIndicatorsModesSC.count = 0x5 ;
    }
    return &DirectionalHitIndicatorsModesSC;
}
}   // namespace ns_nsHUDModes_QDirectionalHitIndicatorsModesA

// @f4 0x140a4f7a0  game/interface/hud/HUDModes.cpp:459
namespace ns_nsHUDModes_QEnemyHealthMeterModesA {
// src: reasoned name. A table and its entry count, built once.
struct HUDModeInitParams {
    const void* pValidHUDModes;  // 00
    uint64_t count;     // 08
};

extern uint32_t S46_HUDModes;          // initialization flags of the view below (bit 0 once built)
extern HUDModeInitParams EnemyHealthMeterModesSC;   // the view
extern const char pEnemyHealthMeterModesA[];      // the table (0xa  entries)

// src: reasoned name (one instance of a function-local static). Returns the view of the table, building it the
// first time.
HUDModeInitParams* nsHUDModes_QEnemyHealthMeterModesA()
{
    if (!(S46_HUDModes & 1)) {
        S46_HUDModes |= 1;
        EnemyHealthMeterModesSC.pValidHUDModes = pEnemyHealthMeterModesA;
        EnemyHealthMeterModesSC.count = 0xa
;
    }
    return &EnemyHealthMeterModesSC;
}
}   // namespace ns_nsHUDModes_QEnemyHealthMeterModesA

// @f4 0x140a4f7e0  game/interface/hud/HUDModes.cpp:460
namespace ns_nsHUDModes_QExperienceMeterModesA {
extern unsigned char pExperienceMeterModesA[];
extern void* ExperienceMeterModesSC;
extern uint64_t ExperienceMeterModesSC_NumHUDModes;
extern uint32_t S47_HUDModes;

void* nsHUDModes_QExperienceMeterModesA()
{
    if ((S47_HUDModes & 1) == 0) {
        ExperienceMeterModesSC_NumHUDModes = 14;
        S47_HUDModes |= 1;
        ExperienceMeterModesSC = pExperienceMeterModesA;
    }
    return &ExperienceMeterModesSC;
}
}   // namespace ns_nsHUDModes_QExperienceMeterModesA

// @f4 0x140a4f820  game/interface/hud/HUDModes.cpp:461
namespace ns_nsHUDModes_QExplosiveIndicatorsModesA {
// src: reasoned name. A table and its entry count, built once.
struct HUDModeInitParams {
    const void* pValidHUDModes;  // 00
    uint64_t count;     // 08
};

extern uint32_t S48_HUDModes;          // initialization flags of the view below (bit 0 once built)
extern HUDModeInitParams ExplosiveIndicatorsModesSC;   // the view
extern const char pExplosiveIndicatorsModesA[];      // the table (0x5  entries)

// src: reasoned name (one instance of a function-local static). Returns the view of the table, building it the
// first time.
HUDModeInitParams* nsHUDModes_QExplosiveIndicatorsModesA()
{
    if (!(S48_HUDModes & 1)) {
        S48_HUDModes |= 1;
        ExplosiveIndicatorsModesSC.pValidHUDModes = pExplosiveIndicatorsModesA;
        ExplosiveIndicatorsModesSC.count = 0x5
;
    }
    return &ExplosiveIndicatorsModesSC;
}
}   // namespace ns_nsHUDModes_QExplosiveIndicatorsModesA

// @f4 0x140a4f860  game/interface/hud/HUDModes.cpp:462
namespace ns_nsHUDModes_QExplosiveAmmoTextModesA {
extern unsigned char pExplosiveAmmoTextModesA[];
extern void* ExplosiveAmmoTextModesSC;
extern uint64_t ExplosiveAmmoTextModesSC_NumHUDModes;
extern uint32_t S49_HUDModes;

void* nsHUDModes_QExplosiveAmmoTextModesA()
{
    if ((S49_HUDModes & 1) == 0) {
        ExplosiveAmmoTextModesSC_NumHUDModes = 9;
        S49_HUDModes |= 1;
        ExplosiveAmmoTextModesSC = pExplosiveAmmoTextModesA;
    }
    return &ExplosiveAmmoTextModesSC;
}
}   // namespace ns_nsHUDModes_QExplosiveAmmoTextModesA

// @f4 0x140a4f8a0  game/interface/hud/HUDModes.cpp:463
namespace ns_nsHUDModes_QFQMModesA {
// src: reasoned name. A table and its entry count, built once.
struct HUDModeInitParams {
    const void* pValidHUDModes;  // 00
    uint64_t count;     // 08
};

extern uint32_t S50_HUDModes;          // initialization flags of the view below (bit 0 once built)
extern HUDModeInitParams FQMModesSC;   // the view
extern const char pFQMModesA[];      // the table (0xa  entries)

// src: reasoned name (one instance of a function-local static). Returns the view of the table, building it the
// first time.
HUDModeInitParams* nsHUDModes_QFQMModesA()
{
    if (!(S50_HUDModes & 1)) {
        S50_HUDModes |= 1;
        FQMModesSC.pValidHUDModes = pFQMModesA;
        FQMModesSC.count = 0xa
;
    }
    return &FQMModesSC;
}
}   // namespace ns_nsHUDModes_QFQMModesA

// @f4 0x140a4f8e0  game/interface/hud/HUDModes.cpp:464
namespace ns_nsHUDModes_QFlashLightWidgetModesA {
extern int FlashLightWidgetModesSC_NumHUDModes;
extern int FlashLightWidgetModesSC_ePowerArmorHUDVisibilityRule;
extern int S51_HUDModes;
extern unsigned char pFlashLightWidgetModesA[];
extern void* FlashLightWidgetModesSC;

void* nsHUDModes_QFlashLightWidgetModesA()
{
    if ((S51_HUDModes & 1) == 0)
    {
        FlashLightWidgetModesSC_NumHUDModes = 8;
        FlashLightWidgetModesSC_ePowerArmorHUDVisibilityRule = 2;
        S51_HUDModes = S51_HUDModes | 1;
        FlashLightWidgetModesSC = pFlashLightWidgetModesA;
    }
    return &FlashLightWidgetModesSC;
}
}   // namespace ns_nsHUDModes_QFlashLightWidgetModesA

// @f4 0x140a4f930  game/interface/hud/HUDModes.cpp:466
namespace ns_nsHUDModes_QHitIndicatorModesA {
extern unsigned char pHitIndicatorModesA[];
extern void* HitIndicatorModesSC;
extern uint64_t HitIndicatorModesSC_NumHUDModes;
extern uint32_t S53_HUDModes;

void* nsHUDModes_QHitIndicatorModesA()
{
    if ((S53_HUDModes & 1) == 0) {
        HitIndicatorModesSC_NumHUDModes = 4;
        S53_HUDModes |= 1;
        HitIndicatorModesSC = pHitIndicatorModesA;
    }
    return &HitIndicatorModesSC;
}
}   // namespace ns_nsHUDModes_QHitIndicatorModesA

// @f4 0x140a4f970  game/interface/hud/HUDModes.cpp:467
namespace ns_nsHUDModes_QLocationTextModesA {
extern unsigned char pLocationTextModesA[];
extern void* LocationTextModesSC;
extern uint64_t LocationTextModesSC_NumHUDModes;
extern uint32_t S54_HUDModes;

void* nsHUDModes_QLocationTextModesA()
{
    if ((S54_HUDModes & 1) == 0) {
        LocationTextModesSC_NumHUDModes = 7;
        S54_HUDModes |= 1;
        LocationTextModesSC = pLocationTextModesA;
    }
    return &LocationTextModesSC;
}
}   // namespace ns_nsHUDModes_QLocationTextModesA

// @f4 0x140a4f9b0  game/interface/hud/HUDModes.cpp:468
namespace ns_nsHUDModes_QMessagesModesA {
extern unsigned char pMessagesModesA[];
extern void* MessagesModesSC;
extern uint64_t MessagesModesSC_NumHUDModes;
extern uint32_t S55_HUDModes;

void* nsHUDModes_QMessagesModesA()
{
    if ((S55_HUDModes & 1) == 0) {
        MessagesModesSC_NumHUDModes = 21;
        S55_HUDModes |= 1;
        MessagesModesSC = pMessagesModesA;
    }
    return &MessagesModesSC;
}
}   // namespace ns_nsHUDModes_QMessagesModesA

// @f4 0x140a4f9f0  game/interface/hud/HUDModes.cpp:469
namespace ns_nsHUDModes_QPowerArmorGeometryModesA {
extern int PowerArmorGeometryModesSC_NumHUDModes;
extern int PowerArmorGeometryModesSC_ePowerArmorHUDVisibilityRule;
extern int S56_HUDModes;
extern unsigned char pPowerArmorGeometryModesA[];
extern void* PowerArmorGeometryModesSC;

void* nsHUDModes_QPowerArmorGeometryModesA()
{
    if ((S56_HUDModes & 1) == 0)
    {
        PowerArmorGeometryModesSC_NumHUDModes = 9;
        PowerArmorGeometryModesSC_ePowerArmorHUDVisibilityRule = 1;
        S56_HUDModes = S56_HUDModes | 1;
        PowerArmorGeometryModesSC = pPowerArmorGeometryModesA;
    }
    return &PowerArmorGeometryModesSC;
}
}   // namespace ns_nsHUDModes_QPowerArmorGeometryModesA

// @f4 0x140a4fa40  game/interface/hud/HUDModes.cpp:471
namespace ns_nsHUDModes_QQuestUpdateModesA {
extern unsigned char pQuestUpdateModesA[];
extern void* QuestUpdateModesSC;
extern uint64_t QuestUpdateModesSC_NumHUDModes;
extern uint32_t S58_HUDModes;

void* nsHUDModes_QQuestUpdateModesA()
{
    if ((S58_HUDModes & 1) == 0) {
        QuestUpdateModesSC_NumHUDModes = 20;
        S58_HUDModes |= 1;
        QuestUpdateModesSC = pQuestUpdateModesA;
    }
    return &QuestUpdateModesSC;
}
}   // namespace ns_nsHUDModes_QQuestUpdateModesA

// @f4 0x140a4fa80  game/interface/hud/HUDModes.cpp:470
namespace ns_nsHUDModes_QPerkVaultBoyModesA {
extern unsigned char pPerkVaultBoyModesA[];
extern void* PerkVaultBoyModesSC;
extern uint64_t PerkVaultBoyModesSC_NumHUDModes;
extern uint32_t S57_HUDModes;

void* nsHUDModes_QPerkVaultBoyModesA()
{
    if ((S57_HUDModes & 1) == 0) {
        PerkVaultBoyModesSC_NumHUDModes = 20;
        S57_HUDModes |= 1;
        PerkVaultBoyModesSC = pPerkVaultBoyModesA;
    }
    return &PerkVaultBoyModesSC;
}
}   // namespace ns_nsHUDModes_QPerkVaultBoyModesA

// @f4 0x140a4fac0  game/interface/hud/HUDModes.cpp:472
namespace ns_nsHUDModes_QRadiationMeterModesA {
extern int RadiationMeterModesSC_NumHUDModes;
extern int RadiationMeterModesSC_ePowerArmorHUDVisibilityRule;
extern int S59_HUDModes;
extern unsigned char pRadiationMeterModesA[];
extern void* RadiationMeterModesSC;

void* nsHUDModes_QRadiationMeterModesA()
{
    if ((S59_HUDModes & 1) == 0)
    {
        RadiationMeterModesSC_NumHUDModes = 0xa;
        RadiationMeterModesSC_ePowerArmorHUDVisibilityRule = 2;
        S59_HUDModes = S59_HUDModes | 1;
        RadiationMeterModesSC = pRadiationMeterModesA;
    }
    return &RadiationMeterModesSC;
}
}   // namespace ns_nsHUDModes_QRadiationMeterModesA

// @f4 0x140a4fb10  game/interface/hud/HUDModes.cpp:473
namespace ns_nsHUDModes_QActivatePromptModesA {
// Returns the static ten-entry table descriptor, filling it on first use.
// src: reasoned name unknown; kept as the placeholder.

struct HUDModeInitParams {
    void* pValidHUDModes;
    uint64_t count;
};

extern uint32_t S60_HUDModes;              // first-use guard
extern HUDModeInitParams ActivatePromptModesSC;    // the descriptor
extern uint8_t pActivatePromptModesA[];             // the table

HUDModeInitParams* nsHUDModes_QActivatePromptModesA()
{
    if (!(S60_HUDModes & 1)) {
        S60_HUDModes |= 1;
        ActivatePromptModesSC.count = 10;
        ActivatePromptModesSC.pValidHUDModes = pActivatePromptModesA;
    }
    return &ActivatePromptModesSC;
}
}   // namespace ns_nsHUDModes_QActivatePromptModesA

// @f4 0x140a4fb50  game/interface/hud/HUDModes.cpp:474
namespace ns_nsHUDModes_QStealthMeterModesA {
// src: reasoned name. A table and its entry count, built once.
struct HUDModeInitParams {
    const void* pValidHUDModes;  // 00
    uint64_t count;     // 08
};

extern uint32_t S61_HUDModes;          // initialization flags of the view below (bit 0 once built)
extern HUDModeInitParams StealthMeterModesSC;   // the view
extern const char pStealthMeterModesA[];      // the table (0x5  entries)

// src: reasoned name (one instance of a function-local static). Returns the view of the table, building it the
// first time.
HUDModeInitParams* nsHUDModes_QStealthMeterModesA()
{
    if (!(S61_HUDModes & 1)) {
        S61_HUDModes |= 1;
        StealthMeterModesSC.pValidHUDModes = pStealthMeterModesA;
        StealthMeterModesSC.count = 0x5
;
    }
    return &StealthMeterModesSC;
}
}   // namespace ns_nsHUDModes_QStealthMeterModesA

// @f4 0x140a4fb90  game/interface/hud/HUDModes.cpp:475
namespace ns_nsHUDModes_QSubtitlesModesA {
extern unsigned char pSubtitlesModesA[];
extern void* SubtitlesModesSC;
extern uint64_t SubtitlesModesSC_NumHUDModes;
extern uint32_t S62_HUDModes;

void* nsHUDModes_QSubtitlesModesA()
{
    if ((S62_HUDModes & 1) == 0) {
        SubtitlesModesSC_NumHUDModes = 15;
        S62_HUDModes |= 1;
        SubtitlesModesSC = pSubtitlesModesA;
    }
    return &SubtitlesModesSC;
}
}   // namespace ns_nsHUDModes_QSubtitlesModesA

// @f4 0x140a4fbd0  game/interface/hud/HUDModes.cpp:476
namespace ns_nsHUDModes_QTutorialTextModesA {
extern unsigned char pTutorialTextModesA[];
extern void* TutorialTextModesSC;
extern uint64_t TutorialTextModesSC_NumHUDModes;
extern uint32_t S63_HUDModes;

void* nsHUDModes_QTutorialTextModesA()
{
    if ((S63_HUDModes & 1) == 0) {
        TutorialTextModesSC_NumHUDModes = 21;
        S63_HUDModes |= 1;
        TutorialTextModesSC = pTutorialTextModesA;
    }
    return &TutorialTextModesSC;
}
}   // namespace ns_nsHUDModes_QTutorialTextModesA

// @f4 0x140a4fc10  game/interface/hud/HUDModes.cpp:477
namespace ns_nsHUDModes_QVaultBoyConditionImageModesA {
extern int VaultBoyConditionImageModesSC_NumHUDModes;
extern int VaultBoyConditionImageModesSC_ePowerArmorHUDVisibilityRule;
extern int S64_HUDModes;
extern unsigned char pVaultBoyConditionImageModesA[];
extern void* VaultBoyConditionImageModesSC;

void* nsHUDModes_QVaultBoyConditionImageModesA()
{
    if ((S64_HUDModes & 1) == 0)
    {
        VaultBoyConditionImageModesSC_NumHUDModes = 6;
        VaultBoyConditionImageModesSC_ePowerArmorHUDVisibilityRule = 2;
        S64_HUDModes = S64_HUDModes | 1;
        VaultBoyConditionImageModesSC = pVaultBoyConditionImageModesA;
    }
    return &VaultBoyConditionImageModesSC;
}
}   // namespace ns_nsHUDModes_QVaultBoyConditionImageModesA

// @f4 0x140a4fc60  game/interface/hud/HUDModes.cpp:23
namespace ns_HUDMode_QActivateTypeMode {
extern int S2_HUDModes;
extern unsigned char ActivateTypeModeMode[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode();

void* HUDMode_QActivateTypeMode()
{
    if ((S2_HUDModes & 1) == 0)
    {
        S2_HUDModes = S2_HUDModes | 1;
        BSFixedString_ctor_char(ActivateTypeModeMode, "ActivateTypeMode");
        atexit_atonexit(atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode);
    }
    return ActivateTypeModeMode;
}
}   // namespace ns_HUDMode_QActivateTypeMode

// @f4 0x140a4fcc0  game/interface/hud/HUDModes.cpp:24
namespace ns_HUDMode_QAll {
extern int S3_HUDModes;
extern unsigned char AllMode[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_HUDMode_QAll_AllMode();

void* HUDMode_QAll()
{
    if ((S3_HUDModes & 1) == 0)
    {
        S3_HUDModes = S3_HUDModes | 1;
        BSFixedString_ctor_char(AllMode, "All");
        atexit_atonexit(atexit_HUDMode_QAll_AllMode);
    }
    return AllMode;
}
}   // namespace ns_HUDMode_QAll

// @f4 0x140a4fd20  game/interface/hud/HUDModes.cpp:25
namespace ns_HUDMode_QAutoVanity {
extern int S4_HUDModes;
extern unsigned char AutoVanityMode[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_HUDMode_QAutoVanity_AutoVanityMode();

void* HUDMode_QAutoVanity()
{
    if ((S4_HUDModes & 1) == 0)
    {
        S4_HUDModes = S4_HUDModes | 1;
        BSFixedString_ctor_char(AutoVanityMode, "AutoVanity");
        atexit_atonexit(atexit_HUDMode_QAutoVanity_AutoVanityMode);
    }
    return AutoVanityMode;
}
}   // namespace ns_HUDMode_QAutoVanity

// @f4 0x140a4fd80  game/interface/hud/HUDModes.cpp:26
namespace ns_HUDMode_QBookMode {
extern int S5_HUDModes;
extern unsigned char BookModeMode[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_HUDMode_QBookMode_BookModeMode();

void* HUDMode_QBookMode()
{
    if ((S5_HUDModes & 1) == 0)
    {
        S5_HUDModes = S5_HUDModes | 1;
        BSFixedString_ctor_char(BookModeMode, "BookMode");
        atexit_atonexit(atexit_HUDMode_QBookMode_BookModeMode);
    }
    return BookModeMode;
}
}   // namespace ns_HUDMode_QBookMode

// @f4 0x140a4fde0  game/interface/hud/HUDModes.cpp:27
namespace ns_HUDMode_QCharGen_Init {
extern int S6_HUDModes;
extern unsigned char CharGen_InitMode[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_HUDMode_QCharGen_Init_CharGen_InitMode();

void* HUDMode_QCharGen_Init()
{
    if ((S6_HUDModes & 1) == 0)
    {
        S6_HUDModes = S6_HUDModes | 1;
        BSFixedString_ctor_char(CharGen_InitMode, "CharGen_Init");
        atexit_atonexit(atexit_HUDMode_QCharGen_Init_CharGen_InitMode);
    }
    return CharGen_InitMode;
}
}   // namespace ns_HUDMode_QCharGen_Init

// @f4 0x140a4fe40  game/interface/hud/HUDModes.cpp:28
namespace ns_HUDMode_QCharGen_WalkingToVault {
extern int S7_HUDModes;
extern unsigned char CharGen_WalkingToVaultMode[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_HUDMode_QCharGen_WalkingToVault_CharGen_WalkingToVaultMode();

void* HUDMode_QCharGen_WalkingToVault()
{
    if ((S7_HUDModes & 1) == 0)
    {
        S7_HUDModes = S7_HUDModes | 1;
        BSFixedString_ctor_char(CharGen_WalkingToVaultMode, "CharGen_WalkingToVault");
        atexit_atonexit(atexit_HUDMode_QCharGen_WalkingToVault_CharGen_WalkingToVaultMode);
    }
    return CharGen_WalkingToVaultMode;
}
}   // namespace ns_HUDMode_QCharGen_WalkingToVault

// @f4 0x140a4fea0  game/interface/hud/HUDModes.cpp:29
namespace ns_HUDMode_QContainerMode {
extern int S8_HUDModes;
extern unsigned char ContainerModeMode[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_HUDMode_QContainerMode_ContainerModeMode();

void* HUDMode_QContainerMode()
{
    if ((S8_HUDModes & 1) == 0)
    {
        S8_HUDModes = S8_HUDModes | 1;
        BSFixedString_ctor_char(ContainerModeMode, "ContainerMode");
        atexit_atonexit(atexit_HUDMode_QContainerMode_ContainerModeMode);
    }
    return ContainerModeMode;
}
}   // namespace ns_HUDMode_QContainerMode

// @f4 0x140a4ff00  game/interface/hud/HUDModes.cpp:30
namespace ns_HUDMode_QDialogueCameraMode {
extern int S9_HUDModes;
extern unsigned char DialogueCameraModeMode[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_HUDMode_QDialogueCameraMode_DialogueCameraModeMode();

void* HUDMode_QDialogueCameraMode()
{
    if ((S9_HUDModes & 1) == 0)
    {
        S9_HUDModes = S9_HUDModes | 1;
        BSFixedString_ctor_char(DialogueCameraModeMode, "DialogueCameraMode");
        atexit_atonexit(atexit_HUDMode_QDialogueCameraMode_DialogueCameraModeMode);
    }
    return DialogueCameraModeMode;
}
}   // namespace ns_HUDMode_QDialogueCameraMode

// @f4 0x140a4ff60  game/interface/hud/HUDModes.cpp:31
namespace ns_HUDMode_QDialogueMode {
extern int S10_HUDModes;
extern unsigned char DialogueModeMode[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_HUDMode_QDialogueMode_DialogueModeMode();

void* HUDMode_QDialogueMode()
{
    if ((S10_HUDModes & 1) == 0)
    {
        S10_HUDModes = S10_HUDModes | 1;
        BSFixedString_ctor_char(DialogueModeMode, "DialogueMode");
        atexit_atonexit(atexit_HUDMode_QDialogueMode_DialogueModeMode);
    }
    return DialogueModeMode;
}
}   // namespace ns_HUDMode_QDialogueMode

// @f4 0x140a4ffc0  game/interface/hud/HUDModes.cpp:32
namespace ns_HUDMode_QFavor {
extern int S11_HUDModes;
extern unsigned char FavorMode[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_HUDMode_QFavor_FavorMode();

void* HUDMode_QFavor()
{
    if ((S11_HUDModes & 1) == 0)
    {
        S11_HUDModes = S11_HUDModes | 1;
        BSFixedString_ctor_char(FavorMode, "Favor");
        atexit_atonexit(atexit_HUDMode_QFavor_FavorMode);
    }
    return FavorMode;
}
}   // namespace ns_HUDMode_QFavor

// @f4 0x140a50020  game/interface/hud/HUDModes.cpp:33
namespace ns_HUDMode_QFurnitureEnterExit {
extern int S12_HUDModes;
extern unsigned char FurnitureEnterExitMode[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_HUDMode_QFurnitureEnterExit_FurnitureEnterExitMode();

void* HUDMode_QFurnitureEnterExit()
{
    if ((S12_HUDModes & 1) == 0)
    {
        S12_HUDModes = S12_HUDModes | 1;
        BSFixedString_ctor_char(FurnitureEnterExitMode, "FurnitureEnterExit");
        atexit_atonexit(atexit_HUDMode_QFurnitureEnterExit_FurnitureEnterExitMode);
    }
    return FurnitureEnterExitMode;
}
}   // namespace ns_HUDMode_QFurnitureEnterExit

// @f4 0x140a50080  game/interface/hud/HUDModes.cpp:34
namespace ns_HUDMode_QHolotape {
extern int S13_HUDModes;
extern unsigned char HolotapeMode[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_HUDMode_QHolotape_HolotapeMode();

void* HUDMode_QHolotape()
{
    if ((S13_HUDModes & 1) == 0)
    {
        S13_HUDModes = S13_HUDModes | 1;
        BSFixedString_ctor_char(HolotapeMode, "Holotape");
        atexit_atonexit(atexit_HUDMode_QHolotape_HolotapeMode);
    }
    return HolotapeMode;
}
}   // namespace ns_HUDMode_QHolotape

// @f4 0x140a500e0  game/interface/hud/HUDModes.cpp:36
namespace ns_HUDMode_QInsideMemory {
extern int S15_HUDModes;
extern unsigned char InsideMemoryMode[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_HUDMode_QInsideMemory_InsideMemoryMode();

void* HUDMode_QInsideMemory()
{
    if ((S15_HUDModes & 1) == 0)
    {
        S15_HUDModes = S15_HUDModes | 1;
        BSFixedString_ctor_char(InsideMemoryMode, "InsideMemory");
        atexit_atonexit(atexit_HUDMode_QInsideMemory_InsideMemoryMode);
    }
    return InsideMemoryMode;
}
}   // namespace ns_HUDMode_QInsideMemory

// @f4 0x140a50140  game/interface/hud/HUDModes.cpp:35
namespace ns_HUDMode_QInspectMode {
extern int S14_HUDModes;
extern unsigned char InspectModeMode[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_HUDMode_QInspectMode_InspectModeMode();

void* HUDMode_QInspectMode()
{
    if ((S14_HUDModes & 1) == 0)
    {
        S14_HUDModes = S14_HUDModes | 1;
        BSFixedString_ctor_char(InspectModeMode, "InspectMode");
        atexit_atonexit(atexit_HUDMode_QInspectMode_InspectModeMode);
    }
    return InspectModeMode;
}
}   // namespace ns_HUDMode_QInspectMode

// @f4 0x140a501a0  game/interface/hud/HUDModes.cpp:37
namespace ns_HUDMode_QIronSights {
extern int S16_HUDModes;
extern unsigned char IronSightsMode[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_HUDMode_QIronSights_IronSightsMode();

void* HUDMode_QIronSights()
{
    if ((S16_HUDModes & 1) == 0)
    {
        S16_HUDModes = S16_HUDModes | 1;
        BSFixedString_ctor_char(IronSightsMode, "IronSights");
        atexit_atonexit(atexit_HUDMode_QIronSights_IronSightsMode);
    }
    return IronSightsMode;
}
}   // namespace ns_HUDMode_QIronSights

// @f4 0x140a50200  game/interface/hud/HUDModes.cpp:38
namespace ns_HUDMode_QLoading {
extern int S17_HUDModes;
extern unsigned char LoadingMode[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_HUDMode_QLoading_LoadingMode();

void* HUDMode_QLoading()
{
    if ((S17_HUDModes & 1) == 0)
    {
        S17_HUDModes = S17_HUDModes | 1;
        BSFixedString_ctor_char(LoadingMode, "Loading");
        atexit_atonexit(atexit_HUDMode_QLoading_LoadingMode);
    }
    return LoadingMode;
}
}   // namespace ns_HUDMode_QLoading

// @f4 0x140a50260  game/interface/hud/HUDModes.cpp:39
namespace ns_HUDMode_QLockpickingMode {
extern int S18_HUDModes;
extern unsigned char LockpickingModeMode[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_HUDMode_QLockpickingMode_LockpickingModeMode();

void* HUDMode_QLockpickingMode()
{
    if ((S18_HUDModes & 1) == 0)
    {
        S18_HUDModes = S18_HUDModes | 1;
        BSFixedString_ctor_char(LockpickingModeMode, "LockpickingMode");
        atexit_atonexit(atexit_HUDMode_QLockpickingMode_LockpickingModeMode);
    }
    return LockpickingModeMode;
}
}   // namespace ns_HUDMode_QLockpickingMode

// @f4 0x140a502c0  game/interface/hud/HUDModes.cpp:40
namespace ns_HUDMode_QLooksMenu {
extern int S19_HUDModes;
extern unsigned char LooksMenuMode[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_HUDMode_QLooksMenu_LooksMenuMode();

void* HUDMode_QLooksMenu()
{
    if ((S19_HUDModes & 1) == 0)
    {
        S19_HUDModes = S19_HUDModes | 1;
        BSFixedString_ctor_char(LooksMenuMode, "LooksMenu");
        atexit_atonexit(atexit_HUDMode_QLooksMenu_LooksMenuMode);
    }
    return LooksMenuMode;
}
}   // namespace ns_HUDMode_QLooksMenu

// @f4 0x140a50320  game/interface/hud/HUDModes.cpp:41
namespace ns_HUDMode_QMessageMode {
extern uint32_t S20_HUDModes;
extern FixedString MessageModeMode;

void BSFixedString_ctor_char(FixedString* string, const char* text);
int atexit_atonexit(void (*function)());
void atexit_HUDMode_QMessageMode_MessageModeMode();

// The "MessageMode" name, built on first use and released at exit.
const FixedString* HUDMode_QMessageMode()
{
    if (!(S20_HUDModes & 1))
    {
        S20_HUDModes |= 1;
        BSFixedString_ctor_char(&MessageModeMode, "MessageMode");
        atexit_atonexit(atexit_HUDMode_QMessageMode_MessageModeMode);
    }
    return &MessageModeMode;
}
}   // namespace ns_HUDMode_QMessageMode

// @f4 0x140a50380  game/interface/hud/HUDModes.cpp:42
namespace ns_HUDMode_QMovementDisabled {
extern int S21_HUDModes;
extern unsigned char MovementDisabledMode[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_HUDMode_QMovementDisabled_MovementDisabledMode();

void* HUDMode_QMovementDisabled()
{
    if ((S21_HUDModes & 1) == 0)
    {
        S21_HUDModes = S21_HUDModes | 1;
        BSFixedString_ctor_char(MovementDisabledMode, "MovementDisabled");
        atexit_atonexit(atexit_HUDMode_QMovementDisabled_MovementDisabledMode);
    }
    return MovementDisabledMode;
}
}   // namespace ns_HUDMode_QMovementDisabled

// @f4 0x140a503e0  game/interface/hud/HUDModes.cpp:43
namespace ns_HUDMode_QNone {
extern int S22_HUDModes;
extern unsigned char NoneMode[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_HUDMode_QNone_NoneMode();

void* HUDMode_QNone()
{
    if ((S22_HUDModes & 1) == 0)
    {
        S22_HUDModes = S22_HUDModes | 1;
        BSFixedString_ctor_char(NoneMode, "None");
        atexit_atonexit(atexit_HUDMode_QNone_NoneMode);
    }
    return NoneMode;
}
}   // namespace ns_HUDMode_QNone

// @f4 0x140a50440  game/interface/hud/HUDModes.cpp:44
namespace ns_HUDMode_QPauseMode {
extern int S23_HUDModes;
extern unsigned char PauseModeMode[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_HUDMode_QPauseMode_PauseModeMode();

void* HUDMode_QPauseMode()
{
    if ((S23_HUDModes & 1) == 0)
    {
        S23_HUDModes = S23_HUDModes | 1;
        BSFixedString_ctor_char(PauseModeMode, "PauseMode");
        atexit_atonexit(atexit_HUDMode_QPauseMode_PauseModeMode);
    }
    return PauseModeMode;
}
}   // namespace ns_HUDMode_QPauseMode

// @f4 0x140a504a0  game/interface/hud/HUDModes.cpp:45
namespace ns_HUDMode_QPipboy {
extern int S24_HUDModes;
extern unsigned char PipboyMode[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_HUDMode_QPipboy_PipboyMode();

void* HUDMode_QPipboy()
{
    if ((S24_HUDModes & 1) == 0)
    {
        S24_HUDModes = S24_HUDModes | 1;
        BSFixedString_ctor_char(PipboyMode, "Pipboy");
        atexit_atonexit(atexit_HUDMode_QPipboy_PipboyMode);
    }
    return PipboyMode;
}
}   // namespace ns_HUDMode_QPipboy

// @f4 0x140a50500  game/interface/hud/HUDModes.cpp:46
namespace ns_HUDMode_QPowerArmor {
extern int S25_HUDModes;
extern unsigned char PowerArmorMode[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_HUDMode_QPowerArmor_PowerArmorMode();

void* HUDMode_QPowerArmor()
{
    if ((S25_HUDModes & 1) == 0)
    {
        S25_HUDModes = S25_HUDModes | 1;
        BSFixedString_ctor_char(PowerArmorMode, "PowerArmor");
        atexit_atonexit(atexit_HUDMode_QPowerArmor_PowerArmorMode);
    }
    return PowerArmorMode;
}
}   // namespace ns_HUDMode_QPowerArmor

// @f4 0x140a50560  game/interface/hud/HUDModes.cpp:47
namespace ns_HUDMode_QScopeMenu {
extern int S26_HUDModes;
extern unsigned char ScopeMenuMode[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_HUDMode_QScopeMenu_ScopeMenuMode();

void* HUDMode_QScopeMenu()
{
    if ((S26_HUDModes & 1) == 0)
    {
        S26_HUDModes = S26_HUDModes | 1;
        BSFixedString_ctor_char(ScopeMenuMode, "ScopeMenu");
        atexit_atonexit(atexit_HUDMode_QScopeMenu_ScopeMenuMode);
    }
    return ScopeMenuMode;
}
}   // namespace ns_HUDMode_QScopeMenu

// @f4 0x140a505c0  game/interface/hud/HUDModes.cpp:48
namespace ns_HUDMode_QSitWaitMode {
extern int S27_HUDModes;
extern unsigned char SitWaitModeMode[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_HUDMode_QSitWaitMode_SitWaitModeMode();

void* HUDMode_QSitWaitMode()
{
    if ((S27_HUDModes & 1) == 0)
    {
        S27_HUDModes = S27_HUDModes | 1;
        BSFixedString_ctor_char(SitWaitModeMode, "SitWaitMode");
        atexit_atonexit(atexit_HUDMode_QSitWaitMode_SitWaitModeMode);
    }
    return SitWaitModeMode;
}
}   // namespace ns_HUDMode_QSitWaitMode

// @f4 0x140a50620  game/interface/hud/HUDModes.cpp:49
namespace ns_HUDMode_QSleepWaitMode {
extern int S28_HUDModes;
extern unsigned char SleepWaitModeMode[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_HUDMode_QSleepWaitMode_SleepWaitModeMode();

void* HUDMode_QSleepWaitMode()
{
    if ((S28_HUDModes & 1) == 0)
    {
        S28_HUDModes = S28_HUDModes | 1;
        BSFixedString_ctor_char(SleepWaitModeMode, "SleepWaitMode");
        atexit_atonexit(atexit_HUDMode_QSleepWaitMode_SleepWaitModeMode);
    }
    return SleepWaitModeMode;
}
}   // namespace ns_HUDMode_QSleepWaitMode

// @f4 0x140a50680  game/interface/hud/HUDModes.cpp:50
namespace ns_HUDMode_QSpecialMode {
extern int S29_HUDModes;
extern unsigned char SpecialModeMode[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_HUDMode_QSpecialMode_SpecialModeMode();

void* HUDMode_QSpecialMode()
{
    if ((S29_HUDModes & 1) == 0)
    {
        S29_HUDModes = S29_HUDModes | 1;
        BSFixedString_ctor_char(SpecialModeMode, "SpecialMode");
        atexit_atonexit(atexit_HUDMode_QSpecialMode_SpecialModeMode);
    }
    return SpecialModeMode;
}
}   // namespace ns_HUDMode_QSpecialMode

// @f4 0x140a506e0  game/interface/hud/HUDModes.cpp:51
namespace ns_HUDMode_QTerminalMode {
extern int S30_HUDModes;
extern unsigned char TerminalModeMode[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_HUDMode_QTerminalMode_TerminalModeMode();

void* HUDMode_QTerminalMode()
{
    if ((S30_HUDModes & 1) == 0)
    {
        S30_HUDModes = S30_HUDModes | 1;
        BSFixedString_ctor_char(TerminalModeMode, "TerminalMode");
        atexit_atonexit(atexit_HUDMode_QTerminalMode_TerminalModeMode);
    }
    return TerminalModeMode;
}
}   // namespace ns_HUDMode_QTerminalMode

// @f4 0x140a50740  game/interface/hud/HUDModes.cpp:52
namespace ns_HUDMode_QVATS {
extern int S31_HUDModes;
extern unsigned char VATSMode[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_HUDMode_QVATS_VATSMode();

void* HUDMode_QVATS()
{
    if ((S31_HUDModes & 1) == 0)
    {
        S31_HUDModes = S31_HUDModes | 1;
        BSFixedString_ctor_char(VATSMode, "VATS");
        atexit_atonexit(atexit_HUDMode_QVATS_VATSMode);
    }
    return VATSMode;
}
}   // namespace ns_HUDMode_QVATS

// @f4 0x140a507a0  game/interface/hud/HUDModes.cpp:53
namespace ns_HUDMode_QVATSPlayback {
extern int S32_HUDModes;
extern unsigned char VATSPlaybackMode[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_HUDMode_QVATSPlayback_VATSPlaybackMode();

void* HUDMode_QVATSPlayback()
{
    if ((S32_HUDModes & 1) == 0)
    {
        S32_HUDModes = S32_HUDModes | 1;
        BSFixedString_ctor_char(VATSPlaybackMode, "VATSPlayback");
        atexit_atonexit(atexit_HUDMode_QVATSPlayback_VATSPlaybackMode);
    }
    return VATSPlaybackMode;
}
}   // namespace ns_HUDMode_QVATSPlayback

// @f4 0x140a50800  game/interface/hud/HUDModes.cpp:54
namespace ns_HUDMode_QVertibirdMode {
extern int S33_HUDModes;
extern unsigned char VertibirdModeMode[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_HUDMode_QVertibirdMode_VertibirdModeMode();

void* HUDMode_QVertibirdMode()
{
    if ((S33_HUDModes & 1) == 0)
    {
        S33_HUDModes = S33_HUDModes | 1;
        BSFixedString_ctor_char(VertibirdModeMode, "VertibirdMode");
        atexit_atonexit(atexit_HUDMode_QVertibirdMode_VertibirdModeMode);
    }
    return VertibirdModeMode;
}
}   // namespace ns_HUDMode_QVertibirdMode

// @f4 0x140a50860  game/interface/hud/HUDModes.cpp:55
namespace ns_HUDMode_QWorkshopMode {
extern int S34_HUDModes;
extern unsigned char WorkshopModeMode[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_HUDMode_QWorkshopMode_WorkshopModeMode();

void* HUDMode_QWorkshopMode()
{
    if ((S34_HUDModes & 1) == 0)
    {
        S34_HUDModes = S34_HUDModes | 1;
        BSFixedString_ctor_char(WorkshopModeMode, "WorkshopMode");
        atexit_atonexit(atexit_HUDMode_QWorkshopMode_WorkshopModeMode);
    }
    return WorkshopModeMode;
}
}   // namespace ns_HUDMode_QWorkshopMode

// @f4 0x140a508c0  game/interface/hud/HUDModes.cpp:56
namespace ns_HUDMode_QWorkshopCaravanMode {
extern int S35_HUDModes;
extern unsigned char WorkshopCaravanModeMode[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_HUDMode_QWorkshopCaravanMode_WorkshopCaravanModeMode();

void* HUDMode_QWorkshopCaravanMode()
{
    if ((S35_HUDModes & 1) == 0)
    {
        S35_HUDModes = S35_HUDModes | 1;
        BSFixedString_ctor_char(WorkshopCaravanModeMode, "WorkshopCaravanMode");
        atexit_atonexit(atexit_HUDMode_QWorkshopCaravanMode_WorkshopCaravanModeMode);
    }
    return WorkshopCaravanModeMode;
}
}   // namespace ns_HUDMode_QWorkshopCaravanMode

// @f4 0x140a50920  game/interface/hud/HUDModes.cpp:57
namespace ns_HUDMode_QEndingVideo {
extern int S36_HUDModes;
extern unsigned char EndingVideoMode[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_HUDMode_QEndingVideo_EndingVideoMode();

void* HUDMode_QEndingVideo()
{
    if ((S36_HUDModes & 1) == 0)
    {
        S36_HUDModes = S36_HUDModes | 1;
        BSFixedString_ctor_char(EndingVideoMode, "EndingVideo");
        atexit_atonexit(atexit_HUDMode_QEndingVideo_EndingVideoMode);
    }
    return EndingVideoMode;
}
}   // namespace ns_HUDMode_QEndingVideo

// @f4 0x140a50980  game/interface/hud/HUDModes.cpp:58
namespace ns_HUDMode_QInvalid {
extern int S37_HUDModes;
extern unsigned char InvalidMode[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_HUDMode_QInvalid_InvalidMode();

void* HUDMode_QInvalid()
{
    if ((S37_HUDModes & 1) == 0)
    {
        S37_HUDModes = S37_HUDModes | 1;
        BSFixedString_ctor_char(InvalidMode, "Invalid");
        atexit_atonexit(atexit_HUDMode_QInvalid_InvalidMode);
    }
    return InvalidMode;
}
}   // namespace ns_HUDMode_QInvalid

// @f4 0x140a509f0  bscore/BSTArray.inl:56
namespace ns_BSTArray_HUDModeType_BSTArrayHeapAllocator_ctor_uint {
// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_HUDModeType_BSTArrayHeapAllocator_ctor_uint(PointerEntryArray* array, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, aiReserveSize, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTArray_HUDModeType_BSTArrayHeapAllocator_ctor_uint

// @f4 0x140a50a50  bscore/BSTArray.inl:43
namespace ns_BSTArray_HUDModeType_BSTArrayHeapAllocator_ctor_HUDModes {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_HUDModeType_BSTArrayHeapAllocator_ctor_HUDModes(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_HUDModeType_BSTArrayHeapAllocator_ctor_HUDModes

// @f4 0x140a50a80  game/interface/hud/HUDModes.h:33
namespace ns_HUDModeType_ctor_HUDModes {
void BSFixedString_ctor_2(void* apThis);

void* HUDModeType_ctor_HUDModes(void* apThis)
{
	BSFixedString_ctor_2(apThis);
	return apThis;
}
}   // namespace ns_HUDModeType_ctor_HUDModes

// @f4 0x140a50aa0  game/interface/hud/HUDModes.h:32
namespace ns_HUDModeType_ctor_char {
void BSFixedString_ctor_char(void*);

void* HUDModeType_ctor_char(void* apArg1)
{
    BSFixedString_ctor_char(apArg1);
    return apArg1;
}
}   // namespace ns_HUDModeType_ctor_char

// @f4 0x140a50b40  bscore/BSTArray.inl:731
namespace ns_BSTArray_HUDModeType_BSTArrayHeapAllocator_AddUninitialized {
struct HUDModeType;  // HUDModeType

// BSTArray<HUDModeType, BSTArrayHeapAllocator>
struct HUDModeTypeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HUDModeTypeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(HUDModeType) */);
}
}   // namespace ns_BSTArray_HUDModeType_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140a50b90  bscore/BSTArray.inl:1486
namespace ns_BSTArray_HUDModeType_BSTArrayHeapAllocator_InitialReserve {
// A BSTArray on the engine heap, seen as its allocator and base parts.
struct HeapArrayParts {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTArray<T>::reserve, one instance of the template). Makes room for count items of 0x8 bytes
// through a temporary heap-allocator functor.
void BSTArray_HUDModeType_BSTArrayHeapAllocator_InitialReserve(HeapArrayParts* array, uint32_t aiReserveSize)
{
    BSTArrayBase_InitialReserve(&array->base, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array->allocator), aiReserveSize, 0x8);
}
}   // namespace ns_BSTArray_HUDModeType_BSTArrayHeapAllocator_InitialReserve

// @f4 0x140a50be0  bscore/BSTArray.inl:451
namespace ns_BSTArray_HUDModeType_BSTArrayHeapAllocator_SetAllocSize {
// A BSTArray on the engine heap (allocator first, then the count).
struct HeapArrayForResize : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity,
                   uint32_t count, uint32_t itemSize);  // sets the capacity for count items

// src: reasoned name (one instance of a BSTArray template). Passes the current capacity and the wanted count of
// 0x8-byte items to 0x141b10f40 with a heap-allocator functor.
void BSTArray_HUDModeType_BSTArrayHeapAllocator_SetAllocSize(HeapArrayForResize* array, uint32_t aiAllocSize)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    BSTArrayBase_SetAllocSize(&(*array), allocator, capacity, aiAllocSize, 0x8);
}
}   // namespace ns_BSTArray_HUDModeType_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x142a7b0b0  game/interface/hud/HUDModes.cpp:169
namespace ns_init_pActivatePromptModesA {

extern FixedString* BSFixedString_ctor_char(FixedString* result, const char* name);
extern FixedString* BSFixedString_ctor_2(FixedString* result, const FixedString* source);
extern int atexit_atonexit(void (*callback)());
extern void atexit_pActivatePromptModesA();
extern FixedString pActivatePromptModesA[10];

extern FixedString AllMode;
extern unsigned S3_HUDModes;
extern void atexit_HUDMode_QAll_AllMode();

extern FixedString ActivateTypeModeMode;
extern unsigned S2_HUDModes;
extern void atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode();

extern FixedString SitWaitModeMode;
extern unsigned S27_HUDModes;
extern void atexit_HUDMode_QSitWaitMode_SitWaitModeMode();

extern FixedString VertibirdModeMode;
extern unsigned S33_HUDModes;
extern void atexit_HUDMode_QVertibirdMode_VertibirdModeMode();

extern FixedString PowerArmorMode;
extern unsigned S25_HUDModes;
extern void atexit_HUDMode_QPowerArmor_PowerArmorMode();

extern FixedString IronSightsMode;
extern unsigned S16_HUDModes;
extern void atexit_HUDMode_QIronSights_IronSightsMode();

extern FixedString ScopeMenuMode;
extern unsigned S26_HUDModes;
extern void atexit_HUDMode_QScopeMenu_ScopeMenuMode();

extern FixedString CharGen_InitMode;
extern unsigned S6_HUDModes;
extern void atexit_HUDMode_QCharGen_Init_CharGen_InitMode();

extern FixedString CharGen_WalkingToVaultMode;
extern unsigned S7_HUDModes;
extern void atexit_HUDMode_QCharGen_WalkingToVault_CharGen_WalkingToVaultMode();

extern FixedString InsideMemoryMode;
extern unsigned S15_HUDModes;
extern void atexit_HUDMode_QInsideMemory_InsideMemoryMode();

void init_pActivatePromptModesA()
{
    if (!(S3_HUDModes & 1)) {
        S3_HUDModes |= 1;
        BSFixedString_ctor_char(&AllMode, "All");
        atexit_atonexit(atexit_HUDMode_QAll_AllMode);
    }
    BSFixedString_ctor_2(&pActivatePromptModesA[0], &AllMode);

    if (!(S2_HUDModes & 1)) {
        S2_HUDModes |= 1;
        BSFixedString_ctor_char(&ActivateTypeModeMode, "ActivateTypeMode");
        atexit_atonexit(atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode);
    }
    BSFixedString_ctor_2(&pActivatePromptModesA[1], &ActivateTypeModeMode);

    if (!(S27_HUDModes & 1)) {
        S27_HUDModes |= 1;
        BSFixedString_ctor_char(&SitWaitModeMode, "SitWaitMode");
        atexit_atonexit(atexit_HUDMode_QSitWaitMode_SitWaitModeMode);
    }
    BSFixedString_ctor_2(&pActivatePromptModesA[2], &SitWaitModeMode);

    if (!(S33_HUDModes & 1)) {
        S33_HUDModes |= 1;
        BSFixedString_ctor_char(&VertibirdModeMode, "VertibirdMode");
        atexit_atonexit(atexit_HUDMode_QVertibirdMode_VertibirdModeMode);
    }
    BSFixedString_ctor_2(&pActivatePromptModesA[3], &VertibirdModeMode);

    if (!(S25_HUDModes & 1)) {
        S25_HUDModes |= 1;
        BSFixedString_ctor_char(&PowerArmorMode, "PowerArmor");
        atexit_atonexit(atexit_HUDMode_QPowerArmor_PowerArmorMode);
    }
    BSFixedString_ctor_2(&pActivatePromptModesA[4], &PowerArmorMode);

    if (!(S16_HUDModes & 1)) {
        S16_HUDModes |= 1;
        BSFixedString_ctor_char(&IronSightsMode, "IronSights");
        atexit_atonexit(atexit_HUDMode_QIronSights_IronSightsMode);
    }
    BSFixedString_ctor_2(&pActivatePromptModesA[5], &IronSightsMode);

    if (!(S26_HUDModes & 1)) {
        S26_HUDModes |= 1;
        BSFixedString_ctor_char(&ScopeMenuMode, "ScopeMenu");
        atexit_atonexit(atexit_HUDMode_QScopeMenu_ScopeMenuMode);
    }
    BSFixedString_ctor_2(&pActivatePromptModesA[6], &ScopeMenuMode);

    if (!(S6_HUDModes & 1)) {
        S6_HUDModes |= 1;
        BSFixedString_ctor_char(&CharGen_InitMode, "CharGen_Init");
        atexit_atonexit(atexit_HUDMode_QCharGen_Init_CharGen_InitMode);
    }
    BSFixedString_ctor_2(&pActivatePromptModesA[7], &CharGen_InitMode);

    if (!(S7_HUDModes & 1)) {
        S7_HUDModes |= 1;
        BSFixedString_ctor_char(&CharGen_WalkingToVaultMode, "CharGen_WalkingToVault");
        atexit_atonexit(atexit_HUDMode_QCharGen_WalkingToVault_CharGen_WalkingToVaultMode);
    }
    BSFixedString_ctor_2(&pActivatePromptModesA[8], &CharGen_WalkingToVaultMode);

    if (!(S15_HUDModes & 1)) {
        S15_HUDModes |= 1;
        BSFixedString_ctor_char(&InsideMemoryMode, "InsideMemory");
        atexit_atonexit(atexit_HUDMode_QInsideMemory_InsideMemoryMode);
    }
    BSFixedString_ctor_2(&pActivatePromptModesA[9], &InsideMemoryMode);

    atexit_atonexit(atexit_pActivatePromptModesA);
}
}   // namespace ns_init_pActivatePromptModesA

// @f4 0x142a7b380  game/interface/hud/HUDModes.cpp:303
namespace ns_init_pActiveEffectsWidgetModesA {

extern FixedString* BSFixedString_ctor_char(FixedString* result, const char* name);
extern FixedString* BSFixedString_ctor_2(FixedString* result, const FixedString* source);
extern int atexit_atonexit(void (*callback)());
extern void atexit_pActiveEffectsWidgetModesA();
extern FixedString pActiveEffectsWidgetModesA[9];

extern FixedString ActivateTypeModeMode;
extern unsigned S2_HUDModes;
extern void atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode();

extern FixedString AllMode;
extern unsigned S3_HUDModes;
extern void atexit_HUDMode_QAll_AllMode();

extern FixedString DialogueModeMode;
extern unsigned S10_HUDModes;
extern void atexit_HUDMode_QDialogueMode_DialogueModeMode();

extern FixedString IronSightsMode;
extern unsigned S16_HUDModes;
extern void atexit_HUDMode_QIronSights_IronSightsMode();

extern FixedString PowerArmorMode;
extern unsigned S25_HUDModes;
extern void atexit_HUDMode_QPowerArmor_PowerArmorMode();

extern FixedString ScopeMenuMode;
extern unsigned S26_HUDModes;
extern void atexit_HUDMode_QScopeMenu_ScopeMenuMode();

extern FixedString SitWaitModeMode;
extern unsigned S27_HUDModes;
extern void atexit_HUDMode_QSitWaitMode_SitWaitModeMode();

extern FixedString VATSMode;
extern unsigned S31_HUDModes;
extern void atexit_HUDMode_QVATS_VATSMode();

extern FixedString VertibirdModeMode;
extern unsigned S33_HUDModes;
extern void atexit_HUDMode_QVertibirdMode_VertibirdModeMode();

void init_pActiveEffectsWidgetModesA()
{
    if (!(S2_HUDModes & 1)) {
        S2_HUDModes |= 1;
        BSFixedString_ctor_char(&ActivateTypeModeMode, "ActivateTypeMode");
        atexit_atonexit(atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode);
    }
    BSFixedString_ctor_2(&pActiveEffectsWidgetModesA[0], &ActivateTypeModeMode);

    if (!(S3_HUDModes & 1)) {
        S3_HUDModes |= 1;
        BSFixedString_ctor_char(&AllMode, "All");
        atexit_atonexit(atexit_HUDMode_QAll_AllMode);
    }
    BSFixedString_ctor_2(&pActiveEffectsWidgetModesA[1], &AllMode);

    if (!(S10_HUDModes & 1)) {
        S10_HUDModes |= 1;
        BSFixedString_ctor_char(&DialogueModeMode, "DialogueMode");
        atexit_atonexit(atexit_HUDMode_QDialogueMode_DialogueModeMode);
    }
    BSFixedString_ctor_2(&pActiveEffectsWidgetModesA[2], &DialogueModeMode);

    if (!(S16_HUDModes & 1)) {
        S16_HUDModes |= 1;
        BSFixedString_ctor_char(&IronSightsMode, "IronSights");
        atexit_atonexit(atexit_HUDMode_QIronSights_IronSightsMode);
    }
    BSFixedString_ctor_2(&pActiveEffectsWidgetModesA[3], &IronSightsMode);

    if (!(S25_HUDModes & 1)) {
        S25_HUDModes |= 1;
        BSFixedString_ctor_char(&PowerArmorMode, "PowerArmor");
        atexit_atonexit(atexit_HUDMode_QPowerArmor_PowerArmorMode);
    }
    BSFixedString_ctor_2(&pActiveEffectsWidgetModesA[4], &PowerArmorMode);

    if (!(S26_HUDModes & 1)) {
        S26_HUDModes |= 1;
        BSFixedString_ctor_char(&ScopeMenuMode, "ScopeMenu");
        atexit_atonexit(atexit_HUDMode_QScopeMenu_ScopeMenuMode);
    }
    BSFixedString_ctor_2(&pActiveEffectsWidgetModesA[5], &ScopeMenuMode);

    if (!(S27_HUDModes & 1)) {
        S27_HUDModes |= 1;
        BSFixedString_ctor_char(&SitWaitModeMode, "SitWaitMode");
        atexit_atonexit(atexit_HUDMode_QSitWaitMode_SitWaitModeMode);
    }
    BSFixedString_ctor_2(&pActiveEffectsWidgetModesA[6], &SitWaitModeMode);

    if (!(S31_HUDModes & 1)) {
        S31_HUDModes |= 1;
        BSFixedString_ctor_char(&VATSMode, "VATS");
        atexit_atonexit(atexit_HUDMode_QVATS_VATSMode);
    }
    BSFixedString_ctor_2(&pActiveEffectsWidgetModesA[7], &VATSMode);

    if (!(S33_HUDModes & 1)) {
        S33_HUDModes |= 1;
        BSFixedString_ctor_char(&VertibirdModeMode, "VertibirdMode");
        atexit_atonexit(atexit_HUDMode_QVertibirdMode_VertibirdModeMode);
    }
    BSFixedString_ctor_2(&pActiveEffectsWidgetModesA[8], &VertibirdModeMode);

    atexit_atonexit(atexit_pActiveEffectsWidgetModesA);
}
}   // namespace ns_init_pActiveEffectsWidgetModesA

// @f4 0x142a7b610  game/interface/hud/HUDModes.cpp:316
namespace ns_init_pAmmoTextModesA {

extern FixedString* BSFixedString_ctor_char(FixedString* result, const char* name);
extern FixedString* BSFixedString_ctor_2(FixedString* result, const FixedString* source);
extern int atexit_atonexit(void (*callback)());
extern void atexit_pAmmoTextModesA();
extern FixedString pAmmoTextModesA[8];

extern FixedString ActivateTypeModeMode;
extern unsigned S2_HUDModes;
extern void atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode();

extern FixedString AllMode;
extern unsigned S3_HUDModes;
extern void atexit_HUDMode_QAll_AllMode();

extern FixedString DialogueModeMode;
extern unsigned S10_HUDModes;
extern void atexit_HUDMode_QDialogueMode_DialogueModeMode();

extern FixedString IronSightsMode;
extern unsigned S16_HUDModes;
extern void atexit_HUDMode_QIronSights_IronSightsMode();

extern FixedString ScopeMenuMode;
extern unsigned S26_HUDModes;
extern void atexit_HUDMode_QScopeMenu_ScopeMenuMode();

extern FixedString SitWaitModeMode;
extern unsigned S27_HUDModes;
extern void atexit_HUDMode_QSitWaitMode_SitWaitModeMode();

extern FixedString VATSMode;
extern unsigned S31_HUDModes;
extern void atexit_HUDMode_QVATS_VATSMode();

extern FixedString VertibirdModeMode;
extern unsigned S33_HUDModes;
extern void atexit_HUDMode_QVertibirdMode_VertibirdModeMode();

void init_pAmmoTextModesA()
{
    if (!(S3_HUDModes & 1)) {
        S3_HUDModes |= 1;
        BSFixedString_ctor_char(&AllMode, "All");
        atexit_atonexit(atexit_HUDMode_QAll_AllMode);
    }
    BSFixedString_ctor_2(&pAmmoTextModesA[0], &AllMode);

    if (!(S2_HUDModes & 1)) {
        S2_HUDModes |= 1;
        BSFixedString_ctor_char(&ActivateTypeModeMode, "ActivateTypeMode");
        atexit_atonexit(atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode);
    }
    BSFixedString_ctor_2(&pAmmoTextModesA[1], &ActivateTypeModeMode);

    if (!(S27_HUDModes & 1)) {
        S27_HUDModes |= 1;
        BSFixedString_ctor_char(&SitWaitModeMode, "SitWaitMode");
        atexit_atonexit(atexit_HUDMode_QSitWaitMode_SitWaitModeMode);
    }
    BSFixedString_ctor_2(&pAmmoTextModesA[2], &SitWaitModeMode);

    if (!(S33_HUDModes & 1)) {
        S33_HUDModes |= 1;
        BSFixedString_ctor_char(&VertibirdModeMode, "VertibirdMode");
        atexit_atonexit(atexit_HUDMode_QVertibirdMode_VertibirdModeMode);
    }
    BSFixedString_ctor_2(&pAmmoTextModesA[3], &VertibirdModeMode);

    if (!(S10_HUDModes & 1)) {
        S10_HUDModes |= 1;
        BSFixedString_ctor_char(&DialogueModeMode, "DialogueMode");
        atexit_atonexit(atexit_HUDMode_QDialogueMode_DialogueModeMode);
    }
    BSFixedString_ctor_2(&pAmmoTextModesA[4], &DialogueModeMode);

    if (!(S31_HUDModes & 1)) {
        S31_HUDModes |= 1;
        BSFixedString_ctor_char(&VATSMode, "VATS");
        atexit_atonexit(atexit_HUDMode_QVATS_VATSMode);
    }
    BSFixedString_ctor_2(&pAmmoTextModesA[5], &VATSMode);

    if (!(S16_HUDModes & 1)) {
        S16_HUDModes |= 1;
        BSFixedString_ctor_char(&IronSightsMode, "IronSights");
        atexit_atonexit(atexit_HUDMode_QIronSights_IronSightsMode);
    }
    BSFixedString_ctor_2(&pAmmoTextModesA[6], &IronSightsMode);

    if (!(S26_HUDModes & 1)) {
        S26_HUDModes |= 1;
        BSFixedString_ctor_char(&ScopeMenuMode, "ScopeMenu");
        atexit_atonexit(atexit_HUDMode_QScopeMenu_ScopeMenuMode);
    }
    BSFixedString_ctor_2(&pAmmoTextModesA[7], &ScopeMenuMode);

    atexit_atonexit(atexit_pAmmoTextModesA);
}
}   // namespace ns_init_pAmmoTextModesA

// @f4 0x142a7b850  game/interface/hud/HUDModes.cpp:210
namespace ns_init_pCompassModesA {
// Callees
void __fastcall BSFixedString_ctor_char(void* dst, const char* text);  // BSFixedString ctor from const char*
void __fastcall BSFixedString_ctor_2(void* dst, const void* src);   // BSFixedString copy ctor
void __fastcall atexit_atonexit(void* func);                   // atexit

// Mode name literals
extern const char str_All[];  // "All"
extern const char str_ActivateTypeMode[];  // "ActivateTypeMode"
extern const char str_IronSights[];  // "IronSights"
extern const char str_CharGen_WalkingToVault[];  // "CharGen_WalkingToVault"

// Mode string storage and its once-only guard
extern unsigned char AllMode[];
extern unsigned S3_HUDModes;
extern unsigned char ActivateTypeModeMode[];
extern unsigned S2_HUDModes;
extern unsigned char IronSightsMode[];
extern unsigned S16_HUDModes;
extern unsigned char CharGen_WalkingToVaultMode[];
extern unsigned S7_HUDModes;

// Entries of the mode table this initializer fills
extern unsigned char pCompassModesA[];
extern unsigned char pCompassModesA_1_ModeString_pData[];
extern unsigned char pCompassModesA_2_ModeString_pData[];
extern unsigned char pCompassModesA_3_ModeString_pData[];

// Per-mode destructors registered with atexit, and the table's own destructor
extern void atexit_HUDMode_QAll_AllMode(void);
extern void atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode(void);
extern void atexit_HUDMode_QIronSights_IronSightsMode(void);
extern void atexit_HUDMode_QCharGen_WalkingToVault_CharGen_WalkingToVaultMode(void);
extern void atexit_pCompassModesA(void);

// Dynamic initializer for the compass HUD mode table (pCompassModesA).  // src: PDB 1.10.155
void __fastcall init_pCompassModesA(void)
{
    // All
    if ((S3_HUDModes & 1) == 0) {
        S3_HUDModes |= 1;
        BSFixedString_ctor_char(AllMode, str_All);
        atexit_atonexit(atexit_HUDMode_QAll_AllMode);
    }
    BSFixedString_ctor_2(pCompassModesA, AllMode);

    // ActivateTypeMode
    if ((S2_HUDModes & 1) == 0) {
        S2_HUDModes |= 1;
        BSFixedString_ctor_char(ActivateTypeModeMode, str_ActivateTypeMode);
        atexit_atonexit(atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode);
    }
    BSFixedString_ctor_2(pCompassModesA_1_ModeString_pData, ActivateTypeModeMode);

    // IronSights
    if ((S16_HUDModes & 1) == 0) {
        S16_HUDModes |= 1;
        BSFixedString_ctor_char(IronSightsMode, str_IronSights);
        atexit_atonexit(atexit_HUDMode_QIronSights_IronSightsMode);
    }
    BSFixedString_ctor_2(pCompassModesA_2_ModeString_pData, IronSightsMode);

    // CharGen_WalkingToVault
    if ((S7_HUDModes & 1) == 0) {
        S7_HUDModes |= 1;
        BSFixedString_ctor_char(CharGen_WalkingToVaultMode, str_CharGen_WalkingToVault);
        atexit_atonexit(atexit_HUDMode_QCharGen_WalkingToVault_CharGen_WalkingToVaultMode);
    }
    BSFixedString_ctor_2(pCompassModesA_3_ModeString_pData, CharGen_WalkingToVaultMode);

    // Register the table's destructor; the epilogue folds into this tail call.
    atexit_atonexit(atexit_pCompassModesA);
}
}   // namespace ns_init_pCompassModesA

// @f4 0x142a7b980  game/interface/hud/HUDModes.cpp:423
namespace ns_init_pCritMeterModesA {
// Static initializer: sets the three camera state names ("All", "VATS", "VATSPlayback") from their lazily created
// constant strings, then registers the names' exit-time teardown.

struct BSFixedString
{
	void BSFixedString_ctor_char(const char* a_text);             // construct from text
	void BSFixedString_ctor_2(const BSFixedString& a_other);   // assign

	void* data;  // 00
};

int atexit_atonexit(void (*a_func)());

extern uint32_t S3_HUDModes;
extern BSFixedString AllMode;
void atexit_HUDMode_QAll_AllMode();
extern uint32_t S31_HUDModes;
extern BSFixedString VATSMode;
void atexit_HUDMode_QVATS_VATSMode();
extern uint32_t S32_HUDModes;
extern BSFixedString VATSPlaybackMode;
void atexit_HUDMode_QVATSPlayback_VATSPlaybackMode();

extern BSFixedString pCritMeterModesA;
extern BSFixedString pCritMeterModesA_1_ModeString_pData;
extern BSFixedString pCritMeterModesA_2_ModeString_pData;
void atexit_pCritMeterModesA();

void init_pCritMeterModesA()
{
	uint32_t guard = S3_HUDModes;
	if (!(guard & 1)) {
		S3_HUDModes = guard | 1;
		AllMode.BSFixedString_ctor_char("All");
		atexit_atonexit(atexit_HUDMode_QAll_AllMode);
	}
	pCritMeterModesA.BSFixedString_ctor_2(AllMode);

	guard = S31_HUDModes;
	if (!(guard & 1)) {
		S31_HUDModes = guard | 1;
		VATSMode.BSFixedString_ctor_char("VATS");
		atexit_atonexit(atexit_HUDMode_QVATS_VATSMode);
	}
	pCritMeterModesA_1_ModeString_pData.BSFixedString_ctor_2(VATSMode);

	guard = S32_HUDModes;
	if (!(guard & 1)) {
		S32_HUDModes = guard | 1;
		VATSPlaybackMode.BSFixedString_ctor_char("VATSPlayback");
		atexit_atonexit(atexit_HUDMode_QVATSPlayback_VATSPlaybackMode);
	}
	pCritMeterModesA_2_ModeString_pData.BSFixedString_ctor_2(VATSPlaybackMode);

	atexit_atonexit(atexit_pCritMeterModesA);
}
}   // namespace ns_init_pCritMeterModesA

// @f4 0x142a7ba70  game/interface/hud/HUDModes.cpp:111
namespace ns_init_pCrosshairModesA {
// Forward declarations for callees
void __fastcall BSFixedString_ctor_char(void* dst, const char* src);  // BSFixedString ctor from const char*
void __fastcall BSFixedString_ctor_2(void* dst, const void* src);  // BSFixedString copy ctor
void __fastcall atexit_atonexit(void* func);  // atexit wrapper

// String literals
extern const char str_ActivateTypeMode[];  // "ActivateTypeMode"
extern const char str_All[];  // "All"
extern const char str_CharGen_Init[];  // "CharGen_Init"
extern const char str_CharGen_WalkingToVault[];  // "CharGen_WalkingToVault"
extern const char str_InsideMemory[];  // "InsideMemory"
extern const char str_IronSights[];  // "IronSights"
extern const char str_PowerArmor[];  // "PowerArmor"
extern const char str_SitWaitMode[];  // "SitWaitMode"
extern const char str_VertibirdMode[];  // "VertibirdMode"
extern const char str_WorkshopMode[];  // "WorkshopMode"

// Guard flags
extern unsigned S2_HUDModes;
extern unsigned S3_HUDModes;
extern unsigned S6_HUDModes;
extern unsigned S7_HUDModes;
extern unsigned S15_HUDModes;
extern unsigned S16_HUDModes;
extern unsigned S25_HUDModes;
extern unsigned S27_HUDModes;
extern unsigned S33_HUDModes;
extern unsigned S34_HUDModes;

// Local BSFixedString buffers (8 bytes each)
extern unsigned char ActivateTypeModeMode[];
extern unsigned char AllMode[];
extern unsigned char CharGen_InitMode[];
extern unsigned char CharGen_WalkingToVaultMode[];
extern unsigned char InsideMemoryMode[];
extern unsigned char IronSightsMode[];
extern unsigned char PowerArmorMode[];
extern unsigned char SitWaitModeMode[];
extern unsigned char VertibirdModeMode[];
extern unsigned char WorkshopModeMode[];

// Target array entries (pCrosshairModesA)
extern unsigned char pCrosshairModesA[];
extern unsigned char pCrosshairModesA_1_ModeString_pData[];
extern unsigned char pCrosshairModesA_2_ModeString_pData[];
extern unsigned char pCrosshairModesA_3_ModeString_pData[];
extern unsigned char pCrosshairModesA_4_ModeString_pData[];
extern unsigned char pCrosshairModesA_5_ModeString_pData[];
extern unsigned char pCrosshairModesA_6_ModeString_pData[];
extern unsigned char pCrosshairModesA_7_ModeString_pData[];
extern unsigned char pCrosshairModesA_8_ModeString_pData[];
extern unsigned char pCrosshairModesA_9_ModeString_pData[];

// Destructor functions
extern void atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode(void);
extern void atexit_HUDMode_QAll_AllMode(void);
extern void atexit_HUDMode_QCharGen_Init_CharGen_InitMode(void);
extern void atexit_HUDMode_QCharGen_WalkingToVault_CharGen_WalkingToVaultMode(void);
extern void atexit_HUDMode_QInsideMemory_InsideMemoryMode(void);
extern void atexit_HUDMode_QIronSights_IronSightsMode(void);
extern void atexit_HUDMode_QPowerArmor_PowerArmorMode(void);
extern void atexit_HUDMode_QSitWaitMode_SitWaitModeMode(void);
extern void atexit_HUDMode_QVertibirdMode_VertibirdModeMode(void);
extern void atexit_HUDMode_QWorkshopMode_WorkshopModeMode(void);
extern void atexit_pCrosshairModesA(void);

void __fastcall init_pCrosshairModesA(void)
{
    // All
    if ((S3_HUDModes & 1) == 0) {
        S3_HUDModes |= 1;
        BSFixedString_ctor_char(AllMode, str_All);
        atexit_atonexit(atexit_HUDMode_QAll_AllMode);
    }
    BSFixedString_ctor_2(pCrosshairModesA, AllMode);

    // ActivateTypeMode
    if ((S2_HUDModes & 1) == 0) {
        S2_HUDModes |= 1;
        BSFixedString_ctor_char(ActivateTypeModeMode, str_ActivateTypeMode);
        atexit_atonexit(atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode);
    }
    BSFixedString_ctor_2(pCrosshairModesA_1_ModeString_pData, ActivateTypeModeMode);

    // SitWaitMode
    if ((S27_HUDModes & 1) == 0) {
        S27_HUDModes |= 1;
        BSFixedString_ctor_char(SitWaitModeMode, str_SitWaitMode);
        atexit_atonexit(atexit_HUDMode_QSitWaitMode_SitWaitModeMode);
    }
    BSFixedString_ctor_2(pCrosshairModesA_2_ModeString_pData, SitWaitModeMode);

    // VertibirdMode
    if ((S33_HUDModes & 1) == 0) {
        S33_HUDModes |= 1;
        BSFixedString_ctor_char(VertibirdModeMode, str_VertibirdMode);
        atexit_atonexit(atexit_HUDMode_QVertibirdMode_VertibirdModeMode);
    }
    BSFixedString_ctor_2(pCrosshairModesA_3_ModeString_pData, VertibirdModeMode);

    // IronSights
    if ((S16_HUDModes & 1) == 0) {
        S16_HUDModes |= 1;
        BSFixedString_ctor_char(IronSightsMode, str_IronSights);
        atexit_atonexit(atexit_HUDMode_QIronSights_IronSightsMode);
    }
    BSFixedString_ctor_2(pCrosshairModesA_4_ModeString_pData, IronSightsMode);

    // PowerArmor
    if ((S25_HUDModes & 1) == 0) {
        S25_HUDModes |= 1;
        BSFixedString_ctor_char(PowerArmorMode, str_PowerArmor);
        atexit_atonexit(atexit_HUDMode_QPowerArmor_PowerArmorMode);
    }
    BSFixedString_ctor_2(pCrosshairModesA_5_ModeString_pData, PowerArmorMode);

    // WorkshopMode
    if ((S34_HUDModes & 1) == 0) {
        S34_HUDModes |= 1;
        BSFixedString_ctor_char(WorkshopModeMode, str_WorkshopMode);
        atexit_atonexit(atexit_HUDMode_QWorkshopMode_WorkshopModeMode);
    }
    BSFixedString_ctor_2(pCrosshairModesA_6_ModeString_pData, WorkshopModeMode);

    // CharGen_Init
    if ((S6_HUDModes & 1) == 0) {
        S6_HUDModes |= 1;
        BSFixedString_ctor_char(CharGen_InitMode, str_CharGen_Init);
        atexit_atonexit(atexit_HUDMode_QCharGen_Init_CharGen_InitMode);
    }
    BSFixedString_ctor_2(pCrosshairModesA_7_ModeString_pData, CharGen_InitMode);

    // CharGen_WalkingToVault
    if ((S7_HUDModes & 1) == 0) {
        S7_HUDModes |= 1;
        BSFixedString_ctor_char(CharGen_WalkingToVaultMode, str_CharGen_WalkingToVault);
        atexit_atonexit(atexit_HUDMode_QCharGen_WalkingToVault_CharGen_WalkingToVaultMode);
    }
    BSFixedString_ctor_2(pCrosshairModesA_8_ModeString_pData, CharGen_WalkingToVaultMode);

    // InsideMemory
    if ((S15_HUDModes & 1) == 0) {
        S15_HUDModes |= 1;
        BSFixedString_ctor_char(InsideMemoryMode, str_InsideMemory);
        atexit_atonexit(atexit_HUDMode_QInsideMemory_InsideMemoryMode);
    }
    BSFixedString_ctor_2(pCrosshairModesA_9_ModeString_pData, InsideMemoryMode);

    // Register atexit for the array itself (tail call)
    atexit_atonexit(atexit_pCrosshairModesA);
}
}   // namespace ns_init_pCrosshairModesA

// @f4 0x142a7bd40  game/interface/hud/HUDModes.cpp:66
namespace ns_init_pDefaultModesA {
extern int S3_HUDModes;
extern unsigned char AllMode[];
extern unsigned char pDefaultModesA[];
void BSFixedString_ctor_char(void*, const char*);
void BSFixedString_ctor_2(void*, void*);
void atexit_atonexit(void (*)());
void atexit_HUDMode_QAll_AllMode();
void atexit_pDefaultModesA();

void init_pDefaultModesA()
{
    if ((S3_HUDModes & 1) == 0)
    {
        S3_HUDModes = S3_HUDModes | 1;
        BSFixedString_ctor_char(AllMode, "All");
        atexit_atonexit(atexit_HUDMode_QAll_AllMode);
    }
    BSFixedString_ctor_2(pDefaultModesA, AllMode);
    atexit_atonexit(atexit_pDefaultModesA);
}
}   // namespace ns_init_pDefaultModesA

// @f4 0x142a7bda0  game/interface/hud/HUDModes.cpp:439
extern int S2_HUDModes;
extern int S3_HUDModes;
extern int S16_HUDModes;
extern int S25_HUDModes;
extern int S26_HUDModes;
extern unsigned char ActivateTypeModeMode[];
extern unsigned char AllMode[];
extern unsigned char IronSightsMode[];
extern unsigned char PowerArmorMode[];
extern unsigned char ScopeMenuMode[];
extern unsigned char pDirectionalHitIndicatorsModesA[];
extern unsigned char pDirectionalHitIndicatorsModesA_1_ModeString_pData[];
extern unsigned char pDirectionalHitIndicatorsModesA_2_ModeString_pData[];
extern unsigned char pDirectionalHitIndicatorsModesA_3_ModeString_pData[];
extern unsigned char pDirectionalHitIndicatorsModesA_4_ModeString_pData[];
void* BSFixedString_ctor_char(void*, const char*);
void* BSFixedString_ctor_2(void*, void*);
void* atexit_atonexit(void (*)());
void atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode();
void atexit_HUDMode_QAll_AllMode();
void atexit_HUDMode_QIronSights_IronSightsMode();
void atexit_HUDMode_QPowerArmor_PowerArmorMode();
void atexit_HUDMode_QScopeMenu_ScopeMenuMode();
void atexit_pDirectionalHitIndicatorsModesA();

void init_pDirectionalHitIndicatorsModesA()
{
    if ((S3_HUDModes & 1) == 0)
    {
        S3_HUDModes = S3_HUDModes | 1;
        BSFixedString_ctor_char(AllMode, "All");
        atexit_atonexit(atexit_HUDMode_QAll_AllMode);
    }
    BSFixedString_ctor_2(pDirectionalHitIndicatorsModesA, AllMode);
    if ((S2_HUDModes & 1) == 0)
    {
        S2_HUDModes = S2_HUDModes | 1;
        BSFixedString_ctor_char(ActivateTypeModeMode, "ActivateTypeMode");
        atexit_atonexit(atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode);
    }
    BSFixedString_ctor_2(pDirectionalHitIndicatorsModesA_1_ModeString_pData, ActivateTypeModeMode);
    if ((S25_HUDModes & 1) == 0)
    {
        S25_HUDModes = S25_HUDModes | 1;
        BSFixedString_ctor_char(PowerArmorMode, "PowerArmor");
        atexit_atonexit(atexit_HUDMode_QPowerArmor_PowerArmorMode);
    }
    BSFixedString_ctor_2(pDirectionalHitIndicatorsModesA_2_ModeString_pData, PowerArmorMode);
    if ((S16_HUDModes & 1) == 0)
    {
        S16_HUDModes = S16_HUDModes | 1;
        BSFixedString_ctor_char(IronSightsMode, "IronSights");
        atexit_atonexit(atexit_HUDMode_QIronSights_IronSightsMode);
    }
    BSFixedString_ctor_2(pDirectionalHitIndicatorsModesA_3_ModeString_pData, IronSightsMode);
    if ((S26_HUDModes & 1) == 0)
    {
        S26_HUDModes = S26_HUDModes | 1;
        BSFixedString_ctor_char(ScopeMenuMode, "ScopeMenu");
        atexit_atonexit(atexit_HUDMode_QScopeMenu_ScopeMenuMode);
    }
    BSFixedString_ctor_2(pDirectionalHitIndicatorsModesA_4_ModeString_pData, ScopeMenuMode);
    atexit_atonexit(atexit_pDirectionalHitIndicatorsModesA);
}

// @f4 0x142a7bf10  game/interface/hud/HUDModes.cpp:97
namespace ns_init_pEnemyHealthMeterModesA {

extern FixedString* BSFixedString_ctor_char(FixedString* result, const char* name);
extern FixedString* BSFixedString_ctor_2(FixedString* result, const FixedString* source);
extern int atexit_atonexit(void (*callback)());
extern void atexit_pEnemyHealthMeterModesA();

extern FixedString pEnemyHealthMeterModesA[10];

extern FixedString AllMode;
extern unsigned S3_HUDModes;
extern void atexit_HUDMode_QAll_AllMode();

extern FixedString VATSMode;
extern unsigned S31_HUDModes;
extern void atexit_HUDMode_QVATS_VATSMode();

extern FixedString VATSPlaybackMode;
extern unsigned S32_HUDModes;
extern void atexit_HUDMode_QVATSPlayback_VATSPlaybackMode();

extern FixedString ActivateTypeModeMode;
extern unsigned S2_HUDModes;
extern void atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode();

extern FixedString SitWaitModeMode;
extern unsigned S27_HUDModes;
extern void atexit_HUDMode_QSitWaitMode_SitWaitModeMode();

extern FixedString VertibirdModeMode;
extern unsigned S33_HUDModes;
extern void atexit_HUDMode_QVertibirdMode_VertibirdModeMode();

extern FixedString DialogueModeMode;
extern unsigned S10_HUDModes;
extern void atexit_HUDMode_QDialogueMode_DialogueModeMode();

extern FixedString PowerArmorMode;
extern unsigned S25_HUDModes;
extern void atexit_HUDMode_QPowerArmor_PowerArmorMode();

extern FixedString IronSightsMode;
extern unsigned S16_HUDModes;
extern void atexit_HUDMode_QIronSights_IronSightsMode();

extern FixedString ScopeMenuMode;
extern unsigned S26_HUDModes;
extern void atexit_HUDMode_QScopeMenu_ScopeMenuMode();

void init_pEnemyHealthMeterModesA()
{
    if (!(S3_HUDModes & 1)) {
        S3_HUDModes |= 1;
        BSFixedString_ctor_char(&AllMode, "All");
        atexit_atonexit(atexit_HUDMode_QAll_AllMode);
    }
    BSFixedString_ctor_2(&pEnemyHealthMeterModesA[0], &AllMode);

    if (!(S2_HUDModes & 1)) {
        S2_HUDModes |= 1;
        BSFixedString_ctor_char(&ActivateTypeModeMode, "ActivateTypeMode");
        atexit_atonexit(atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode);
    }
    BSFixedString_ctor_2(&pEnemyHealthMeterModesA[1], &ActivateTypeModeMode);

    if (!(S27_HUDModes & 1)) {
        S27_HUDModes |= 1;
        BSFixedString_ctor_char(&SitWaitModeMode, "SitWaitMode");
        atexit_atonexit(atexit_HUDMode_QSitWaitMode_SitWaitModeMode);
    }
    BSFixedString_ctor_2(&pEnemyHealthMeterModesA[2], &SitWaitModeMode);

    if (!(S33_HUDModes & 1)) {
        S33_HUDModes |= 1;
        BSFixedString_ctor_char(&VertibirdModeMode, "VertibirdMode");
        atexit_atonexit(atexit_HUDMode_QVertibirdMode_VertibirdModeMode);
    }
    BSFixedString_ctor_2(&pEnemyHealthMeterModesA[3], &VertibirdModeMode);

    if (!(S10_HUDModes & 1)) {
        S10_HUDModes |= 1;
        BSFixedString_ctor_char(&DialogueModeMode, "DialogueMode");
        atexit_atonexit(atexit_HUDMode_QDialogueMode_DialogueModeMode);
    }
    BSFixedString_ctor_2(&pEnemyHealthMeterModesA[4], &DialogueModeMode);

    if (!(S31_HUDModes & 1)) {
        S31_HUDModes |= 1;
        BSFixedString_ctor_char(&VATSMode, "VATS");
        atexit_atonexit(atexit_HUDMode_QVATS_VATSMode);
    }
    BSFixedString_ctor_2(&pEnemyHealthMeterModesA[5], &VATSMode);

    if (!(S32_HUDModes & 1)) {
        S32_HUDModes |= 1;
        BSFixedString_ctor_char(&VATSPlaybackMode, "VATSPlayback");
        atexit_atonexit(atexit_HUDMode_QVATSPlayback_VATSPlaybackMode);
    }
    BSFixedString_ctor_2(&pEnemyHealthMeterModesA[6], &VATSPlaybackMode);

    if (!(S25_HUDModes & 1)) {
        S25_HUDModes |= 1;
        BSFixedString_ctor_char(&PowerArmorMode, "PowerArmor");
        atexit_atonexit(atexit_HUDMode_QPowerArmor_PowerArmorMode);
    }
    BSFixedString_ctor_2(&pEnemyHealthMeterModesA[7], &PowerArmorMode);

    if (!(S16_HUDModes & 1)) {
        S16_HUDModes |= 1;
        BSFixedString_ctor_char(&IronSightsMode, "IronSights");
        atexit_atonexit(atexit_HUDMode_QIronSights_IronSightsMode);
    }
    BSFixedString_ctor_2(&pEnemyHealthMeterModesA[8], &IronSightsMode);

    if (!(S26_HUDModes & 1)) {
        S26_HUDModes |= 1;
        BSFixedString_ctor_char(&ScopeMenuMode, "ScopeMenu");
        atexit_atonexit(atexit_HUDMode_QScopeMenu_ScopeMenuMode);
    }
    BSFixedString_ctor_2(&pEnemyHealthMeterModesA[9], &ScopeMenuMode);

    atexit_atonexit(atexit_pEnemyHealthMeterModesA);
}
}   // namespace ns_init_pEnemyHealthMeterModesA

// @f4 0x142a7c1e0  game/interface/hud/HUDModes.cpp:405
namespace ns_init_pExperienceMeterModesA {

extern FixedString* BSFixedString_ctor_char(FixedString* result, const char* name);
extern FixedString* BSFixedString_ctor_2(FixedString* result, const FixedString* source);
extern int atexit_atonexit(void (*callback)());
extern void atexit_pExperienceMeterModesA();

extern FixedString pExperienceMeterModesA[14];

extern FixedString AllMode;
extern unsigned S3_HUDModes;
extern void atexit_HUDMode_QAll_AllMode();

extern FixedString VATSMode;
extern unsigned S31_HUDModes;
extern void atexit_HUDMode_QVATS_VATSMode();

extern FixedString VATSPlaybackMode;
extern unsigned S32_HUDModes;
extern void atexit_HUDMode_QVATSPlayback_VATSPlaybackMode();

extern FixedString ActivateTypeModeMode;
extern unsigned S2_HUDModes;
extern void atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode();

extern FixedString SitWaitModeMode;
extern unsigned S27_HUDModes;
extern void atexit_HUDMode_QSitWaitMode_SitWaitModeMode();

extern FixedString VertibirdModeMode;
extern unsigned S33_HUDModes;
extern void atexit_HUDMode_QVertibirdMode_VertibirdModeMode();

extern FixedString DialogueModeMode;
extern unsigned S10_HUDModes;
extern void atexit_HUDMode_QDialogueMode_DialogueModeMode();

extern FixedString DialogueCameraModeMode;
extern unsigned S9_HUDModes;
extern void atexit_HUDMode_QDialogueCameraMode_DialogueCameraModeMode();

extern FixedString TerminalModeMode;
extern unsigned S30_HUDModes;
extern void atexit_HUDMode_QTerminalMode_TerminalModeMode();

extern FixedString PowerArmorMode;
extern unsigned S25_HUDModes;
extern void atexit_HUDMode_QPowerArmor_PowerArmorMode();

extern FixedString IronSightsMode;
extern unsigned S16_HUDModes;
extern void atexit_HUDMode_QIronSights_IronSightsMode();

extern FixedString ScopeMenuMode;
extern unsigned S26_HUDModes;
extern void atexit_HUDMode_QScopeMenu_ScopeMenuMode();

extern FixedString InspectModeMode;
extern unsigned S14_HUDModes;
extern void atexit_HUDMode_QInspectMode_InspectModeMode();

extern FixedString WorkshopModeMode;
extern unsigned S34_HUDModes;
extern void atexit_HUDMode_QWorkshopMode_WorkshopModeMode();

void init_pExperienceMeterModesA()
{
    if (!(S3_HUDModes & 1)) {
        S3_HUDModes |= 1;
        BSFixedString_ctor_char(&AllMode, "All");
        atexit_atonexit(atexit_HUDMode_QAll_AllMode);
    }
    BSFixedString_ctor_2(&pExperienceMeterModesA[0], &AllMode);

    if (!(S31_HUDModes & 1)) {
        S31_HUDModes |= 1;
        BSFixedString_ctor_char(&VATSMode, "VATS");
        atexit_atonexit(atexit_HUDMode_QVATS_VATSMode);
    }
    BSFixedString_ctor_2(&pExperienceMeterModesA[1], &VATSMode);

    if (!(S32_HUDModes & 1)) {
        S32_HUDModes |= 1;
        BSFixedString_ctor_char(&VATSPlaybackMode, "VATSPlayback");
        atexit_atonexit(atexit_HUDMode_QVATSPlayback_VATSPlaybackMode);
    }
    BSFixedString_ctor_2(&pExperienceMeterModesA[2], &VATSPlaybackMode);

    if (!(S2_HUDModes & 1)) {
        S2_HUDModes |= 1;
        BSFixedString_ctor_char(&ActivateTypeModeMode, "ActivateTypeMode");
        atexit_atonexit(atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode);
    }
    BSFixedString_ctor_2(&pExperienceMeterModesA[3], &ActivateTypeModeMode);

    if (!(S27_HUDModes & 1)) {
        S27_HUDModes |= 1;
        BSFixedString_ctor_char(&SitWaitModeMode, "SitWaitMode");
        atexit_atonexit(atexit_HUDMode_QSitWaitMode_SitWaitModeMode);
    }
    BSFixedString_ctor_2(&pExperienceMeterModesA[4], &SitWaitModeMode);

    if (!(S33_HUDModes & 1)) {
        S33_HUDModes |= 1;
        BSFixedString_ctor_char(&VertibirdModeMode, "VertibirdMode");
        atexit_atonexit(atexit_HUDMode_QVertibirdMode_VertibirdModeMode);
    }
    BSFixedString_ctor_2(&pExperienceMeterModesA[5], &VertibirdModeMode);

    if (!(S10_HUDModes & 1)) {
        S10_HUDModes |= 1;
        BSFixedString_ctor_char(&DialogueModeMode, "DialogueMode");
        atexit_atonexit(atexit_HUDMode_QDialogueMode_DialogueModeMode);
    }
    BSFixedString_ctor_2(&pExperienceMeterModesA[6], &DialogueModeMode);

    if (!(S9_HUDModes & 1)) {
        S9_HUDModes |= 1;
        BSFixedString_ctor_char(&DialogueCameraModeMode, "DialogueCameraMode");
        atexit_atonexit(atexit_HUDMode_QDialogueCameraMode_DialogueCameraModeMode);
    }
    BSFixedString_ctor_2(&pExperienceMeterModesA[7], &DialogueCameraModeMode);

    if (!(S30_HUDModes & 1)) {
        S30_HUDModes |= 1;
        BSFixedString_ctor_char(&TerminalModeMode, "TerminalMode");
        atexit_atonexit(atexit_HUDMode_QTerminalMode_TerminalModeMode);
    }
    BSFixedString_ctor_2(&pExperienceMeterModesA[8], &TerminalModeMode);

    if (!(S25_HUDModes & 1)) {
        S25_HUDModes |= 1;
        BSFixedString_ctor_char(&PowerArmorMode, "PowerArmor");
        atexit_atonexit(atexit_HUDMode_QPowerArmor_PowerArmorMode);
    }
    BSFixedString_ctor_2(&pExperienceMeterModesA[9], &PowerArmorMode);

    if (!(S16_HUDModes & 1)) {
        S16_HUDModes |= 1;
        BSFixedString_ctor_char(&IronSightsMode, "IronSights");
        atexit_atonexit(atexit_HUDMode_QIronSights_IronSightsMode);
    }
    BSFixedString_ctor_2(&pExperienceMeterModesA[10], &IronSightsMode);

    if (!(S26_HUDModes & 1)) {
        S26_HUDModes |= 1;
        BSFixedString_ctor_char(&ScopeMenuMode, "ScopeMenu");
        atexit_atonexit(atexit_HUDMode_QScopeMenu_ScopeMenuMode);
    }
    BSFixedString_ctor_2(&pExperienceMeterModesA[11], &ScopeMenuMode);

    if (!(S14_HUDModes & 1)) {
        S14_HUDModes |= 1;
        BSFixedString_ctor_char(&InspectModeMode, "InspectMode");
        atexit_atonexit(atexit_HUDMode_QInspectMode_InspectModeMode);
    }
    BSFixedString_ctor_2(&pExperienceMeterModesA[12], &InspectModeMode);

    if (!(S34_HUDModes & 1)) {
        S34_HUDModes |= 1;
        BSFixedString_ctor_char(&WorkshopModeMode, "WorkshopMode");
        atexit_atonexit(atexit_HUDMode_QWorkshopMode_WorkshopModeMode);
    }
    BSFixedString_ctor_2(&pExperienceMeterModesA[13], &WorkshopModeMode);

    atexit_atonexit(atexit_pExperienceMeterModesA);
}
}   // namespace ns_init_pExperienceMeterModesA

// @f4 0x142a7c5c0  game/interface/hud/HUDModes.cpp:328
namespace ns_init_pExplosiveAmmoTextModesA {

extern FixedString* BSFixedString_ctor_char(FixedString* result, const char* name);
extern FixedString* BSFixedString_ctor_2(FixedString* result, const FixedString* source);
extern int atexit_atonexit(void (*callback)());
extern void atexit_pExplosiveAmmoTextModesA();
extern FixedString pExplosiveAmmoTextModesA[9];

extern FixedString AllMode;
extern unsigned S3_HUDModes;
extern void atexit_HUDMode_QAll_AllMode();

extern FixedString ActivateTypeModeMode;
extern unsigned S2_HUDModes;
extern void atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode();

extern FixedString SitWaitModeMode;
extern unsigned S27_HUDModes;
extern void atexit_HUDMode_QSitWaitMode_SitWaitModeMode();

extern FixedString VertibirdModeMode;
extern unsigned S33_HUDModes;
extern void atexit_HUDMode_QVertibirdMode_VertibirdModeMode();

extern FixedString DialogueModeMode;
extern unsigned S10_HUDModes;
extern void atexit_HUDMode_QDialogueMode_DialogueModeMode();

extern FixedString VATSMode;
extern unsigned S31_HUDModes;
extern void atexit_HUDMode_QVATS_VATSMode();

extern FixedString IronSightsMode;
extern unsigned S16_HUDModes;
extern void atexit_HUDMode_QIronSights_IronSightsMode();

extern FixedString ScopeMenuMode;
extern unsigned S26_HUDModes;
extern void atexit_HUDMode_QScopeMenu_ScopeMenuMode();

extern FixedString PowerArmorMode;
extern unsigned S25_HUDModes;
extern void atexit_HUDMode_QPowerArmor_PowerArmorMode();

void init_pExplosiveAmmoTextModesA()
{
    if (!(S3_HUDModes & 1)) {
        S3_HUDModes |= 1;
        BSFixedString_ctor_char(&AllMode, "All");
        atexit_atonexit(atexit_HUDMode_QAll_AllMode);
    }
    BSFixedString_ctor_2(&pExplosiveAmmoTextModesA[0], &AllMode);

    if (!(S2_HUDModes & 1)) {
        S2_HUDModes |= 1;
        BSFixedString_ctor_char(&ActivateTypeModeMode, "ActivateTypeMode");
        atexit_atonexit(atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode);
    }
    BSFixedString_ctor_2(&pExplosiveAmmoTextModesA[1], &ActivateTypeModeMode);

    if (!(S27_HUDModes & 1)) {
        S27_HUDModes |= 1;
        BSFixedString_ctor_char(&SitWaitModeMode, "SitWaitMode");
        atexit_atonexit(atexit_HUDMode_QSitWaitMode_SitWaitModeMode);
    }
    BSFixedString_ctor_2(&pExplosiveAmmoTextModesA[2], &SitWaitModeMode);

    if (!(S33_HUDModes & 1)) {
        S33_HUDModes |= 1;
        BSFixedString_ctor_char(&VertibirdModeMode, "VertibirdMode");
        atexit_atonexit(atexit_HUDMode_QVertibirdMode_VertibirdModeMode);
    }
    BSFixedString_ctor_2(&pExplosiveAmmoTextModesA[3], &VertibirdModeMode);

    if (!(S10_HUDModes & 1)) {
        S10_HUDModes |= 1;
        BSFixedString_ctor_char(&DialogueModeMode, "DialogueMode");
        atexit_atonexit(atexit_HUDMode_QDialogueMode_DialogueModeMode);
    }
    BSFixedString_ctor_2(&pExplosiveAmmoTextModesA[4], &DialogueModeMode);

    if (!(S31_HUDModes & 1)) {
        S31_HUDModes |= 1;
        BSFixedString_ctor_char(&VATSMode, "VATS");
        atexit_atonexit(atexit_HUDMode_QVATS_VATSMode);
    }
    BSFixedString_ctor_2(&pExplosiveAmmoTextModesA[5], &VATSMode);

    if (!(S16_HUDModes & 1)) {
        S16_HUDModes |= 1;
        BSFixedString_ctor_char(&IronSightsMode, "IronSights");
        atexit_atonexit(atexit_HUDMode_QIronSights_IronSightsMode);
    }
    BSFixedString_ctor_2(&pExplosiveAmmoTextModesA[6], &IronSightsMode);

    if (!(S26_HUDModes & 1)) {
        S26_HUDModes |= 1;
        BSFixedString_ctor_char(&ScopeMenuMode, "ScopeMenu");
        atexit_atonexit(atexit_HUDMode_QScopeMenu_ScopeMenuMode);
    }
    BSFixedString_ctor_2(&pExplosiveAmmoTextModesA[7], &ScopeMenuMode);

    if (!(S25_HUDModes & 1)) {
        S25_HUDModes |= 1;
        BSFixedString_ctor_char(&PowerArmorMode, "PowerArmor");
        atexit_atonexit(atexit_HUDMode_QPowerArmor_PowerArmorMode);
    }
    BSFixedString_ctor_2(&pExplosiveAmmoTextModesA[8], &PowerArmorMode);

    atexit_atonexit(atexit_pExplosiveAmmoTextModesA);
}
}   // namespace ns_init_pExplosiveAmmoTextModesA

// @f4 0x142a7c850  game/interface/hud/HUDModes.cpp:430
namespace ns_init_pExplosiveIndicatorsModesA {
extern int S2_HUDModes;
extern int S3_HUDModes;
extern int S16_HUDModes;
extern int S25_HUDModes;
extern int S26_HUDModes;
extern unsigned char ActivateTypeModeMode[];
extern unsigned char AllMode[];
extern unsigned char IronSightsMode[];
extern unsigned char PowerArmorMode[];
extern unsigned char ScopeMenuMode[];
extern unsigned char pExplosiveIndicatorsModesA[];
extern unsigned char pExplosiveIndicatorsModesA_1_ModeString_pData[];
extern unsigned char pExplosiveIndicatorsModesA_2_ModeString_pData[];
extern unsigned char pExplosiveIndicatorsModesA_3_ModeString_pData[];
extern unsigned char pExplosiveIndicatorsModesA_4_ModeString_pData[];
void* BSFixedString_ctor_char(void*, const char*);
void* BSFixedString_ctor_2(void*, void*);
void* atexit_atonexit(void (*)());
void atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode();
void atexit_HUDMode_QAll_AllMode();
void atexit_HUDMode_QIronSights_IronSightsMode();
void atexit_HUDMode_QPowerArmor_PowerArmorMode();
void atexit_HUDMode_QScopeMenu_ScopeMenuMode();
void atexit_pExplosiveIndicatorsModesA();

void init_pExplosiveIndicatorsModesA()
{
    if ((S3_HUDModes & 1) == 0)
    {
        S3_HUDModes = S3_HUDModes | 1;
        BSFixedString_ctor_char(AllMode, "All");
        atexit_atonexit(atexit_HUDMode_QAll_AllMode);
    }
    BSFixedString_ctor_2(pExplosiveIndicatorsModesA, AllMode);
    if ((S2_HUDModes & 1) == 0)
    {
        S2_HUDModes = S2_HUDModes | 1;
        BSFixedString_ctor_char(ActivateTypeModeMode, "ActivateTypeMode");
        atexit_atonexit(atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode);
    }
    BSFixedString_ctor_2(pExplosiveIndicatorsModesA_1_ModeString_pData, ActivateTypeModeMode);
    if ((S25_HUDModes & 1) == 0)
    {
        S25_HUDModes = S25_HUDModes | 1;
        BSFixedString_ctor_char(PowerArmorMode, "PowerArmor");
        atexit_atonexit(atexit_HUDMode_QPowerArmor_PowerArmorMode);
    }
    BSFixedString_ctor_2(pExplosiveIndicatorsModesA_2_ModeString_pData, PowerArmorMode);
    if ((S16_HUDModes & 1) == 0)
    {
        S16_HUDModes = S16_HUDModes | 1;
        BSFixedString_ctor_char(IronSightsMode, "IronSights");
        atexit_atonexit(atexit_HUDMode_QIronSights_IronSightsMode);
    }
    BSFixedString_ctor_2(pExplosiveIndicatorsModesA_3_ModeString_pData, IronSightsMode);
    if ((S26_HUDModes & 1) == 0)
    {
        S26_HUDModes = S26_HUDModes | 1;
        BSFixedString_ctor_char(ScopeMenuMode, "ScopeMenu");
        atexit_atonexit(atexit_HUDMode_QScopeMenu_ScopeMenuMode);
    }
    BSFixedString_ctor_2(pExplosiveIndicatorsModesA_4_ModeString_pData, ScopeMenuMode);
    atexit_atonexit(atexit_pExplosiveIndicatorsModesA);
}
}   // namespace ns_init_pExplosiveIndicatorsModesA

// @f4 0x142a7c9c0  game/interface/hud/HUDModes.cpp:218
namespace ns_init_pFQMModesA {

extern FixedString* BSFixedString_ctor_char(FixedString* result, const char* name);
extern FixedString* BSFixedString_ctor_2(FixedString* result, const FixedString* source);
extern int atexit_atonexit(void (*callback)());
extern void atexit_pFQMModesA();
extern FixedString pFQMModesA[10];

extern FixedString AllMode;
extern unsigned S3_HUDModes;
extern void atexit_HUDMode_QAll_AllMode();

extern FixedString ActivateTypeModeMode;
extern unsigned S2_HUDModes;
extern void atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode();

extern FixedString SitWaitModeMode;
extern unsigned S27_HUDModes;
extern void atexit_HUDMode_QSitWaitMode_SitWaitModeMode();

extern FixedString VertibirdModeMode;
extern unsigned S33_HUDModes;
extern void atexit_HUDMode_QVertibirdMode_VertibirdModeMode();

extern FixedString PowerArmorMode;
extern unsigned S25_HUDModes;
extern void atexit_HUDMode_QPowerArmor_PowerArmorMode();

extern FixedString IronSightsMode;
extern unsigned S16_HUDModes;
extern void atexit_HUDMode_QIronSights_IronSightsMode();

extern FixedString ScopeMenuMode;
extern unsigned S26_HUDModes;
extern void atexit_HUDMode_QScopeMenu_ScopeMenuMode();

extern FixedString CharGen_WalkingToVaultMode;
extern unsigned S7_HUDModes;
extern void atexit_HUDMode_QCharGen_WalkingToVault_CharGen_WalkingToVaultMode();

extern FixedString InsideMemoryMode;
extern unsigned S15_HUDModes;
extern void atexit_HUDMode_QInsideMemory_InsideMemoryMode();

extern FixedString WorkshopModeMode;
extern unsigned S34_HUDModes;
extern void atexit_HUDMode_QWorkshopMode_WorkshopModeMode();

void init_pFQMModesA()
{
    if (!(S3_HUDModes & 1)) {
        S3_HUDModes |= 1;
        BSFixedString_ctor_char(&AllMode, "All");
        atexit_atonexit(atexit_HUDMode_QAll_AllMode);
    }
    BSFixedString_ctor_2(&pFQMModesA[0], &AllMode);

    if (!(S2_HUDModes & 1)) {
        S2_HUDModes |= 1;
        BSFixedString_ctor_char(&ActivateTypeModeMode, "ActivateTypeMode");
        atexit_atonexit(atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode);
    }
    BSFixedString_ctor_2(&pFQMModesA[1], &ActivateTypeModeMode);

    if (!(S27_HUDModes & 1)) {
        S27_HUDModes |= 1;
        BSFixedString_ctor_char(&SitWaitModeMode, "SitWaitMode");
        atexit_atonexit(atexit_HUDMode_QSitWaitMode_SitWaitModeMode);
    }
    BSFixedString_ctor_2(&pFQMModesA[2], &SitWaitModeMode);

    if (!(S33_HUDModes & 1)) {
        S33_HUDModes |= 1;
        BSFixedString_ctor_char(&VertibirdModeMode, "VertibirdMode");
        atexit_atonexit(atexit_HUDMode_QVertibirdMode_VertibirdModeMode);
    }
    BSFixedString_ctor_2(&pFQMModesA[3], &VertibirdModeMode);

    if (!(S25_HUDModes & 1)) {
        S25_HUDModes |= 1;
        BSFixedString_ctor_char(&PowerArmorMode, "PowerArmor");
        atexit_atonexit(atexit_HUDMode_QPowerArmor_PowerArmorMode);
    }
    BSFixedString_ctor_2(&pFQMModesA[4], &PowerArmorMode);

    if (!(S16_HUDModes & 1)) {
        S16_HUDModes |= 1;
        BSFixedString_ctor_char(&IronSightsMode, "IronSights");
        atexit_atonexit(atexit_HUDMode_QIronSights_IronSightsMode);
    }
    BSFixedString_ctor_2(&pFQMModesA[5], &IronSightsMode);

    if (!(S26_HUDModes & 1)) {
        S26_HUDModes |= 1;
        BSFixedString_ctor_char(&ScopeMenuMode, "ScopeMenu");
        atexit_atonexit(atexit_HUDMode_QScopeMenu_ScopeMenuMode);
    }
    BSFixedString_ctor_2(&pFQMModesA[6], &ScopeMenuMode);

    if (!(S7_HUDModes & 1)) {
        S7_HUDModes |= 1;
        BSFixedString_ctor_char(&CharGen_WalkingToVaultMode, "CharGen_WalkingToVault");
        atexit_atonexit(atexit_HUDMode_QCharGen_WalkingToVault_CharGen_WalkingToVaultMode);
    }
    BSFixedString_ctor_2(&pFQMModesA[7], &CharGen_WalkingToVaultMode);

    if (!(S15_HUDModes & 1)) {
        S15_HUDModes |= 1;
        BSFixedString_ctor_char(&InsideMemoryMode, "InsideMemory");
        atexit_atonexit(atexit_HUDMode_QInsideMemory_InsideMemoryMode);
    }
    BSFixedString_ctor_2(&pFQMModesA[8], &InsideMemoryMode);

    if (!(S34_HUDModes & 1)) {
        S34_HUDModes |= 1;
        BSFixedString_ctor_char(&WorkshopModeMode, "WorkshopMode");
        atexit_atonexit(atexit_HUDMode_QWorkshopMode_WorkshopModeMode);
    }
    BSFixedString_ctor_2(&pFQMModesA[9], &WorkshopModeMode);

    atexit_atonexit(atexit_pFQMModesA);
}
}   // namespace ns_init_pFQMModesA

// @f4 0x142a7cc90  game/interface/hud/HUDModes.cpp:341
namespace ns_init_pFlashLightWidgetModesA {

extern FixedString* BSFixedString_ctor_char(FixedString* result, const char* name);
extern FixedString* BSFixedString_ctor_2(FixedString* result, const FixedString* source);
extern int atexit_atonexit(void (*callback)());
extern void atexit_pFlashLightWidgetModesA();
extern FixedString pFlashLightWidgetModesA[8];

extern FixedString ActivateTypeModeMode;
extern unsigned S2_HUDModes;
extern void atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode();

extern FixedString AllMode;
extern unsigned S3_HUDModes;
extern void atexit_HUDMode_QAll_AllMode();

extern FixedString DialogueModeMode;
extern unsigned S10_HUDModes;
extern void atexit_HUDMode_QDialogueMode_DialogueModeMode();

extern FixedString IronSightsMode;
extern unsigned S16_HUDModes;
extern void atexit_HUDMode_QIronSights_IronSightsMode();

extern FixedString ScopeMenuMode;
extern unsigned S26_HUDModes;
extern void atexit_HUDMode_QScopeMenu_ScopeMenuMode();

extern FixedString SitWaitModeMode;
extern unsigned S27_HUDModes;
extern void atexit_HUDMode_QSitWaitMode_SitWaitModeMode();

extern FixedString VATSMode;
extern unsigned S31_HUDModes;
extern void atexit_HUDMode_QVATS_VATSMode();

extern FixedString VertibirdModeMode;
extern unsigned S33_HUDModes;
extern void atexit_HUDMode_QVertibirdMode_VertibirdModeMode();

void init_pFlashLightWidgetModesA()
{
    if (!(S3_HUDModes & 1)) {
        S3_HUDModes |= 1;
        BSFixedString_ctor_char(&AllMode, "All");
        atexit_atonexit(atexit_HUDMode_QAll_AllMode);
    }
    BSFixedString_ctor_2(&pFlashLightWidgetModesA[0], &AllMode);

    if (!(S2_HUDModes & 1)) {
        S2_HUDModes |= 1;
        BSFixedString_ctor_char(&ActivateTypeModeMode, "ActivateTypeMode");
        atexit_atonexit(atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode);
    }
    BSFixedString_ctor_2(&pFlashLightWidgetModesA[1], &ActivateTypeModeMode);

    if (!(S27_HUDModes & 1)) {
        S27_HUDModes |= 1;
        BSFixedString_ctor_char(&SitWaitModeMode, "SitWaitMode");
        atexit_atonexit(atexit_HUDMode_QSitWaitMode_SitWaitModeMode);
    }
    BSFixedString_ctor_2(&pFlashLightWidgetModesA[2], &SitWaitModeMode);

    if (!(S33_HUDModes & 1)) {
        S33_HUDModes |= 1;
        BSFixedString_ctor_char(&VertibirdModeMode, "VertibirdMode");
        atexit_atonexit(atexit_HUDMode_QVertibirdMode_VertibirdModeMode);
    }
    BSFixedString_ctor_2(&pFlashLightWidgetModesA[3], &VertibirdModeMode);

    if (!(S10_HUDModes & 1)) {
        S10_HUDModes |= 1;
        BSFixedString_ctor_char(&DialogueModeMode, "DialogueMode");
        atexit_atonexit(atexit_HUDMode_QDialogueMode_DialogueModeMode);
    }
    BSFixedString_ctor_2(&pFlashLightWidgetModesA[4], &DialogueModeMode);

    if (!(S31_HUDModes & 1)) {
        S31_HUDModes |= 1;
        BSFixedString_ctor_char(&VATSMode, "VATS");
        atexit_atonexit(atexit_HUDMode_QVATS_VATSMode);
    }
    BSFixedString_ctor_2(&pFlashLightWidgetModesA[5], &VATSMode);

    if (!(S16_HUDModes & 1)) {
        S16_HUDModes |= 1;
        BSFixedString_ctor_char(&IronSightsMode, "IronSights");
        atexit_atonexit(atexit_HUDMode_QIronSights_IronSightsMode);
    }
    BSFixedString_ctor_2(&pFlashLightWidgetModesA[6], &IronSightsMode);

    if (!(S26_HUDModes & 1)) {
        S26_HUDModes |= 1;
        BSFixedString_ctor_char(&ScopeMenuMode, "ScopeMenu");
        atexit_atonexit(atexit_HUDMode_QScopeMenu_ScopeMenuMode);
    }
    BSFixedString_ctor_2(&pFlashLightWidgetModesA[7], &ScopeMenuMode);

    atexit_atonexit(atexit_pFlashLightWidgetModesA);
}
}   // namespace ns_init_pFlashLightWidgetModesA

// @f4 0x142a7ced0  game/interface/hud/HUDModes.cpp:84
namespace ns_init_pHealthMeterModesA {

extern FixedString* BSFixedString_ctor_char(FixedString* result, const char* name);
extern FixedString* BSFixedString_ctor_2(FixedString* result, const FixedString* source);
extern int atexit_atonexit(void (*callback)());
extern void atexit_pHealthMeterModesA();
extern FixedString pHealthMeterModesA[8];

extern FixedString ActivateTypeModeMode;
extern unsigned S2_HUDModes;
extern void atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode();

extern FixedString AllMode;
extern unsigned S3_HUDModes;
extern void atexit_HUDMode_QAll_AllMode();

extern FixedString DialogueModeMode;
extern unsigned S10_HUDModes;
extern void atexit_HUDMode_QDialogueMode_DialogueModeMode();

extern FixedString IronSightsMode;
extern unsigned S16_HUDModes;
extern void atexit_HUDMode_QIronSights_IronSightsMode();

extern FixedString ScopeMenuMode;
extern unsigned S26_HUDModes;
extern void atexit_HUDMode_QScopeMenu_ScopeMenuMode();

extern FixedString SitWaitModeMode;
extern unsigned S27_HUDModes;
extern void atexit_HUDMode_QSitWaitMode_SitWaitModeMode();

extern FixedString VATSMode;
extern unsigned S31_HUDModes;
extern void atexit_HUDMode_QVATS_VATSMode();

extern FixedString VertibirdModeMode;
extern unsigned S33_HUDModes;
extern void atexit_HUDMode_QVertibirdMode_VertibirdModeMode();

void init_pHealthMeterModesA()
{
    if (!(S3_HUDModes & 1)) {
        S3_HUDModes |= 1;
        BSFixedString_ctor_char(&AllMode, "All");
        atexit_atonexit(atexit_HUDMode_QAll_AllMode);
    }
    BSFixedString_ctor_2(&pHealthMeterModesA[0], &AllMode);

    if (!(S2_HUDModes & 1)) {
        S2_HUDModes |= 1;
        BSFixedString_ctor_char(&ActivateTypeModeMode, "ActivateTypeMode");
        atexit_atonexit(atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode);
    }
    BSFixedString_ctor_2(&pHealthMeterModesA[1], &ActivateTypeModeMode);

    if (!(S27_HUDModes & 1)) {
        S27_HUDModes |= 1;
        BSFixedString_ctor_char(&SitWaitModeMode, "SitWaitMode");
        atexit_atonexit(atexit_HUDMode_QSitWaitMode_SitWaitModeMode);
    }
    BSFixedString_ctor_2(&pHealthMeterModesA[2], &SitWaitModeMode);

    if (!(S33_HUDModes & 1)) {
        S33_HUDModes |= 1;
        BSFixedString_ctor_char(&VertibirdModeMode, "VertibirdMode");
        atexit_atonexit(atexit_HUDMode_QVertibirdMode_VertibirdModeMode);
    }
    BSFixedString_ctor_2(&pHealthMeterModesA[3], &VertibirdModeMode);

    if (!(S10_HUDModes & 1)) {
        S10_HUDModes |= 1;
        BSFixedString_ctor_char(&DialogueModeMode, "DialogueMode");
        atexit_atonexit(atexit_HUDMode_QDialogueMode_DialogueModeMode);
    }
    BSFixedString_ctor_2(&pHealthMeterModesA[4], &DialogueModeMode);

    if (!(S31_HUDModes & 1)) {
        S31_HUDModes |= 1;
        BSFixedString_ctor_char(&VATSMode, "VATS");
        atexit_atonexit(atexit_HUDMode_QVATS_VATSMode);
    }
    BSFixedString_ctor_2(&pHealthMeterModesA[5], &VATSMode);

    if (!(S16_HUDModes & 1)) {
        S16_HUDModes |= 1;
        BSFixedString_ctor_char(&IronSightsMode, "IronSights");
        atexit_atonexit(atexit_HUDMode_QIronSights_IronSightsMode);
    }
    BSFixedString_ctor_2(&pHealthMeterModesA[6], &IronSightsMode);

    if (!(S26_HUDModes & 1)) {
        S26_HUDModes |= 1;
        BSFixedString_ctor_char(&ScopeMenuMode, "ScopeMenu");
        atexit_atonexit(atexit_HUDMode_QScopeMenu_ScopeMenuMode);
    }
    BSFixedString_ctor_2(&pHealthMeterModesA[7], &ScopeMenuMode);

    atexit_atonexit(atexit_pHealthMeterModesA);
}
}   // namespace ns_init_pHealthMeterModesA

// @f4 0x142a7d110  game/interface/hud/HUDModes.cpp:193
namespace ns_init_pHitIndicatorModesA {
extern int S3_HUDModes;
extern int S16_HUDModes;
extern int S25_HUDModes;
extern int S26_HUDModes;
extern unsigned char AllMode[];
extern unsigned char IronSightsMode[];
extern unsigned char PowerArmorMode[];
extern unsigned char ScopeMenuMode[];
extern unsigned char pHitIndicatorModesA[];
extern unsigned char pHitIndicatorModesA_1_ModeString_pData[];
extern unsigned char pHitIndicatorModesA_2_ModeString_pData[];
extern unsigned char pHitIndicatorModesA_3_ModeString_pData[];
void* BSFixedString_ctor_char(void*, const char*);
void* BSFixedString_ctor_2(void*, void*);
void* atexit_atonexit(void (*)());
void atexit_HUDMode_QAll_AllMode();
void atexit_HUDMode_QIronSights_IronSightsMode();
void atexit_HUDMode_QPowerArmor_PowerArmorMode();
void atexit_HUDMode_QScopeMenu_ScopeMenuMode();
void atexit_pHitIndicatorModesA();

void init_pHitIndicatorModesA()
{
    if ((S3_HUDModes & 1) == 0)
    {
        S3_HUDModes = S3_HUDModes | 1;
        BSFixedString_ctor_char(AllMode, "All");
        atexit_atonexit(atexit_HUDMode_QAll_AllMode);
    }
    BSFixedString_ctor_2(pHitIndicatorModesA, AllMode);
    if ((S25_HUDModes & 1) == 0)
    {
        S25_HUDModes = S25_HUDModes | 1;
        BSFixedString_ctor_char(PowerArmorMode, "PowerArmor");
        atexit_atonexit(atexit_HUDMode_QPowerArmor_PowerArmorMode);
    }
    BSFixedString_ctor_2(pHitIndicatorModesA_1_ModeString_pData, PowerArmorMode);
    if ((S16_HUDModes & 1) == 0)
    {
        S16_HUDModes = S16_HUDModes | 1;
        BSFixedString_ctor_char(IronSightsMode, "IronSights");
        atexit_atonexit(atexit_HUDMode_QIronSights_IronSightsMode);
    }
    BSFixedString_ctor_2(pHitIndicatorModesA_2_ModeString_pData, IronSightsMode);
    if ((S26_HUDModes & 1) == 0)
    {
        S26_HUDModes = S26_HUDModes | 1;
        BSFixedString_ctor_char(ScopeMenuMode, "ScopeMenu");
        atexit_atonexit(atexit_HUDMode_QScopeMenu_ScopeMenuMode);
    }
    BSFixedString_ctor_2(pHitIndicatorModesA_3_ModeString_pData, ScopeMenuMode);
    atexit_atonexit(atexit_pHitIndicatorModesA);
}
}   // namespace ns_init_pHitIndicatorModesA

// @f4 0x142a7d240  game/interface/hud/HUDModes.cpp:183
namespace ns_init_pItemInfoListModesA {
extern int S3_HUDModes;
extern int S9_HUDModes;
extern int S10_HUDModes;
extern int S16_HUDModes;
extern int S25_HUDModes;
extern int S26_HUDModes;
extern unsigned char AllMode[];
extern unsigned char DialogueCameraModeMode[];
extern unsigned char DialogueModeMode[];
extern unsigned char IronSightsMode[];
extern unsigned char PowerArmorMode[];
extern unsigned char ScopeMenuMode[];
extern unsigned char pItemInfoListModesA[];
extern unsigned char pItemInfoListModesA_1_ModeString_pData[];
extern unsigned char pItemInfoListModesA_2_ModeString_pData[];
extern unsigned char pItemInfoListModesA_3_ModeString_pData[];
extern unsigned char pItemInfoListModesA_4_ModeString_pData[];
extern unsigned char pItemInfoListModesA_5_ModeString_pData[];
void* BSFixedString_ctor_char(void*, const char*);
void* BSFixedString_ctor_2(void*, void*);
void* atexit_atonexit(void (*)());
void atexit_HUDMode_QAll_AllMode();
void atexit_HUDMode_QDialogueCameraMode_DialogueCameraModeMode();
void atexit_HUDMode_QDialogueMode_DialogueModeMode();
void atexit_HUDMode_QIronSights_IronSightsMode();
void atexit_HUDMode_QPowerArmor_PowerArmorMode();
void atexit_HUDMode_QScopeMenu_ScopeMenuMode();
void atexit_pItemInfoListModesA();

void init_pItemInfoListModesA()
{
    if ((S3_HUDModes & 1) == 0)
    {
        S3_HUDModes = S3_HUDModes | 1;
        BSFixedString_ctor_char(AllMode, "All");
        atexit_atonexit(atexit_HUDMode_QAll_AllMode);
    }
    BSFixedString_ctor_2(pItemInfoListModesA, AllMode);
    if ((S10_HUDModes & 1) == 0)
    {
        S10_HUDModes = S10_HUDModes | 1;
        BSFixedString_ctor_char(DialogueModeMode, "DialogueMode");
        atexit_atonexit(atexit_HUDMode_QDialogueMode_DialogueModeMode);
    }
    BSFixedString_ctor_2(pItemInfoListModesA_1_ModeString_pData, DialogueModeMode);
    if ((S9_HUDModes & 1) == 0)
    {
        S9_HUDModes = S9_HUDModes | 1;
        BSFixedString_ctor_char(DialogueCameraModeMode, "DialogueCameraMode");
        atexit_atonexit(atexit_HUDMode_QDialogueCameraMode_DialogueCameraModeMode);
    }
    BSFixedString_ctor_2(pItemInfoListModesA_2_ModeString_pData, DialogueCameraModeMode);
    if ((S25_HUDModes & 1) == 0)
    {
        S25_HUDModes = S25_HUDModes | 1;
        BSFixedString_ctor_char(PowerArmorMode, "PowerArmor");
        atexit_atonexit(atexit_HUDMode_QPowerArmor_PowerArmorMode);
    }
    BSFixedString_ctor_2(pItemInfoListModesA_3_ModeString_pData, PowerArmorMode);
    if ((S16_HUDModes & 1) == 0)
    {
        S16_HUDModes = S16_HUDModes | 1;
        BSFixedString_ctor_char(IronSightsMode, "IronSights");
        atexit_atonexit(atexit_HUDMode_QIronSights_IronSightsMode);
    }
    BSFixedString_ctor_2(pItemInfoListModesA_4_ModeString_pData, IronSightsMode);
    if ((S26_HUDModes & 1) == 0)
    {
        S26_HUDModes = S26_HUDModes | 1;
        BSFixedString_ctor_char(ScopeMenuMode, "ScopeMenu");
        atexit_atonexit(atexit_HUDMode_QScopeMenu_ScopeMenuMode);
    }
    BSFixedString_ctor_2(pItemInfoListModesA_5_ModeString_pData, ScopeMenuMode);
    atexit_atonexit(atexit_pItemInfoListModesA);
}
}   // namespace ns_init_pItemInfoListModesA

// @f4 0x142a7d400  game/interface/hud/HUDModes.cpp:281
namespace ns_init_pLocationTextModesA {
class BSFixedString;

void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void BSFixedString_ctor_2(BSFixedString* string, const BSFixedString* other);
int atexit_atonexit(void (*func)());

extern uint32_t S3_HUDModes;
extern BSFixedString AllMode;
void atexit_HUDMode_QAll_AllMode();
extern BSFixedString pLocationTextModesA;
extern uint32_t S2_HUDModes;
extern BSFixedString ActivateTypeModeMode;
void atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode();
extern BSFixedString pLocationTextModesA_1_ModeString_pData;
extern uint32_t S27_HUDModes;
extern BSFixedString SitWaitModeMode;
void atexit_HUDMode_QSitWaitMode_SitWaitModeMode();
extern BSFixedString pLocationTextModesA_2_ModeString_pData;
extern uint32_t S33_HUDModes;
extern BSFixedString VertibirdModeMode;
void atexit_HUDMode_QVertibirdMode_VertibirdModeMode();
extern BSFixedString pLocationTextModesA_3_ModeString_pData;
extern uint32_t S10_HUDModes;
extern BSFixedString DialogueModeMode;
void atexit_HUDMode_QDialogueMode_DialogueModeMode();
extern BSFixedString pLocationTextModesA_4_ModeString_pData;
extern uint32_t S9_HUDModes;
extern BSFixedString DialogueCameraModeMode;
void atexit_HUDMode_QDialogueCameraMode_DialogueCameraModeMode();
extern BSFixedString pLocationTextModesA_5_ModeString_pData;
extern uint32_t S25_HUDModes;
extern BSFixedString PowerArmorMode;
void atexit_HUDMode_QPowerArmor_PowerArmorMode();
extern BSFixedString pLocationTextModesA_6_ModeString_pData;
void atexit_pLocationTextModesA();

// Copies seven guarded static mode-name strings (each created on first use) into this unit's strings and registers
// their cleanup.
void init_pLocationTextModesA()
{
    if (!(S3_HUDModes & 1)) {
        S3_HUDModes |= 1;
        BSFixedString_ctor_char(&AllMode, "All");
        atexit_atonexit(atexit_HUDMode_QAll_AllMode);
    }
    BSFixedString_ctor_2(&pLocationTextModesA, &AllMode);
    if (!(S2_HUDModes & 1)) {
        S2_HUDModes |= 1;
        BSFixedString_ctor_char(&ActivateTypeModeMode, "ActivateTypeMode");
        atexit_atonexit(atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode);
    }
    BSFixedString_ctor_2(&pLocationTextModesA_1_ModeString_pData, &ActivateTypeModeMode);
    if (!(S27_HUDModes & 1)) {
        S27_HUDModes |= 1;
        BSFixedString_ctor_char(&SitWaitModeMode, "SitWaitMode");
        atexit_atonexit(atexit_HUDMode_QSitWaitMode_SitWaitModeMode);
    }
    BSFixedString_ctor_2(&pLocationTextModesA_2_ModeString_pData, &SitWaitModeMode);
    if (!(S33_HUDModes & 1)) {
        S33_HUDModes |= 1;
        BSFixedString_ctor_char(&VertibirdModeMode, "VertibirdMode");
        atexit_atonexit(atexit_HUDMode_QVertibirdMode_VertibirdModeMode);
    }
    BSFixedString_ctor_2(&pLocationTextModesA_3_ModeString_pData, &VertibirdModeMode);
    if (!(S10_HUDModes & 1)) {
        S10_HUDModes |= 1;
        BSFixedString_ctor_char(&DialogueModeMode, "DialogueMode");
        atexit_atonexit(atexit_HUDMode_QDialogueMode_DialogueModeMode);
    }
    BSFixedString_ctor_2(&pLocationTextModesA_4_ModeString_pData, &DialogueModeMode);
    if (!(S9_HUDModes & 1)) {
        S9_HUDModes |= 1;
        BSFixedString_ctor_char(&DialogueCameraModeMode, "DialogueCameraMode");
        atexit_atonexit(atexit_HUDMode_QDialogueCameraMode_DialogueCameraModeMode);
    }
    BSFixedString_ctor_2(&pLocationTextModesA_5_ModeString_pData, &DialogueCameraModeMode);
    if (!(S25_HUDModes & 1)) {
        S25_HUDModes |= 1;
        BSFixedString_ctor_char(&PowerArmorMode, "PowerArmor");
        atexit_atonexit(atexit_HUDMode_QPowerArmor_PowerArmorMode);
    }
    BSFixedString_ctor_2(&pLocationTextModesA_6_ModeString_pData, &PowerArmorMode);
    atexit_atonexit(atexit_pLocationTextModesA);
}
}   // namespace ns_init_pLocationTextModesA

// @f4 0x142a7d600  game/interface/hud/HUDModes.cpp:125
namespace ns_init_pMessagesModesA {
// Builds a table of interface mode names (VATS, VATSPlayback, ActivateTypeMode, ...): each name is a function-local static
// string (constructed once, destroyed at exit) copied into its slot, and the table itself is destroyed at exit.

// A pooled, reference-counted string handle.
struct BSFixedString;

extern const char str_All[];
extern BSFixedString AllMode;
extern uint32_t S3_HUDModes;
void atexit_HUDMode_QAll_AllMode();
extern BSFixedString VATSMode;
extern uint32_t S31_HUDModes;
void atexit_HUDMode_QVATS_VATSMode();
extern BSFixedString VATSPlaybackMode;
extern uint32_t S32_HUDModes;
void atexit_HUDMode_QVATSPlayback_VATSPlaybackMode();
extern BSFixedString ActivateTypeModeMode;
extern uint32_t S2_HUDModes;
void atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode();
extern BSFixedString SitWaitModeMode;
extern uint32_t S27_HUDModes;
void atexit_HUDMode_QSitWaitMode_SitWaitModeMode();
extern BSFixedString VertibirdModeMode;
extern uint32_t S33_HUDModes;
void atexit_HUDMode_QVertibirdMode_VertibirdModeMode();
extern BSFixedString DialogueModeMode;
extern uint32_t S10_HUDModes;
void atexit_HUDMode_QDialogueMode_DialogueModeMode();
extern BSFixedString DialogueCameraModeMode;
extern uint32_t S9_HUDModes;
void atexit_HUDMode_QDialogueCameraMode_DialogueCameraModeMode();
extern BSFixedString HolotapeMode;
extern uint32_t S13_HUDModes;
void atexit_HUDMode_QHolotape_HolotapeMode();
extern BSFixedString PipboyMode;
extern uint32_t S24_HUDModes;
void atexit_HUDMode_QPipboy_PipboyMode();
extern BSFixedString TerminalModeMode;
extern uint32_t S30_HUDModes;
void atexit_HUDMode_QTerminalMode_TerminalModeMode();
extern BSFixedString PowerArmorMode;
extern uint32_t S25_HUDModes;
void atexit_HUDMode_QPowerArmor_PowerArmorMode();
extern BSFixedString IronSightsMode;
extern uint32_t S16_HUDModes;
void atexit_HUDMode_QIronSights_IronSightsMode();
extern BSFixedString ScopeMenuMode;
extern uint32_t S26_HUDModes;
void atexit_HUDMode_QScopeMenu_ScopeMenuMode();
extern BSFixedString WorkshopModeMode;
extern uint32_t S34_HUDModes;
void atexit_HUDMode_QWorkshopMode_WorkshopModeMode();
extern BSFixedString InspectModeMode;
extern uint32_t S14_HUDModes;
void atexit_HUDMode_QInspectMode_InspectModeMode();
extern BSFixedString ContainerModeMode;
extern uint32_t S8_HUDModes;
void atexit_HUDMode_QContainerMode_ContainerModeMode();
extern BSFixedString CharGen_InitMode;
extern uint32_t S6_HUDModes;
void atexit_HUDMode_QCharGen_Init_CharGen_InitMode();
extern BSFixedString CharGen_WalkingToVaultMode;
extern uint32_t S7_HUDModes;
void atexit_HUDMode_QCharGen_WalkingToVault_CharGen_WalkingToVaultMode();
extern BSFixedString pMessagesModesA;
extern BSFixedString pMessagesModesA_1_ModeString_pData;
extern BSFixedString pMessagesModesA_2_ModeString_pData;
extern BSFixedString pMessagesModesA_3_ModeString_pData;
extern BSFixedString pMessagesModesA_4_ModeString_pData;
extern BSFixedString pMessagesModesA_5_ModeString_pData;
extern BSFixedString pMessagesModesA_6_ModeString_pData;
extern BSFixedString pMessagesModesA_7_ModeString_pData;
extern BSFixedString pMessagesModesA_8_ModeString_pData;
extern BSFixedString pMessagesModesA_9_ModeString_pData;
extern BSFixedString pMessagesModesA_10_ModeString_pData;
extern BSFixedString pMessagesModesA_11_ModeString_pData;
extern BSFixedString pMessagesModesA_12_ModeString_pData;
extern BSFixedString pMessagesModesA_13_ModeString_pData;
extern BSFixedString pMessagesModesA_14_ModeString_pData;
extern BSFixedString pMessagesModesA_15_ModeString_pData;
extern BSFixedString pMessagesModesA_16_ModeString_pData;
extern BSFixedString pMessagesModesA_17_ModeString_pData;
extern BSFixedString pMessagesModesA_18_ModeString_pData;
extern BSFixedString pMessagesModesA_19_ModeString_pData;
extern BSFixedString pMessagesModesA_20_ModeString_pData;

BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
BSFixedString* BSFixedString_ctor_2(BSFixedString* string, const BSFixedString* other);
int atexit_atonexit(void (*function)());
void atexit_pMessagesModesA();

static inline void InstallName(BSFixedString& destination, BSFixedString& name,
                               uint32_t& initialized, const char* text, void (*cleanup)())
{
    if (!(initialized & 1)) {
        initialized |= 1;
        BSFixedString_ctor_char(&name, text);
        atexit_atonexit(cleanup);
    }
    BSFixedString_ctor_2(&destination, &name);
}

int init_pMessagesModesA()
{
    InstallName(pMessagesModesA, AllMode, S3_HUDModes, str_All, atexit_HUDMode_QAll_AllMode);
    InstallName(pMessagesModesA_1_ModeString_pData, VATSMode, S31_HUDModes, "VATS", atexit_HUDMode_QVATS_VATSMode);
    InstallName(pMessagesModesA_2_ModeString_pData, VATSPlaybackMode, S32_HUDModes, "VATSPlayback", atexit_HUDMode_QVATSPlayback_VATSPlaybackMode);
    InstallName(pMessagesModesA_3_ModeString_pData, ActivateTypeModeMode, S2_HUDModes, "ActivateTypeMode", atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode);
    InstallName(pMessagesModesA_4_ModeString_pData, SitWaitModeMode, S27_HUDModes, "SitWaitMode", atexit_HUDMode_QSitWaitMode_SitWaitModeMode);
    InstallName(pMessagesModesA_5_ModeString_pData, VertibirdModeMode, S33_HUDModes, "VertibirdMode", atexit_HUDMode_QVertibirdMode_VertibirdModeMode);
    InstallName(pMessagesModesA_6_ModeString_pData, DialogueModeMode, S10_HUDModes, "DialogueMode", atexit_HUDMode_QDialogueMode_DialogueModeMode);
    InstallName(pMessagesModesA_7_ModeString_pData, DialogueCameraModeMode, S9_HUDModes, "DialogueCameraMode", atexit_HUDMode_QDialogueCameraMode_DialogueCameraModeMode);
    InstallName(pMessagesModesA_8_ModeString_pData, VATSMode, S31_HUDModes, "VATS", atexit_HUDMode_QVATS_VATSMode);
    InstallName(pMessagesModesA_9_ModeString_pData, VATSPlaybackMode, S32_HUDModes, "VATSPlayback", atexit_HUDMode_QVATSPlayback_VATSPlaybackMode);
    InstallName(pMessagesModesA_10_ModeString_pData, HolotapeMode, S13_HUDModes, "Holotape", atexit_HUDMode_QHolotape_HolotapeMode);
    InstallName(pMessagesModesA_11_ModeString_pData, PipboyMode, S24_HUDModes, "Pipboy", atexit_HUDMode_QPipboy_PipboyMode);
    InstallName(pMessagesModesA_12_ModeString_pData, TerminalModeMode, S30_HUDModes, "TerminalMode", atexit_HUDMode_QTerminalMode_TerminalModeMode);
    InstallName(pMessagesModesA_13_ModeString_pData, PowerArmorMode, S25_HUDModes, "PowerArmor", atexit_HUDMode_QPowerArmor_PowerArmorMode);
    InstallName(pMessagesModesA_14_ModeString_pData, IronSightsMode, S16_HUDModes, "IronSights", atexit_HUDMode_QIronSights_IronSightsMode);
    InstallName(pMessagesModesA_15_ModeString_pData, ScopeMenuMode, S26_HUDModes, "ScopeMenu", atexit_HUDMode_QScopeMenu_ScopeMenuMode);
    InstallName(pMessagesModesA_16_ModeString_pData, WorkshopModeMode, S34_HUDModes, "WorkshopMode", atexit_HUDMode_QWorkshopMode_WorkshopModeMode);
    InstallName(pMessagesModesA_17_ModeString_pData, InspectModeMode, S14_HUDModes, "InspectMode", atexit_HUDMode_QInspectMode_InspectModeMode);
    InstallName(pMessagesModesA_18_ModeString_pData, ContainerModeMode, S8_HUDModes, "ContainerMode", atexit_HUDMode_QContainerMode_ContainerModeMode);
    InstallName(pMessagesModesA_19_ModeString_pData, CharGen_InitMode, S6_HUDModes, "CharGen_Init", atexit_HUDMode_QCharGen_Init_CharGen_InitMode);
    InstallName(pMessagesModesA_20_ModeString_pData, CharGen_WalkingToVaultMode, S7_HUDModes, "CharGen_WalkingToVault", atexit_HUDMode_QCharGen_WalkingToVault_CharGen_WalkingToVaultMode);
    return atexit_atonexit(atexit_pMessagesModesA);
}
}   // namespace ns_init_pMessagesModesA

// @f4 0x142a7dbc0  game/interface/hud/HUDModes.cpp:232
namespace ns_init_pPerkVaultBoyModesA {
struct BSFixedString;
BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
BSFixedString* BSFixedString_ctor_2(BSFixedString* string, const BSFixedString* other);
int atexit_atonexit(void (*cleanup)());

extern BSFixedString ActivateTypeModeMode;
extern BSFixedString AllMode;
extern BSFixedString ContainerModeMode;
extern BSFixedString DialogueCameraModeMode;
extern BSFixedString DialogueModeMode;
extern BSFixedString FurnitureEnterExitMode;
extern BSFixedString HolotapeMode;
extern BSFixedString InsideMemoryMode;
extern BSFixedString IronSightsMode;
extern BSFixedString LockpickingModeMode;
extern BSFixedString MovementDisabledMode;
extern BSFixedString PipboyMode;
extern BSFixedString PowerArmorMode;
extern BSFixedString ScopeMenuMode;
extern BSFixedString SitWaitModeMode;
extern BSFixedString TerminalModeMode;
extern BSFixedString VATSMode;
extern BSFixedString VATSPlaybackMode;
extern BSFixedString VertibirdModeMode;
extern BSFixedString WorkshopModeMode;
extern BSFixedString pPerkVaultBoyModesA;
extern BSFixedString pPerkVaultBoyModesA_1_ModeString_pData;
extern BSFixedString pPerkVaultBoyModesA_2_ModeString_pData;
extern BSFixedString pPerkVaultBoyModesA_3_ModeString_pData;
extern BSFixedString pPerkVaultBoyModesA_4_ModeString_pData;
extern BSFixedString pPerkVaultBoyModesA_5_ModeString_pData;
extern BSFixedString pPerkVaultBoyModesA_6_ModeString_pData;
extern BSFixedString pPerkVaultBoyModesA_7_ModeString_pData;
extern BSFixedString pPerkVaultBoyModesA_8_ModeString_pData;
extern BSFixedString pPerkVaultBoyModesA_9_ModeString_pData;
extern BSFixedString pPerkVaultBoyModesA_10_ModeString_pData;
extern BSFixedString pPerkVaultBoyModesA_11_ModeString_pData;
extern BSFixedString pPerkVaultBoyModesA_12_ModeString_pData;
extern BSFixedString pPerkVaultBoyModesA_13_ModeString_pData;
extern BSFixedString pPerkVaultBoyModesA_14_ModeString_pData;
extern BSFixedString pPerkVaultBoyModesA_15_ModeString_pData;
extern BSFixedString pPerkVaultBoyModesA_16_ModeString_pData;
extern BSFixedString pPerkVaultBoyModesA_17_ModeString_pData;
extern BSFixedString pPerkVaultBoyModesA_18_ModeString_pData;
extern BSFixedString pPerkVaultBoyModesA_19_ModeString_pData;
extern const char str_All[];
extern uint32_t S2_HUDModes;
extern uint32_t S3_HUDModes;
extern uint32_t S8_HUDModes;
extern uint32_t S9_HUDModes;
extern uint32_t S10_HUDModes;
extern uint32_t S12_HUDModes;
extern uint32_t S13_HUDModes;
extern uint32_t S15_HUDModes;
extern uint32_t S16_HUDModes;
extern uint32_t S18_HUDModes;
extern uint32_t S21_HUDModes;
extern uint32_t S24_HUDModes;
extern uint32_t S25_HUDModes;
extern uint32_t S26_HUDModes;
extern uint32_t S27_HUDModes;
extern uint32_t S30_HUDModes;
extern uint32_t S31_HUDModes;
extern uint32_t S32_HUDModes;
extern uint32_t S33_HUDModes;
extern uint32_t S34_HUDModes;
void atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode();
void atexit_HUDMode_QAll_AllMode();
void atexit_HUDMode_QContainerMode_ContainerModeMode();
void atexit_HUDMode_QDialogueCameraMode_DialogueCameraModeMode();
void atexit_HUDMode_QDialogueMode_DialogueModeMode();
void atexit_HUDMode_QFurnitureEnterExit_FurnitureEnterExitMode();
void atexit_HUDMode_QHolotape_HolotapeMode();
void atexit_HUDMode_QInsideMemory_InsideMemoryMode();
void atexit_HUDMode_QIronSights_IronSightsMode();
void atexit_HUDMode_QLockpickingMode_LockpickingModeMode();
void atexit_HUDMode_QMovementDisabled_MovementDisabledMode();
void atexit_HUDMode_QPipboy_PipboyMode();
void atexit_HUDMode_QPowerArmor_PowerArmorMode();
void atexit_HUDMode_QScopeMenu_ScopeMenuMode();
void atexit_HUDMode_QSitWaitMode_SitWaitModeMode();
void atexit_HUDMode_QTerminalMode_TerminalModeMode();
void atexit_HUDMode_QVATS_VATSMode();
void atexit_HUDMode_QVATSPlayback_VATSPlaybackMode();
void atexit_HUDMode_QVertibirdMode_VertibirdModeMode();
void atexit_HUDMode_QWorkshopMode_WorkshopModeMode();
void atexit_pPerkVaultBoyModesA();

static inline void InstallName(BSFixedString& destination, BSFixedString& name,
                               uint32_t& initialized, const char* text, void (*cleanup)())
{
    if (!(initialized & 1)) {
        initialized |= 1;
        BSFixedString_ctor_char(&name, text);
        atexit_atonexit(cleanup);
    }
    BSFixedString_ctor_2(&destination, &name);
}

int init_pPerkVaultBoyModesA()
{
    InstallName(pPerkVaultBoyModesA, AllMode, S3_HUDModes, str_All, atexit_HUDMode_QAll_AllMode);
    InstallName(pPerkVaultBoyModesA_1_ModeString_pData, VATSMode, S31_HUDModes, "VATS", atexit_HUDMode_QVATS_VATSMode);
    InstallName(pPerkVaultBoyModesA_2_ModeString_pData, VATSPlaybackMode, S32_HUDModes, "VATSPlayback", atexit_HUDMode_QVATSPlayback_VATSPlaybackMode);
    InstallName(pPerkVaultBoyModesA_3_ModeString_pData, ContainerModeMode, S8_HUDModes, "ContainerMode", atexit_HUDMode_QContainerMode_ContainerModeMode);
    InstallName(pPerkVaultBoyModesA_4_ModeString_pData, DialogueModeMode, S10_HUDModes, "DialogueMode", atexit_HUDMode_QDialogueMode_DialogueModeMode);
    InstallName(pPerkVaultBoyModesA_5_ModeString_pData, DialogueCameraModeMode, S9_HUDModes, "DialogueCameraMode", atexit_HUDMode_QDialogueCameraMode_DialogueCameraModeMode);
    InstallName(pPerkVaultBoyModesA_6_ModeString_pData, ActivateTypeModeMode, S2_HUDModes, "ActivateTypeMode", atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode);
    InstallName(pPerkVaultBoyModesA_7_ModeString_pData, SitWaitModeMode, S27_HUDModes, "SitWaitMode", atexit_HUDMode_QSitWaitMode_SitWaitModeMode);
    InstallName(pPerkVaultBoyModesA_8_ModeString_pData, VertibirdModeMode, S33_HUDModes, "VertibirdMode", atexit_HUDMode_QVertibirdMode_VertibirdModeMode);
    InstallName(pPerkVaultBoyModesA_9_ModeString_pData, TerminalModeMode, S30_HUDModes, "TerminalMode", atexit_HUDMode_QTerminalMode_TerminalModeMode);
    InstallName(pPerkVaultBoyModesA_10_ModeString_pData, MovementDisabledMode, S21_HUDModes, "MovementDisabled", atexit_HUDMode_QMovementDisabled_MovementDisabledMode);
    InstallName(pPerkVaultBoyModesA_11_ModeString_pData, LockpickingModeMode, S18_HUDModes, "LockpickingMode", atexit_HUDMode_QLockpickingMode_LockpickingModeMode);
    InstallName(pPerkVaultBoyModesA_12_ModeString_pData, PowerArmorMode, S25_HUDModes, "PowerArmor", atexit_HUDMode_QPowerArmor_PowerArmorMode);
    InstallName(pPerkVaultBoyModesA_13_ModeString_pData, IronSightsMode, S16_HUDModes, "IronSights", atexit_HUDMode_QIronSights_IronSightsMode);
    InstallName(pPerkVaultBoyModesA_14_ModeString_pData, ScopeMenuMode, S26_HUDModes, "ScopeMenu", atexit_HUDMode_QScopeMenu_ScopeMenuMode);
    InstallName(pPerkVaultBoyModesA_15_ModeString_pData, WorkshopModeMode, S34_HUDModes, "WorkshopMode", atexit_HUDMode_QWorkshopMode_WorkshopModeMode);
    InstallName(pPerkVaultBoyModesA_16_ModeString_pData, HolotapeMode, S13_HUDModes, "Holotape", atexit_HUDMode_QHolotape_HolotapeMode);
    InstallName(pPerkVaultBoyModesA_17_ModeString_pData, PipboyMode, S24_HUDModes, "Pipboy", atexit_HUDMode_QPipboy_PipboyMode);
    InstallName(pPerkVaultBoyModesA_18_ModeString_pData, FurnitureEnterExitMode, S12_HUDModes, "FurnitureEnterExit", atexit_HUDMode_QFurnitureEnterExit_FurnitureEnterExitMode);
    InstallName(pPerkVaultBoyModesA_19_ModeString_pData, InsideMemoryMode, S15_HUDModes, "InsideMemory", atexit_HUDMode_QInsideMemory_InsideMemoryMode);
    return atexit_atonexit(atexit_pPerkVaultBoyModesA);
}
}   // namespace ns_init_pPerkVaultBoyModesA

// @f4 0x142a7e140  game/interface/hud/HUDModes.cpp:71
namespace ns_init_pPowerArmorGeometryModesA {

extern FixedString* BSFixedString_ctor_char(FixedString* result, const char* name);
extern FixedString* BSFixedString_ctor_2(FixedString* result, const FixedString* source);
extern int atexit_atonexit(void (*callback)());
extern void atexit_pPowerArmorGeometryModesA();
extern FixedString pPowerArmorGeometryModesA[9];

extern FixedString PowerArmorMode;
extern unsigned S25_HUDModes;
extern void atexit_HUDMode_QPowerArmor_PowerArmorMode();

extern FixedString ActivateTypeModeMode;
extern unsigned S2_HUDModes;
extern void atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode();

extern FixedString DialogueModeMode;
extern unsigned S10_HUDModes;
extern void atexit_HUDMode_QDialogueMode_DialogueModeMode();

extern FixedString HolotapeMode;
extern unsigned S13_HUDModes;
extern void atexit_HUDMode_QHolotape_HolotapeMode();

extern FixedString MovementDisabledMode;
extern unsigned S21_HUDModes;
extern void atexit_HUDMode_QMovementDisabled_MovementDisabledMode();

extern FixedString PipboyMode;
extern unsigned S24_HUDModes;
extern void atexit_HUDMode_QPipboy_PipboyMode();

extern FixedString IronSightsMode;
extern unsigned S16_HUDModes;
extern void atexit_HUDMode_QIronSights_IronSightsMode();

extern FixedString VertibirdModeMode;
extern unsigned S33_HUDModes;
extern void atexit_HUDMode_QVertibirdMode_VertibirdModeMode();

extern FixedString FurnitureEnterExitMode;
extern unsigned S12_HUDModes;
extern void atexit_HUDMode_QFurnitureEnterExit_FurnitureEnterExitMode();

void init_pPowerArmorGeometryModesA()
{
    if (!(S25_HUDModes & 1)) {
        S25_HUDModes |= 1;
        BSFixedString_ctor_char(&PowerArmorMode, "PowerArmor");
        atexit_atonexit(atexit_HUDMode_QPowerArmor_PowerArmorMode);
    }
    BSFixedString_ctor_2(&pPowerArmorGeometryModesA[0], &PowerArmorMode);

    if (!(S2_HUDModes & 1)) {
        S2_HUDModes |= 1;
        BSFixedString_ctor_char(&ActivateTypeModeMode, "ActivateTypeMode");
        atexit_atonexit(atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode);
    }
    BSFixedString_ctor_2(&pPowerArmorGeometryModesA[1], &ActivateTypeModeMode);

    if (!(S10_HUDModes & 1)) {
        S10_HUDModes |= 1;
        BSFixedString_ctor_char(&DialogueModeMode, "DialogueMode");
        atexit_atonexit(atexit_HUDMode_QDialogueMode_DialogueModeMode);
    }
    BSFixedString_ctor_2(&pPowerArmorGeometryModesA[2], &DialogueModeMode);

    if (!(S13_HUDModes & 1)) {
        S13_HUDModes |= 1;
        BSFixedString_ctor_char(&HolotapeMode, "Holotape");
        atexit_atonexit(atexit_HUDMode_QHolotape_HolotapeMode);
    }
    BSFixedString_ctor_2(&pPowerArmorGeometryModesA[3], &HolotapeMode);

    if (!(S21_HUDModes & 1)) {
        S21_HUDModes |= 1;
        BSFixedString_ctor_char(&MovementDisabledMode, "MovementDisabled");
        atexit_atonexit(atexit_HUDMode_QMovementDisabled_MovementDisabledMode);
    }
    BSFixedString_ctor_2(&pPowerArmorGeometryModesA[4], &MovementDisabledMode);

    if (!(S24_HUDModes & 1)) {
        S24_HUDModes |= 1;
        BSFixedString_ctor_char(&PipboyMode, "Pipboy");
        atexit_atonexit(atexit_HUDMode_QPipboy_PipboyMode);
    }
    BSFixedString_ctor_2(&pPowerArmorGeometryModesA[5], &PipboyMode);

    if (!(S16_HUDModes & 1)) {
        S16_HUDModes |= 1;
        BSFixedString_ctor_char(&IronSightsMode, "IronSights");
        atexit_atonexit(atexit_HUDMode_QIronSights_IronSightsMode);
    }
    BSFixedString_ctor_2(&pPowerArmorGeometryModesA[6], &IronSightsMode);

    if (!(S33_HUDModes & 1)) {
        S33_HUDModes |= 1;
        BSFixedString_ctor_char(&VertibirdModeMode, "VertibirdMode");
        atexit_atonexit(atexit_HUDMode_QVertibirdMode_VertibirdModeMode);
    }
    BSFixedString_ctor_2(&pPowerArmorGeometryModesA[7], &VertibirdModeMode);

    if (!(S12_HUDModes & 1)) {
        S12_HUDModes |= 1;
        BSFixedString_ctor_char(&FurnitureEnterExitMode, "FurnitureEnterExit");
        atexit_atonexit(atexit_HUDMode_QFurnitureEnterExit_FurnitureEnterExitMode);
    }
    BSFixedString_ctor_2(&pPowerArmorGeometryModesA[8], &FurnitureEnterExitMode);

    atexit_atonexit(atexit_pPowerArmorGeometryModesA);
}
}   // namespace ns_init_pPowerArmorGeometryModesA

// @f4 0x142a7e3d0  game/interface/hud/HUDModes.cpp:257
namespace ns_init_pQuestUpdateModesA {
struct BSFixedString;
BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
BSFixedString* BSFixedString_ctor_2(BSFixedString* string, const BSFixedString* other);
int atexit_atonexit(void (*cleanup)());

extern BSFixedString ActivateTypeModeMode;
extern BSFixedString AllMode;
extern BSFixedString ContainerModeMode;
extern BSFixedString DialogueCameraModeMode;
extern BSFixedString DialogueModeMode;
extern BSFixedString FurnitureEnterExitMode;
extern BSFixedString HolotapeMode;
extern BSFixedString InsideMemoryMode;
extern BSFixedString IronSightsMode;
extern BSFixedString LockpickingModeMode;
extern BSFixedString MovementDisabledMode;
extern BSFixedString PipboyMode;
extern BSFixedString PowerArmorMode;
extern BSFixedString ScopeMenuMode;
extern BSFixedString SitWaitModeMode;
extern BSFixedString TerminalModeMode;
extern BSFixedString VATSMode;
extern BSFixedString VATSPlaybackMode;
extern BSFixedString VertibirdModeMode;
extern BSFixedString WorkshopModeMode;
extern BSFixedString pQuestUpdateModesA;
extern BSFixedString pQuestUpdateModesA_1_ModeString_pData;
extern BSFixedString pQuestUpdateModesA_2_ModeString_pData;
extern BSFixedString pQuestUpdateModesA_3_ModeString_pData;
extern BSFixedString pQuestUpdateModesA_4_ModeString_pData;
extern BSFixedString pQuestUpdateModesA_5_ModeString_pData;
extern BSFixedString pQuestUpdateModesA_6_ModeString_pData;
extern BSFixedString pQuestUpdateModesA_7_ModeString_pData;
extern BSFixedString pQuestUpdateModesA_8_ModeString_pData;
extern BSFixedString pQuestUpdateModesA_9_ModeString_pData;
extern BSFixedString pQuestUpdateModesA_10_ModeString_pData;
extern BSFixedString pQuestUpdateModesA_11_ModeString_pData;
extern BSFixedString pQuestUpdateModesA_12_ModeString_pData;
extern BSFixedString pQuestUpdateModesA_13_ModeString_pData;
extern BSFixedString pQuestUpdateModesA_14_ModeString_pData;
extern BSFixedString pQuestUpdateModesA_15_ModeString_pData;
extern BSFixedString pQuestUpdateModesA_16_ModeString_pData;
extern BSFixedString pQuestUpdateModesA_17_ModeString_pData;
extern BSFixedString pQuestUpdateModesA_18_ModeString_pData;
extern BSFixedString pQuestUpdateModesA_19_ModeString_pData;
extern const char str_All[];
extern uint32_t S2_HUDModes;
extern uint32_t S3_HUDModes;
extern uint32_t S8_HUDModes;
extern uint32_t S9_HUDModes;
extern uint32_t S10_HUDModes;
extern uint32_t S12_HUDModes;
extern uint32_t S13_HUDModes;
extern uint32_t S15_HUDModes;
extern uint32_t S16_HUDModes;
extern uint32_t S18_HUDModes;
extern uint32_t S21_HUDModes;
extern uint32_t S24_HUDModes;
extern uint32_t S25_HUDModes;
extern uint32_t S26_HUDModes;
extern uint32_t S27_HUDModes;
extern uint32_t S30_HUDModes;
extern uint32_t S31_HUDModes;
extern uint32_t S32_HUDModes;
extern uint32_t S33_HUDModes;
extern uint32_t S34_HUDModes;
void atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode();
void atexit_HUDMode_QAll_AllMode();
void atexit_HUDMode_QContainerMode_ContainerModeMode();
void atexit_HUDMode_QDialogueCameraMode_DialogueCameraModeMode();
void atexit_HUDMode_QDialogueMode_DialogueModeMode();
void atexit_HUDMode_QFurnitureEnterExit_FurnitureEnterExitMode();
void atexit_HUDMode_QHolotape_HolotapeMode();
void atexit_HUDMode_QInsideMemory_InsideMemoryMode();
void atexit_HUDMode_QIronSights_IronSightsMode();
void atexit_HUDMode_QLockpickingMode_LockpickingModeMode();
void atexit_HUDMode_QMovementDisabled_MovementDisabledMode();
void atexit_HUDMode_QPipboy_PipboyMode();
void atexit_HUDMode_QPowerArmor_PowerArmorMode();
void atexit_HUDMode_QScopeMenu_ScopeMenuMode();
void atexit_HUDMode_QSitWaitMode_SitWaitModeMode();
void atexit_HUDMode_QTerminalMode_TerminalModeMode();
void atexit_HUDMode_QVATS_VATSMode();
void atexit_HUDMode_QVATSPlayback_VATSPlaybackMode();
void atexit_HUDMode_QVertibirdMode_VertibirdModeMode();
void atexit_HUDMode_QWorkshopMode_WorkshopModeMode();
void atexit_pQuestUpdateModesA();

static inline void InstallName(BSFixedString& destination, BSFixedString& name,
                               uint32_t& initialized, const char* text, void (*cleanup)())
{
    if (!(initialized & 1)) {
        initialized |= 1;
        BSFixedString_ctor_char(&name, text);
        atexit_atonexit(cleanup);
    }
    BSFixedString_ctor_2(&destination, &name);
}

int init_pQuestUpdateModesA()
{
    InstallName(pQuestUpdateModesA, AllMode, S3_HUDModes, str_All, atexit_HUDMode_QAll_AllMode);
    InstallName(pQuestUpdateModesA_1_ModeString_pData, VATSMode, S31_HUDModes, "VATS", atexit_HUDMode_QVATS_VATSMode);
    InstallName(pQuestUpdateModesA_2_ModeString_pData, VATSPlaybackMode, S32_HUDModes, "VATSPlayback", atexit_HUDMode_QVATSPlayback_VATSPlaybackMode);
    InstallName(pQuestUpdateModesA_3_ModeString_pData, ContainerModeMode, S8_HUDModes, "ContainerMode", atexit_HUDMode_QContainerMode_ContainerModeMode);
    InstallName(pQuestUpdateModesA_4_ModeString_pData, DialogueModeMode, S10_HUDModes, "DialogueMode", atexit_HUDMode_QDialogueMode_DialogueModeMode);
    InstallName(pQuestUpdateModesA_5_ModeString_pData, DialogueCameraModeMode, S9_HUDModes, "DialogueCameraMode", atexit_HUDMode_QDialogueCameraMode_DialogueCameraModeMode);
    InstallName(pQuestUpdateModesA_6_ModeString_pData, ActivateTypeModeMode, S2_HUDModes, "ActivateTypeMode", atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode);
    InstallName(pQuestUpdateModesA_7_ModeString_pData, SitWaitModeMode, S27_HUDModes, "SitWaitMode", atexit_HUDMode_QSitWaitMode_SitWaitModeMode);
    InstallName(pQuestUpdateModesA_8_ModeString_pData, VertibirdModeMode, S33_HUDModes, "VertibirdMode", atexit_HUDMode_QVertibirdMode_VertibirdModeMode);
    InstallName(pQuestUpdateModesA_9_ModeString_pData, TerminalModeMode, S30_HUDModes, "TerminalMode", atexit_HUDMode_QTerminalMode_TerminalModeMode);
    InstallName(pQuestUpdateModesA_10_ModeString_pData, MovementDisabledMode, S21_HUDModes, "MovementDisabled", atexit_HUDMode_QMovementDisabled_MovementDisabledMode);
    InstallName(pQuestUpdateModesA_11_ModeString_pData, LockpickingModeMode, S18_HUDModes, "LockpickingMode", atexit_HUDMode_QLockpickingMode_LockpickingModeMode);
    InstallName(pQuestUpdateModesA_12_ModeString_pData, PowerArmorMode, S25_HUDModes, "PowerArmor", atexit_HUDMode_QPowerArmor_PowerArmorMode);
    InstallName(pQuestUpdateModesA_13_ModeString_pData, IronSightsMode, S16_HUDModes, "IronSights", atexit_HUDMode_QIronSights_IronSightsMode);
    InstallName(pQuestUpdateModesA_14_ModeString_pData, ScopeMenuMode, S26_HUDModes, "ScopeMenu", atexit_HUDMode_QScopeMenu_ScopeMenuMode);
    InstallName(pQuestUpdateModesA_15_ModeString_pData, WorkshopModeMode, S34_HUDModes, "WorkshopMode", atexit_HUDMode_QWorkshopMode_WorkshopModeMode);
    InstallName(pQuestUpdateModesA_16_ModeString_pData, HolotapeMode, S13_HUDModes, "Holotape", atexit_HUDMode_QHolotape_HolotapeMode);
    InstallName(pQuestUpdateModesA_17_ModeString_pData, PipboyMode, S24_HUDModes, "Pipboy", atexit_HUDMode_QPipboy_PipboyMode);
    InstallName(pQuestUpdateModesA_18_ModeString_pData, FurnitureEnterExitMode, S12_HUDModes, "FurnitureEnterExit", atexit_HUDMode_QFurnitureEnterExit_FurnitureEnterExitMode);
    InstallName(pQuestUpdateModesA_19_ModeString_pData, InsideMemoryMode, S15_HUDModes, "InsideMemory", atexit_HUDMode_QInsideMemory_InsideMemoryMode);
    return atexit_atonexit(atexit_pQuestUpdateModesA);
}
}   // namespace ns_init_pQuestUpdateModesA

// @f4 0x142a7e950  game/interface/hud/HUDModes.cpp:388
namespace ns_init_pRadiationMeterModesA {

extern FixedString* BSFixedString_ctor_char(FixedString* result, const char* name);
extern FixedString* BSFixedString_ctor_2(FixedString* result, const FixedString* source);
extern int atexit_atonexit(void (*callback)());
extern void atexit_pRadiationMeterModesA();

extern FixedString pRadiationMeterModesA[10];

extern FixedString AllMode;
extern unsigned S3_HUDModes;
extern void atexit_HUDMode_QAll_AllMode();

extern FixedString ActivateTypeModeMode;
extern unsigned S2_HUDModes;
extern void atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode();

extern FixedString SitWaitModeMode;
extern unsigned S27_HUDModes;
extern void atexit_HUDMode_QSitWaitMode_SitWaitModeMode();

extern FixedString VertibirdModeMode;
extern unsigned S33_HUDModes;
extern void atexit_HUDMode_QVertibirdMode_VertibirdModeMode();

extern FixedString DialogueModeMode;
extern unsigned S10_HUDModes;
extern void atexit_HUDMode_QDialogueMode_DialogueModeMode();

extern FixedString VATSMode;
extern unsigned S31_HUDModes;
extern void atexit_HUDMode_QVATS_VATSMode();

extern FixedString IronSightsMode;
extern unsigned S16_HUDModes;
extern void atexit_HUDMode_QIronSights_IronSightsMode();

extern FixedString ScopeMenuMode;
extern unsigned S26_HUDModes;
extern void atexit_HUDMode_QScopeMenu_ScopeMenuMode();

extern FixedString PipboyMode;
extern unsigned S24_HUDModes;
extern void atexit_HUDMode_QPipboy_PipboyMode();

extern FixedString WorkshopModeMode;
extern unsigned S34_HUDModes;
extern void atexit_HUDMode_QWorkshopMode_WorkshopModeMode();

void init_pRadiationMeterModesA()
{
    if (!(S3_HUDModes & 1)) {
        S3_HUDModes |= 1;
        BSFixedString_ctor_char(&AllMode, "All");
        atexit_atonexit(atexit_HUDMode_QAll_AllMode);
    }
    BSFixedString_ctor_2(&pRadiationMeterModesA[0], &AllMode);

    if (!(S2_HUDModes & 1)) {
        S2_HUDModes |= 1;
        BSFixedString_ctor_char(&ActivateTypeModeMode, "ActivateTypeMode");
        atexit_atonexit(atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode);
    }
    BSFixedString_ctor_2(&pRadiationMeterModesA[1], &ActivateTypeModeMode);

    if (!(S27_HUDModes & 1)) {
        S27_HUDModes |= 1;
        BSFixedString_ctor_char(&SitWaitModeMode, "SitWaitMode");
        atexit_atonexit(atexit_HUDMode_QSitWaitMode_SitWaitModeMode);
    }
    BSFixedString_ctor_2(&pRadiationMeterModesA[2], &SitWaitModeMode);

    if (!(S33_HUDModes & 1)) {
        S33_HUDModes |= 1;
        BSFixedString_ctor_char(&VertibirdModeMode, "VertibirdMode");
        atexit_atonexit(atexit_HUDMode_QVertibirdMode_VertibirdModeMode);
    }
    BSFixedString_ctor_2(&pRadiationMeterModesA[3], &VertibirdModeMode);

    if (!(S10_HUDModes & 1)) {
        S10_HUDModes |= 1;
        BSFixedString_ctor_char(&DialogueModeMode, "DialogueMode");
        atexit_atonexit(atexit_HUDMode_QDialogueMode_DialogueModeMode);
    }
    BSFixedString_ctor_2(&pRadiationMeterModesA[4], &DialogueModeMode);

    if (!(S31_HUDModes & 1)) {
        S31_HUDModes |= 1;
        BSFixedString_ctor_char(&VATSMode, "VATS");
        atexit_atonexit(atexit_HUDMode_QVATS_VATSMode);
    }
    BSFixedString_ctor_2(&pRadiationMeterModesA[5], &VATSMode);

    if (!(S16_HUDModes & 1)) {
        S16_HUDModes |= 1;
        BSFixedString_ctor_char(&IronSightsMode, "IronSights");
        atexit_atonexit(atexit_HUDMode_QIronSights_IronSightsMode);
    }
    BSFixedString_ctor_2(&pRadiationMeterModesA[6], &IronSightsMode);

    if (!(S26_HUDModes & 1)) {
        S26_HUDModes |= 1;
        BSFixedString_ctor_char(&ScopeMenuMode, "ScopeMenu");
        atexit_atonexit(atexit_HUDMode_QScopeMenu_ScopeMenuMode);
    }
    BSFixedString_ctor_2(&pRadiationMeterModesA[7], &ScopeMenuMode);

    if (!(S24_HUDModes & 1)) {
        S24_HUDModes |= 1;
        BSFixedString_ctor_char(&PipboyMode, "Pipboy");
        atexit_atonexit(atexit_HUDMode_QPipboy_PipboyMode);
    }
    BSFixedString_ctor_2(&pRadiationMeterModesA[8], &PipboyMode);

    if (!(S34_HUDModes & 1)) {
        S34_HUDModes |= 1;
        BSFixedString_ctor_char(&WorkshopModeMode, "WorkshopMode");
        atexit_atonexit(atexit_HUDMode_QWorkshopMode_WorkshopModeMode);
    }
    BSFixedString_ctor_2(&pRadiationMeterModesA[9], &WorkshopModeMode);

    atexit_atonexit(atexit_pRadiationMeterModesA);
}
}   // namespace ns_init_pRadiationMeterModesA

// @f4 0x142a7ec20  game/interface/hud/HUDModes.cpp:201
namespace ns_init_pStealthMeterModesA {
extern int S2_HUDModes;
extern int S3_HUDModes;
extern int S16_HUDModes;
extern int S25_HUDModes;
extern int S26_HUDModes;
extern unsigned char ActivateTypeModeMode[];
extern unsigned char AllMode[];
extern unsigned char IronSightsMode[];
extern unsigned char PowerArmorMode[];
extern unsigned char ScopeMenuMode[];
extern unsigned char pStealthMeterModesA[];
extern unsigned char pStealthMeterModesA_1_ModeString_pData[];
extern unsigned char pStealthMeterModesA_2_ModeString_pData[];
extern unsigned char pStealthMeterModesA_3_ModeString_pData[];
extern unsigned char pStealthMeterModesA_4_ModeString_pData[];
void* BSFixedString_ctor_char(void*, const char*);
void* BSFixedString_ctor_2(void*, void*);
void* atexit_atonexit(void (*)());
void atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode();
void atexit_HUDMode_QAll_AllMode();
void atexit_HUDMode_QIronSights_IronSightsMode();
void atexit_HUDMode_QPowerArmor_PowerArmorMode();
void atexit_HUDMode_QScopeMenu_ScopeMenuMode();
void atexit_pStealthMeterModesA();

void init_pStealthMeterModesA()
{
    if ((S3_HUDModes & 1) == 0)
    {
        S3_HUDModes = S3_HUDModes | 1;
        BSFixedString_ctor_char(AllMode, "All");
        atexit_atonexit(atexit_HUDMode_QAll_AllMode);
    }
    BSFixedString_ctor_2(pStealthMeterModesA, AllMode);
    if ((S2_HUDModes & 1) == 0)
    {
        S2_HUDModes = S2_HUDModes | 1;
        BSFixedString_ctor_char(ActivateTypeModeMode, "ActivateTypeMode");
        atexit_atonexit(atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode);
    }
    BSFixedString_ctor_2(pStealthMeterModesA_1_ModeString_pData, ActivateTypeModeMode);
    if ((S25_HUDModes & 1) == 0)
    {
        S25_HUDModes = S25_HUDModes | 1;
        BSFixedString_ctor_char(PowerArmorMode, "PowerArmor");
        atexit_atonexit(atexit_HUDMode_QPowerArmor_PowerArmorMode);
    }
    BSFixedString_ctor_2(pStealthMeterModesA_2_ModeString_pData, PowerArmorMode);
    if ((S16_HUDModes & 1) == 0)
    {
        S16_HUDModes = S16_HUDModes | 1;
        BSFixedString_ctor_char(IronSightsMode, "IronSights");
        atexit_atonexit(atexit_HUDMode_QIronSights_IronSightsMode);
    }
    BSFixedString_ctor_2(pStealthMeterModesA_3_ModeString_pData, IronSightsMode);
    if ((S26_HUDModes & 1) == 0)
    {
        S26_HUDModes = S26_HUDModes | 1;
        BSFixedString_ctor_char(ScopeMenuMode, "ScopeMenu");
        atexit_atonexit(atexit_HUDMode_QScopeMenu_ScopeMenuMode);
    }
    BSFixedString_ctor_2(pStealthMeterModesA_4_ModeString_pData, ScopeMenuMode);
    atexit_atonexit(atexit_pStealthMeterModesA);
}
}   // namespace ns_init_pStealthMeterModesA

// @f4 0x142a7ed90  game/interface/hud/HUDModes.cpp:150
namespace ns_init_pSubtitlesModesA {
// Builds the table of interface mode names (MovementDisabled, DialogueMode, VATS, ...): each name is a function-local static string
// (constructed once, destroyed at exit) copied into its slot, and the table itself is destroyed at exit.

extern const char str_All[];
extern BSFixedString AllMode;
extern uint32_t S3_HUDModes;
void atexit_HUDMode_QAll_AllMode();
extern BSFixedString MovementDisabledMode;
extern uint32_t S21_HUDModes;
void atexit_HUDMode_QMovementDisabled_MovementDisabledMode();
extern BSFixedString CharGen_InitMode;
extern uint32_t S6_HUDModes;
void atexit_HUDMode_QCharGen_Init_CharGen_InitMode();
extern BSFixedString CharGen_WalkingToVaultMode;
extern uint32_t S7_HUDModes;
void atexit_HUDMode_QCharGen_WalkingToVault_CharGen_WalkingToVaultMode();
extern BSFixedString DialogueModeMode;
extern uint32_t S10_HUDModes;
void atexit_HUDMode_QDialogueMode_DialogueModeMode();
extern BSFixedString DialogueCameraModeMode;
extern uint32_t S9_HUDModes;
void atexit_HUDMode_QDialogueCameraMode_DialogueCameraModeMode();
extern BSFixedString ActivateTypeModeMode;
extern uint32_t S2_HUDModes;
void atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode();
extern BSFixedString SitWaitModeMode;
extern uint32_t S27_HUDModes;
void atexit_HUDMode_QSitWaitMode_SitWaitModeMode();
extern BSFixedString VertibirdModeMode;
extern uint32_t S33_HUDModes;
void atexit_HUDMode_QVertibirdMode_VertibirdModeMode();
extern BSFixedString VATSMode;
extern uint32_t S31_HUDModes;
void atexit_HUDMode_QVATS_VATSMode();
extern BSFixedString PowerArmorMode;
extern uint32_t S25_HUDModes;
void atexit_HUDMode_QPowerArmor_PowerArmorMode();
extern BSFixedString IronSightsMode;
extern uint32_t S16_HUDModes;
void atexit_HUDMode_QIronSights_IronSightsMode();
extern BSFixedString ScopeMenuMode;
extern uint32_t S26_HUDModes;
void atexit_HUDMode_QScopeMenu_ScopeMenuMode();
extern BSFixedString InsideMemoryMode;
extern uint32_t S15_HUDModes;
void atexit_HUDMode_QInsideMemory_InsideMemoryMode();
extern BSFixedString FurnitureEnterExitMode;
extern uint32_t S12_HUDModes;
void atexit_HUDMode_QFurnitureEnterExit_FurnitureEnterExitMode();
extern BSFixedString pSubtitlesModesA[15];

BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
BSFixedString* BSFixedString_ctor_2(BSFixedString* string, const BSFixedString* other);
int atexit_atonexit(void (*function)());
void atexit_pSubtitlesModesA();

int init_pSubtitlesModesA()
{
    if (!(S3_HUDModes & 1))
    {
        S3_HUDModes |= 1;
        BSFixedString_ctor_char(&AllMode, str_All);
        atexit_atonexit(atexit_HUDMode_QAll_AllMode);
    }
    BSFixedString_ctor_2(&pSubtitlesModesA[0], &AllMode);
    if (!(S21_HUDModes & 1))
    {
        S21_HUDModes |= 1;
        BSFixedString_ctor_char(&MovementDisabledMode, "MovementDisabled");
        atexit_atonexit(atexit_HUDMode_QMovementDisabled_MovementDisabledMode);
    }
    BSFixedString_ctor_2(&pSubtitlesModesA[1], &MovementDisabledMode);
    if (!(S6_HUDModes & 1))
    {
        S6_HUDModes |= 1;
        BSFixedString_ctor_char(&CharGen_InitMode, "CharGen_Init");
        atexit_atonexit(atexit_HUDMode_QCharGen_Init_CharGen_InitMode);
    }
    BSFixedString_ctor_2(&pSubtitlesModesA[2], &CharGen_InitMode);
    if (!(S7_HUDModes & 1))
    {
        S7_HUDModes |= 1;
        BSFixedString_ctor_char(&CharGen_WalkingToVaultMode, "CharGen_WalkingToVault");
        atexit_atonexit(atexit_HUDMode_QCharGen_WalkingToVault_CharGen_WalkingToVaultMode);
    }
    BSFixedString_ctor_2(&pSubtitlesModesA[3], &CharGen_WalkingToVaultMode);
    if (!(S10_HUDModes & 1))
    {
        S10_HUDModes |= 1;
        BSFixedString_ctor_char(&DialogueModeMode, "DialogueMode");
        atexit_atonexit(atexit_HUDMode_QDialogueMode_DialogueModeMode);
    }
    BSFixedString_ctor_2(&pSubtitlesModesA[4], &DialogueModeMode);
    if (!(S9_HUDModes & 1))
    {
        S9_HUDModes |= 1;
        BSFixedString_ctor_char(&DialogueCameraModeMode, "DialogueCameraMode");
        atexit_atonexit(atexit_HUDMode_QDialogueCameraMode_DialogueCameraModeMode);
    }
    BSFixedString_ctor_2(&pSubtitlesModesA[5], &DialogueCameraModeMode);
    if (!(S2_HUDModes & 1))
    {
        S2_HUDModes |= 1;
        BSFixedString_ctor_char(&ActivateTypeModeMode, "ActivateTypeMode");
        atexit_atonexit(atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode);
    }
    BSFixedString_ctor_2(&pSubtitlesModesA[6], &ActivateTypeModeMode);
    if (!(S27_HUDModes & 1))
    {
        S27_HUDModes |= 1;
        BSFixedString_ctor_char(&SitWaitModeMode, "SitWaitMode");
        atexit_atonexit(atexit_HUDMode_QSitWaitMode_SitWaitModeMode);
    }
    BSFixedString_ctor_2(&pSubtitlesModesA[7], &SitWaitModeMode);
    if (!(S33_HUDModes & 1))
    {
        S33_HUDModes |= 1;
        BSFixedString_ctor_char(&VertibirdModeMode, "VertibirdMode");
        atexit_atonexit(atexit_HUDMode_QVertibirdMode_VertibirdModeMode);
    }
    BSFixedString_ctor_2(&pSubtitlesModesA[8], &VertibirdModeMode);
    if (!(S31_HUDModes & 1))
    {
        S31_HUDModes |= 1;
        BSFixedString_ctor_char(&VATSMode, "VATS");
        atexit_atonexit(atexit_HUDMode_QVATS_VATSMode);
    }
    BSFixedString_ctor_2(&pSubtitlesModesA[9], &VATSMode);
    if (!(S25_HUDModes & 1))
    {
        S25_HUDModes |= 1;
        BSFixedString_ctor_char(&PowerArmorMode, "PowerArmor");
        atexit_atonexit(atexit_HUDMode_QPowerArmor_PowerArmorMode);
    }
    BSFixedString_ctor_2(&pSubtitlesModesA[10], &PowerArmorMode);
    if (!(S16_HUDModes & 1))
    {
        S16_HUDModes |= 1;
        BSFixedString_ctor_char(&IronSightsMode, "IronSights");
        atexit_atonexit(atexit_HUDMode_QIronSights_IronSightsMode);
    }
    BSFixedString_ctor_2(&pSubtitlesModesA[11], &IronSightsMode);
    if (!(S26_HUDModes & 1))
    {
        S26_HUDModes |= 1;
        BSFixedString_ctor_char(&ScopeMenuMode, "ScopeMenu");
        atexit_atonexit(atexit_HUDMode_QScopeMenu_ScopeMenuMode);
    }
    BSFixedString_ctor_2(&pSubtitlesModesA[12], &ScopeMenuMode);
    if (!(S15_HUDModes & 1))
    {
        S15_HUDModes |= 1;
        BSFixedString_ctor_char(&InsideMemoryMode, "InsideMemory");
        atexit_atonexit(atexit_HUDMode_QInsideMemory_InsideMemoryMode);
    }
    BSFixedString_ctor_2(&pSubtitlesModesA[13], &InsideMemoryMode);
    if (!(S12_HUDModes & 1))
    {
        S12_HUDModes |= 1;
        BSFixedString_ctor_char(&FurnitureEnterExitMode, "FurnitureEnterExit");
        atexit_atonexit(atexit_HUDMode_QFurnitureEnterExit_FurnitureEnterExitMode);
    }
    BSFixedString_ctor_2(&pSubtitlesModesA[14], &FurnitureEnterExitMode);
    return atexit_atonexit(atexit_pSubtitlesModesA);
}
}   // namespace ns_init_pSubtitlesModesA

// @f4 0x142a7f1b0  game/interface/hud/HUDModes.cpp:353
namespace ns_init_pTutorialTextModesA {
struct BSFixedString;
BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
BSFixedString* BSFixedString_ctor_2(BSFixedString* string, const BSFixedString* other);
int atexit_atonexit(void (*cleanup)());

extern BSFixedString ActivateTypeModeMode;
extern BSFixedString AllMode;
extern BSFixedString ContainerModeMode;
extern BSFixedString DialogueCameraModeMode;
extern BSFixedString DialogueModeMode;
extern BSFixedString FurnitureEnterExitMode;
extern BSFixedString InspectModeMode;
extern BSFixedString InsideMemoryMode;
extern BSFixedString IronSightsMode;
extern BSFixedString LockpickingModeMode;
extern BSFixedString LooksMenuMode;
extern BSFixedString PipboyMode;
extern BSFixedString PowerArmorMode;
extern BSFixedString ScopeMenuMode;
extern BSFixedString SitWaitModeMode;
extern BSFixedString TerminalModeMode;
extern BSFixedString VATSMode;
extern BSFixedString VATSPlaybackMode;
extern BSFixedString VertibirdModeMode;
extern BSFixedString WorkshopModeMode;
extern BSFixedString WorkshopCaravanModeMode;
extern BSFixedString pTutorialTextModesA;
extern BSFixedString pTutorialTextModesA_1_ModeString_pData;
extern BSFixedString pTutorialTextModesA_2_ModeString_pData;
extern BSFixedString pTutorialTextModesA_3_ModeString_pData;
extern BSFixedString pTutorialTextModesA_4_ModeString_pData;
extern BSFixedString pTutorialTextModesA_5_ModeString_pData;
extern BSFixedString pTutorialTextModesA_6_ModeString_pData;
extern BSFixedString pTutorialTextModesA_7_ModeString_pData;
extern BSFixedString pTutorialTextModesA_8_ModeString_pData;
extern BSFixedString pTutorialTextModesA_9_ModeString_pData;
extern BSFixedString pTutorialTextModesA_10_ModeString_pData;
extern BSFixedString pTutorialTextModesA_11_ModeString_pData;
extern BSFixedString pTutorialTextModesA_12_ModeString_pData;
extern BSFixedString pTutorialTextModesA_13_ModeString_pData;
extern BSFixedString pTutorialTextModesA_14_ModeString_pData;
extern BSFixedString pTutorialTextModesA_15_ModeString_pData;
extern BSFixedString pTutorialTextModesA_16_ModeString_pData;
extern BSFixedString pTutorialTextModesA_17_ModeString_pData;
extern BSFixedString pTutorialTextModesA_18_ModeString_pData;
extern BSFixedString pTutorialTextModesA_19_ModeString_pData;
extern BSFixedString pTutorialTextModesA_20_ModeString_pData;
extern const char str_All[];
extern uint32_t S2_HUDModes;
extern uint32_t S3_HUDModes;
extern uint32_t S8_HUDModes;
extern uint32_t S9_HUDModes;
extern uint32_t S10_HUDModes;
extern uint32_t S12_HUDModes;
extern uint32_t S14_HUDModes;
extern uint32_t S15_HUDModes;
extern uint32_t S16_HUDModes;
extern uint32_t S18_HUDModes;
extern uint32_t S19_HUDModes;
extern uint32_t S24_HUDModes;
extern uint32_t S25_HUDModes;
extern uint32_t S26_HUDModes;
extern uint32_t S27_HUDModes;
extern uint32_t S30_HUDModes;
extern uint32_t S31_HUDModes;
extern uint32_t S32_HUDModes;
extern uint32_t S33_HUDModes;
extern uint32_t S34_HUDModes;
extern uint32_t S35_HUDModes;
void atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode();
void atexit_HUDMode_QAll_AllMode();
void atexit_HUDMode_QContainerMode_ContainerModeMode();
void atexit_HUDMode_QDialogueCameraMode_DialogueCameraModeMode();
void atexit_HUDMode_QDialogueMode_DialogueModeMode();
void atexit_HUDMode_QFurnitureEnterExit_FurnitureEnterExitMode();
void atexit_HUDMode_QInsideMemory_InsideMemoryMode();
void atexit_HUDMode_QInspectMode_InspectModeMode();
void atexit_HUDMode_QIronSights_IronSightsMode();
void atexit_HUDMode_QLockpickingMode_LockpickingModeMode();
void atexit_HUDMode_QLooksMenu_LooksMenuMode();
void atexit_HUDMode_QPipboy_PipboyMode();
void atexit_HUDMode_QPowerArmor_PowerArmorMode();
void atexit_HUDMode_QScopeMenu_ScopeMenuMode();
void atexit_HUDMode_QSitWaitMode_SitWaitModeMode();
void atexit_HUDMode_QTerminalMode_TerminalModeMode();
void atexit_HUDMode_QVATS_VATSMode();
void atexit_HUDMode_QVATSPlayback_VATSPlaybackMode();
void atexit_HUDMode_QVertibirdMode_VertibirdModeMode();
void atexit_HUDMode_QWorkshopCaravanMode_WorkshopCaravanModeMode();
void atexit_HUDMode_QWorkshopMode_WorkshopModeMode();
void atexit_pTutorialTextModesA();

static inline void InstallName(BSFixedString& destination, BSFixedString& name,
                               uint32_t& initialized, const char* text, void (*cleanup)())
{
    if (!(initialized & 1)) {
        initialized |= 1;
        BSFixedString_ctor_char(&name, text);
        atexit_atonexit(cleanup);
    }
    BSFixedString_ctor_2(&destination, &name);
}

int init_pTutorialTextModesA()
{
    InstallName(pTutorialTextModesA, AllMode, S3_HUDModes, str_All, atexit_HUDMode_QAll_AllMode);
    InstallName(pTutorialTextModesA_1_ModeString_pData, VATSMode, S31_HUDModes, "VATS", atexit_HUDMode_QVATS_VATSMode);
    InstallName(pTutorialTextModesA_2_ModeString_pData, VATSPlaybackMode, S32_HUDModes, "VATSPlayback", atexit_HUDMode_QVATSPlayback_VATSPlaybackMode);
    InstallName(pTutorialTextModesA_3_ModeString_pData, ActivateTypeModeMode, S2_HUDModes, "ActivateTypeMode", atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode);
    InstallName(pTutorialTextModesA_4_ModeString_pData, SitWaitModeMode, S27_HUDModes, "SitWaitMode", atexit_HUDMode_QSitWaitMode_SitWaitModeMode);
    InstallName(pTutorialTextModesA_5_ModeString_pData, VertibirdModeMode, S33_HUDModes, "VertibirdMode", atexit_HUDMode_QVertibirdMode_VertibirdModeMode);
    InstallName(pTutorialTextModesA_6_ModeString_pData, ContainerModeMode, S8_HUDModes, "ContainerMode", atexit_HUDMode_QContainerMode_ContainerModeMode);
    InstallName(pTutorialTextModesA_7_ModeString_pData, DialogueModeMode, S10_HUDModes, "DialogueMode", atexit_HUDMode_QDialogueMode_DialogueModeMode);
    InstallName(pTutorialTextModesA_8_ModeString_pData, DialogueCameraModeMode, S9_HUDModes, "DialogueCameraMode", atexit_HUDMode_QDialogueCameraMode_DialogueCameraModeMode);
    InstallName(pTutorialTextModesA_9_ModeString_pData, InspectModeMode, S14_HUDModes, "InspectMode", atexit_HUDMode_QInspectMode_InspectModeMode);
    InstallName(pTutorialTextModesA_10_ModeString_pData, LockpickingModeMode, S18_HUDModes, "LockpickingMode", atexit_HUDMode_QLockpickingMode_LockpickingModeMode);
    InstallName(pTutorialTextModesA_11_ModeString_pData, LooksMenuMode, S19_HUDModes, "LooksMenu", atexit_HUDMode_QLooksMenu_LooksMenuMode);
    InstallName(pTutorialTextModesA_12_ModeString_pData, PipboyMode, S24_HUDModes, "Pipboy", atexit_HUDMode_QPipboy_PipboyMode);
    InstallName(pTutorialTextModesA_13_ModeString_pData, TerminalModeMode, S30_HUDModes, "TerminalMode", atexit_HUDMode_QTerminalMode_TerminalModeMode);
    InstallName(pTutorialTextModesA_14_ModeString_pData, WorkshopModeMode, S34_HUDModes, "WorkshopMode", atexit_HUDMode_QWorkshopMode_WorkshopModeMode);
    InstallName(pTutorialTextModesA_15_ModeString_pData, WorkshopCaravanModeMode, S35_HUDModes, "WorkshopCaravanMode", atexit_HUDMode_QWorkshopCaravanMode_WorkshopCaravanModeMode);
    InstallName(pTutorialTextModesA_16_ModeString_pData, PowerArmorMode, S25_HUDModes, "PowerArmor", atexit_HUDMode_QPowerArmor_PowerArmorMode);
    InstallName(pTutorialTextModesA_17_ModeString_pData, IronSightsMode, S16_HUDModes, "IronSights", atexit_HUDMode_QIronSights_IronSightsMode);
    InstallName(pTutorialTextModesA_18_ModeString_pData, ScopeMenuMode, S26_HUDModes, "ScopeMenu", atexit_HUDMode_QScopeMenu_ScopeMenuMode);
    InstallName(pTutorialTextModesA_19_ModeString_pData, FurnitureEnterExitMode, S12_HUDModes, "FurnitureEnterExit", atexit_HUDMode_QFurnitureEnterExit_FurnitureEnterExitMode);
    InstallName(pTutorialTextModesA_20_ModeString_pData, InsideMemoryMode, S15_HUDModes, "InsideMemory", atexit_HUDMode_QInsideMemory_InsideMemoryMode);
    return atexit_atonexit(atexit_pTutorialTextModesA);
}
}   // namespace ns_init_pTutorialTextModesA

// @f4 0x142a7f770  game/interface/hud/HUDModes.cpp:378
namespace ns_init_pVaultBoyConditionImageModesA {
extern int S2_HUDModes;
extern int S3_HUDModes;
extern int S16_HUDModes;
extern int S26_HUDModes;
extern int S27_HUDModes;
extern int S33_HUDModes;
extern unsigned char ActivateTypeModeMode[];
extern unsigned char AllMode[];
extern unsigned char IronSightsMode[];
extern unsigned char ScopeMenuMode[];
extern unsigned char SitWaitModeMode[];
extern unsigned char VertibirdModeMode[];
extern unsigned char pVaultBoyConditionImageModesA[];
extern unsigned char pVaultBoyConditionImageModesA_1_ModeString_pData[];
extern unsigned char pVaultBoyConditionImageModesA_2_ModeString_pData[];
extern unsigned char pVaultBoyConditionImageModesA_3_ModeString_pData[];
extern unsigned char pVaultBoyConditionImageModesA_4_ModeString_pData[];
extern unsigned char pVaultBoyConditionImageModesA_5_ModeString_pData[];
void* BSFixedString_ctor_char(void*, const char*);
void* BSFixedString_ctor_2(void*, void*);
void* atexit_atonexit(void (*)());
void atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode();
void atexit_HUDMode_QAll_AllMode();
void atexit_HUDMode_QIronSights_IronSightsMode();
void atexit_HUDMode_QScopeMenu_ScopeMenuMode();
void atexit_HUDMode_QSitWaitMode_SitWaitModeMode();
void atexit_HUDMode_QVertibirdMode_VertibirdModeMode();
void atexit_pVaultBoyConditionImageModesA();

void init_pVaultBoyConditionImageModesA()
{
    if ((S3_HUDModes & 1) == 0)
    {
        S3_HUDModes = S3_HUDModes | 1;
        BSFixedString_ctor_char(AllMode, "All");
        atexit_atonexit(atexit_HUDMode_QAll_AllMode);
    }
    BSFixedString_ctor_2(pVaultBoyConditionImageModesA, AllMode);
    if ((S2_HUDModes & 1) == 0)
    {
        S2_HUDModes = S2_HUDModes | 1;
        BSFixedString_ctor_char(ActivateTypeModeMode, "ActivateTypeMode");
        atexit_atonexit(atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode);
    }
    BSFixedString_ctor_2(pVaultBoyConditionImageModesA_1_ModeString_pData, ActivateTypeModeMode);
    if ((S27_HUDModes & 1) == 0)
    {
        S27_HUDModes = S27_HUDModes | 1;
        BSFixedString_ctor_char(SitWaitModeMode, "SitWaitMode");
        atexit_atonexit(atexit_HUDMode_QSitWaitMode_SitWaitModeMode);
    }
    BSFixedString_ctor_2(pVaultBoyConditionImageModesA_2_ModeString_pData, SitWaitModeMode);
    if ((S33_HUDModes & 1) == 0)
    {
        S33_HUDModes = S33_HUDModes | 1;
        BSFixedString_ctor_char(VertibirdModeMode, "VertibirdMode");
        atexit_atonexit(atexit_HUDMode_QVertibirdMode_VertibirdModeMode);
    }
    BSFixedString_ctor_2(pVaultBoyConditionImageModesA_3_ModeString_pData, VertibirdModeMode);
    if ((S16_HUDModes & 1) == 0)
    {
        S16_HUDModes = S16_HUDModes | 1;
        BSFixedString_ctor_char(IronSightsMode, "IronSights");
        atexit_atonexit(atexit_HUDMode_QIronSights_IronSightsMode);
    }
    BSFixedString_ctor_2(pVaultBoyConditionImageModesA_4_ModeString_pData, IronSightsMode);
    if ((S26_HUDModes & 1) == 0)
    {
        S26_HUDModes = S26_HUDModes | 1;
        BSFixedString_ctor_char(ScopeMenuMode, "ScopeMenu");
        atexit_atonexit(atexit_HUDMode_QScopeMenu_ScopeMenuMode);
    }
    BSFixedString_ctor_2(pVaultBoyConditionImageModesA_5_ModeString_pData, ScopeMenuMode);
    atexit_atonexit(atexit_pVaultBoyConditionImageModesA);
}
}   // namespace ns_init_pVaultBoyConditionImageModesA

// @f4 0x142bc9760
namespace ns_atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActivateTypeModeMode;
void BSFixedString_dtor(void *object);

void atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode() { BSFixedString_dtor(&ActivateTypeModeMode); }
}   // namespace ns_atexit_HUDMode_QActivateTypeMode_ActivateTypeModeMode

// @f4 0x142bc9770
namespace ns_atexit_HUDMode_QAll_AllMode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AllMode;
void BSFixedString_dtor(void *object);

void atexit_HUDMode_QAll_AllMode() { BSFixedString_dtor(&AllMode); }
}   // namespace ns_atexit_HUDMode_QAll_AllMode

// @f4 0x142bc9780
namespace ns_atexit_HUDMode_QAutoVanity_AutoVanityMode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AutoVanityMode;
void BSFixedString_dtor(void *object);

void atexit_HUDMode_QAutoVanity_AutoVanityMode() { BSFixedString_dtor(&AutoVanityMode); }
}   // namespace ns_atexit_HUDMode_QAutoVanity_AutoVanityMode

// @f4 0x142bc9790
namespace ns_atexit_HUDMode_QBookMode_BookModeMode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BookModeMode;
void BSFixedString_dtor(void *object);

void atexit_HUDMode_QBookMode_BookModeMode() { BSFixedString_dtor(&BookModeMode); }
}   // namespace ns_atexit_HUDMode_QBookMode_BookModeMode

// @f4 0x142bc97a0
namespace ns_atexit_HUDMode_QCharGen_Init_CharGen_InitMode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CharGen_InitMode;
void BSFixedString_dtor(void *object);

void atexit_HUDMode_QCharGen_Init_CharGen_InitMode() { BSFixedString_dtor(&CharGen_InitMode); }
}   // namespace ns_atexit_HUDMode_QCharGen_Init_CharGen_InitMode

// @f4 0x142bc97b0
namespace ns_atexit_HUDMode_QCharGen_WalkingToVault_CharGen_WalkingToVaultMode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CharGen_WalkingToVaultMode;
void BSFixedString_dtor(void *object);

void atexit_HUDMode_QCharGen_WalkingToVault_CharGen_WalkingToVaultMode() { BSFixedString_dtor(&CharGen_WalkingToVaultMode); }
}   // namespace ns_atexit_HUDMode_QCharGen_WalkingToVault_CharGen_WalkingToVaultMode

// @f4 0x142bc97c0
namespace ns_atexit_HUDMode_QContainerMode_ContainerModeMode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ContainerModeMode;
void BSFixedString_dtor(void *object);

void atexit_HUDMode_QContainerMode_ContainerModeMode() { BSFixedString_dtor(&ContainerModeMode); }
}   // namespace ns_atexit_HUDMode_QContainerMode_ContainerModeMode

// @f4 0x142bc97d0
namespace ns_atexit_HUDMode_QDialogueCameraMode_DialogueCameraModeMode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DialogueCameraModeMode;
void BSFixedString_dtor(void *object);

void atexit_HUDMode_QDialogueCameraMode_DialogueCameraModeMode() { BSFixedString_dtor(&DialogueCameraModeMode); }
}   // namespace ns_atexit_HUDMode_QDialogueCameraMode_DialogueCameraModeMode

// @f4 0x142bc97e0
namespace ns_atexit_HUDMode_QDialogueMode_DialogueModeMode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DialogueModeMode;
void BSFixedString_dtor(void *object);

void atexit_HUDMode_QDialogueMode_DialogueModeMode() { BSFixedString_dtor(&DialogueModeMode); }
}   // namespace ns_atexit_HUDMode_QDialogueMode_DialogueModeMode

// @f4 0x142bc97f0
namespace ns_atexit_HUDMode_QEndingVideo_EndingVideoMode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char EndingVideoMode;
void BSFixedString_dtor(void *object);

void atexit_HUDMode_QEndingVideo_EndingVideoMode() { BSFixedString_dtor(&EndingVideoMode); }
}   // namespace ns_atexit_HUDMode_QEndingVideo_EndingVideoMode

// @f4 0x142bc9800
namespace ns_atexit_HUDMode_QFavor_FavorMode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FavorMode;
void BSFixedString_dtor(void *object);

void atexit_HUDMode_QFavor_FavorMode() { BSFixedString_dtor(&FavorMode); }
}   // namespace ns_atexit_HUDMode_QFavor_FavorMode

// @f4 0x142bc9810
namespace ns_atexit_HUDMode_QFurnitureEnterExit_FurnitureEnterExitMode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FurnitureEnterExitMode;
void BSFixedString_dtor(void *object);

void atexit_HUDMode_QFurnitureEnterExit_FurnitureEnterExitMode() { BSFixedString_dtor(&FurnitureEnterExitMode); }
}   // namespace ns_atexit_HUDMode_QFurnitureEnterExit_FurnitureEnterExitMode

// @f4 0x142bc9820
namespace ns_atexit_HUDMode_QHolotape_HolotapeMode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HolotapeMode;
void BSFixedString_dtor(void *object);

void atexit_HUDMode_QHolotape_HolotapeMode() { BSFixedString_dtor(&HolotapeMode); }
}   // namespace ns_atexit_HUDMode_QHolotape_HolotapeMode

// @f4 0x142bc9830
namespace ns_atexit_HUDMode_QInsideMemory_InsideMemoryMode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char InsideMemoryMode;
void BSFixedString_dtor(void *object);

void atexit_HUDMode_QInsideMemory_InsideMemoryMode() { BSFixedString_dtor(&InsideMemoryMode); }
}   // namespace ns_atexit_HUDMode_QInsideMemory_InsideMemoryMode

// @f4 0x142bc9840
namespace ns_atexit_HUDMode_QInspectMode_InspectModeMode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char InspectModeMode;
void BSFixedString_dtor(void *object);

void atexit_HUDMode_QInspectMode_InspectModeMode() { BSFixedString_dtor(&InspectModeMode); }
}   // namespace ns_atexit_HUDMode_QInspectMode_InspectModeMode

// @f4 0x142bc9850
namespace ns_atexit_HUDMode_QInvalid_InvalidMode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char InvalidMode;
void BSFixedString_dtor(void *object);

void atexit_HUDMode_QInvalid_InvalidMode() { BSFixedString_dtor(&InvalidMode); }
}   // namespace ns_atexit_HUDMode_QInvalid_InvalidMode

// @f4 0x142bc9860
namespace ns_atexit_HUDMode_QIronSights_IronSightsMode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IronSightsMode;
void BSFixedString_dtor(void *object);

void atexit_HUDMode_QIronSights_IronSightsMode() { BSFixedString_dtor(&IronSightsMode); }
}   // namespace ns_atexit_HUDMode_QIronSights_IronSightsMode

// @f4 0x142bc9870
namespace ns_atexit_HUDMode_QLoading_LoadingMode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LoadingMode;
void BSFixedString_dtor(void *object);

void atexit_HUDMode_QLoading_LoadingMode() { BSFixedString_dtor(&LoadingMode); }
}   // namespace ns_atexit_HUDMode_QLoading_LoadingMode

// @f4 0x142bc9880
namespace ns_atexit_HUDMode_QLockpickingMode_LockpickingModeMode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LockpickingModeMode;
void BSFixedString_dtor(void *object);

void atexit_HUDMode_QLockpickingMode_LockpickingModeMode() { BSFixedString_dtor(&LockpickingModeMode); }
}   // namespace ns_atexit_HUDMode_QLockpickingMode_LockpickingModeMode

// @f4 0x142bc9890
namespace ns_atexit_HUDMode_QLooksMenu_LooksMenuMode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LooksMenuMode;
void BSFixedString_dtor(void *object);

void atexit_HUDMode_QLooksMenu_LooksMenuMode() { BSFixedString_dtor(&LooksMenuMode); }
}   // namespace ns_atexit_HUDMode_QLooksMenu_LooksMenuMode

// @f4 0x142bc98a0
namespace ns_atexit_HUDMode_QMessageMode_MessageModeMode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MessageModeMode;
void BSFixedString_dtor(void *object);

void atexit_HUDMode_QMessageMode_MessageModeMode() { BSFixedString_dtor(&MessageModeMode); }
}   // namespace ns_atexit_HUDMode_QMessageMode_MessageModeMode

// @f4 0x142bc98b0
namespace ns_atexit_HUDMode_QMovementDisabled_MovementDisabledMode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MovementDisabledMode;
void BSFixedString_dtor(void *object);

void atexit_HUDMode_QMovementDisabled_MovementDisabledMode() { BSFixedString_dtor(&MovementDisabledMode); }
}   // namespace ns_atexit_HUDMode_QMovementDisabled_MovementDisabledMode

// @f4 0x142bc98c0
namespace ns_atexit_HUDMode_QNone_NoneMode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char NoneMode;
void BSFixedString_dtor(void *object);

void atexit_HUDMode_QNone_NoneMode() { BSFixedString_dtor(&NoneMode); }
}   // namespace ns_atexit_HUDMode_QNone_NoneMode

// @f4 0x142bc98d0
namespace ns_atexit_HUDMode_QPauseMode_PauseModeMode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PauseModeMode;
void BSFixedString_dtor(void *object);

void atexit_HUDMode_QPauseMode_PauseModeMode() { BSFixedString_dtor(&PauseModeMode); }
}   // namespace ns_atexit_HUDMode_QPauseMode_PauseModeMode

// @f4 0x142bc98e0
namespace ns_atexit_HUDMode_QPipboy_PipboyMode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMode;
void BSFixedString_dtor(void *object);

void atexit_HUDMode_QPipboy_PipboyMode() { BSFixedString_dtor(&PipboyMode); }
}   // namespace ns_atexit_HUDMode_QPipboy_PipboyMode

// @f4 0x142bc98f0
namespace ns_atexit_HUDMode_QPowerArmor_PowerArmorMode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmorMode;
void BSFixedString_dtor(void *object);

void atexit_HUDMode_QPowerArmor_PowerArmorMode() { BSFixedString_dtor(&PowerArmorMode); }
}   // namespace ns_atexit_HUDMode_QPowerArmor_PowerArmorMode

// @f4 0x142bc9900
namespace ns_atexit_HUDModes_PowerArmorCanBeVisible_PowerArmorModesS {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);

extern "C" void* PowerArmorModesS;
extern "C" uint32_t PowerArmorModesS_ValidHUDModesA_iSize;

extern "C" void atexit_HUDModes_PowerArmorCanBeVisible_PowerArmorModesS()
{
    void* data = PowerArmorModesS;
    if (data != nullptr) {
        uint32_t size = PowerArmorModesS_ValidHUDModesA_iSize;
        if (size != 0) {
            uint8_t* p = static_cast<uint8_t*>(data);
            for (uint32_t i = 0; i < size; ++i) {
                BSFixedString_dtor(p);
                p += 8;
            }
        }
        reinterpret_cast<BSTArrayHeapAllocator*>(&PowerArmorModesS)->Deallocate();
        PowerArmorModesS_ValidHUDModesA_iSize = 0;
    }
    BSTArrayBase_dtor(&PowerArmorModesS_ValidHUDModesA_iSize);
    BSTArrayHeapAllocator_dtor(&PowerArmorModesS);
}
}   // namespace ns_atexit_HUDModes_PowerArmorCanBeVisible_PowerArmorModesS

// @f4 0x142bc9970
namespace ns_atexit_HUDMode_QScopeMenu_ScopeMenuMode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ScopeMenuMode;
void BSFixedString_dtor(void *object);

void atexit_HUDMode_QScopeMenu_ScopeMenuMode() { BSFixedString_dtor(&ScopeMenuMode); }
}   // namespace ns_atexit_HUDMode_QScopeMenu_ScopeMenuMode

// @f4 0x142bc9980
namespace ns_atexit_HUDMode_QSitWaitMode_SitWaitModeMode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SitWaitModeMode;
void BSFixedString_dtor(void *object);

void atexit_HUDMode_QSitWaitMode_SitWaitModeMode() { BSFixedString_dtor(&SitWaitModeMode); }
}   // namespace ns_atexit_HUDMode_QSitWaitMode_SitWaitModeMode

// @f4 0x142bc9990
namespace ns_atexit_HUDMode_QSleepWaitMode_SleepWaitModeMode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SleepWaitModeMode;
void BSFixedString_dtor(void *object);

void atexit_HUDMode_QSleepWaitMode_SleepWaitModeMode() { BSFixedString_dtor(&SleepWaitModeMode); }
}   // namespace ns_atexit_HUDMode_QSleepWaitMode_SleepWaitModeMode

// @f4 0x142bc99a0
namespace ns_atexit_HUDMode_QSpecialMode_SpecialModeMode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SpecialModeMode;
void BSFixedString_dtor(void *object);

void atexit_HUDMode_QSpecialMode_SpecialModeMode() { BSFixedString_dtor(&SpecialModeMode); }
}   // namespace ns_atexit_HUDMode_QSpecialMode_SpecialModeMode

// @f4 0x142bc99b0
namespace ns_atexit_HUDMode_QTerminalMode_TerminalModeMode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TerminalModeMode;
void BSFixedString_dtor(void *object);

void atexit_HUDMode_QTerminalMode_TerminalModeMode() { BSFixedString_dtor(&TerminalModeMode); }
}   // namespace ns_atexit_HUDMode_QTerminalMode_TerminalModeMode

// @f4 0x142bc99c0
namespace ns_atexit_HUDMode_QVATS_VATSMode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VATSMode;
void BSFixedString_dtor(void *object);

void atexit_HUDMode_QVATS_VATSMode() { BSFixedString_dtor(&VATSMode); }
}   // namespace ns_atexit_HUDMode_QVATS_VATSMode

// @f4 0x142bc99d0
namespace ns_atexit_HUDMode_QVATSPlayback_VATSPlaybackMode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VATSPlaybackMode;
void BSFixedString_dtor(void *object);

void atexit_HUDMode_QVATSPlayback_VATSPlaybackMode() { BSFixedString_dtor(&VATSPlaybackMode); }
}   // namespace ns_atexit_HUDMode_QVATSPlayback_VATSPlaybackMode

// @f4 0x142bc99e0
namespace ns_atexit_HUDMode_QVertibirdMode_VertibirdModeMode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VertibirdModeMode;
void BSFixedString_dtor(void *object);

void atexit_HUDMode_QVertibirdMode_VertibirdModeMode() { BSFixedString_dtor(&VertibirdModeMode); }
}   // namespace ns_atexit_HUDMode_QVertibirdMode_VertibirdModeMode

// @f4 0x142bc99f0
namespace ns_atexit_HUDMode_QWorkshopCaravanMode_WorkshopCaravanModeMode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopCaravanModeMode;
void BSFixedString_dtor(void *object);

void atexit_HUDMode_QWorkshopCaravanMode_WorkshopCaravanModeMode() { BSFixedString_dtor(&WorkshopCaravanModeMode); }
}   // namespace ns_atexit_HUDMode_QWorkshopCaravanMode_WorkshopCaravanModeMode

// @f4 0x142bc9a00
namespace ns_atexit_HUDMode_QWorkshopMode_WorkshopModeMode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopModeMode;
void BSFixedString_dtor(void *object);

void atexit_HUDMode_QWorkshopMode_WorkshopModeMode() { BSFixedString_dtor(&WorkshopModeMode); }
}   // namespace ns_atexit_HUDMode_QWorkshopMode_WorkshopModeMode

// @f4 0x142bc9a10
namespace ns_atexit_pActionPointsMeterModesA {
extern StringHandle pActionPointsMeterModesA[7];
void BSFixedString_dtor(StringHandle* string);  // releases a string

// Destroys the 7 strings of the global array at 0x145a62638 at exit, last first.
void atexit_pActionPointsMeterModesA()
{
    StringHandle* string = pActionPointsMeterModesA + 7;
    int count = 6;
    do {
        --string;
        BSFixedString_dtor(string);
    } while (--count >= 0);
}
}   // namespace ns_atexit_pActionPointsMeterModesA

// @f4 0x142bc9a50
namespace ns_atexit_pActivatePromptModesA {
extern "C" void BSFixedString_dtor(void* self);
extern "C" uint8_t pItemInfoListModesA;

extern "C" void atexit_pActivatePromptModesA()
{
    uint8_t* p = &pItemInfoListModesA;
    int count = 9;
    do {
        p -= 8;
        BSFixedString_dtor(p);
        --count;
    } while (count >= 0);
}
}   // namespace ns_atexit_pActivatePromptModesA

// @f4 0x142bc9a90
namespace ns_atexit_pActiveEffectsWidgetModesA {
struct FixedStringHandle;
void BSFixedString_dtor(FixedStringHandle* str);

extern char pExplosiveIndicatorsModesA;

void atexit_pActiveEffectsWidgetModesA()
{
    char* cursor = &pExplosiveIndicatorsModesA;
    int i = 8;
    do {
        cursor -= 8;
        BSFixedString_dtor((FixedStringHandle*)cursor);
        --i;
    } while (i >= 0);
}
}   // namespace ns_atexit_pActiveEffectsWidgetModesA

// @f4 0x142bc9ad0
namespace ns_atexit_pAmmoTextModesA {
struct FixedStringHandle;
void BSFixedString_dtor(FixedStringHandle* str);

extern uint8_t pExplosiveAmmoTextModesA;

void atexit_pAmmoTextModesA()
{
    char* cursor = (char*)&pExplosiveAmmoTextModesA;
    int i = 7;
    do {
        cursor -= 8;
        BSFixedString_dtor((FixedStringHandle*)cursor);
        --i;
    } while (i >= 0);
}
}   // namespace ns_atexit_pAmmoTextModesA

// @f4 0x142bc9b10
namespace ns_atexit_pCompassModesA {
struct FixedStringHandle {
    uint64_t unk00;
};

void BSFixedString_dtor(FixedStringHandle* str);

extern FixedStringHandle pFQMModesA;

void atexit_pCompassModesA()
{
    FixedStringHandle* cursor = &pFQMModesA;
    int i = 3;
    do {
        --cursor;
        BSFixedString_dtor(cursor);
        --i;
    } while (i >= 0);
}
}   // namespace ns_atexit_pCompassModesA

// @f4 0x142bc9b50
namespace ns_atexit_pCritMeterModesA {
struct FixedStringHandle;

void BSFixedString_dtor(FixedStringHandle* str);

extern uint8_t pActivatePromptModesA;

void atexit_pCritMeterModesA()
{
    char* cursor = (char*)&pActivatePromptModesA;
    int i = 2;
    do {
        cursor -= 8;
        BSFixedString_dtor((FixedStringHandle*)cursor);
        --i;
    } while (i >= 0);
}
}   // namespace ns_atexit_pCritMeterModesA

// @f4 0x142bc9b90
namespace ns_atexit_pCrosshairModesA {
extern "C" void BSFixedString_dtor(void* self);
extern "C" uint8_t pMessagesModesA;

extern "C" void atexit_pCrosshairModesA()
{
    uint8_t* p = &pMessagesModesA;
    int count = 9;
    do {
        p -= 8;
        BSFixedString_dtor(p);
        --count;
    } while (count >= 0);
}
}   // namespace ns_atexit_pCrosshairModesA

// @f4 0x142bc9bd0
namespace ns_atexit_pDefaultModesA {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char pDefaultModesA;
void BSFixedString_dtor(void *object);

void atexit_pDefaultModesA() { BSFixedString_dtor(&pDefaultModesA); }
}   // namespace ns_atexit_pDefaultModesA

// @f4 0x142bc9be0
struct FixedStringHandle;

struct LocalFixedStringHandle;

extern uint8_t pFlashLightWidgetModesA;
void BSFixedString_dtor(FixedStringHandle*);

void atexit_pDirectionalHitIndicatorsModesA()
{
    char* cursor = (char*)&pFlashLightWidgetModesA;
    int i = 4;
    do {
        cursor -= 8;
        BSFixedString_dtor((FixedStringHandle*)(cursor));
        --i;
    } while (i >= 0);
}

// @f4 0x142bc9c20
namespace ns_atexit_pEnemyHealthMeterModesA {
struct FixedStringHandle;

struct LocalFixedStringHandle;
void BSFixedString_dtor(FixedStringHandle*);

extern uint8_t pCrosshairModesA;

void atexit_pEnemyHealthMeterModesA()
{
    char* cursor = (char*)&pCrosshairModesA;
    int i = 9;
    do {
        cursor -= 8;
        BSFixedString_dtor((FixedStringHandle*)(cursor));
        --i;
    } while (i >= 0);
}
}   // namespace ns_atexit_pEnemyHealthMeterModesA

// @f4 0x142bc9c60
namespace ns_atexit_pExperienceMeterModesA {
void BSFixedString_dtor(BSFixedString* string);

// Table of fourteen engine strings built at startup.
extern BSFixedString pExperienceMeterModesA[14];

// At-exit teardown of the string table, last entry first.
void atexit_pExperienceMeterModesA()
{
    BSFixedString* string = pExperienceMeterModesA + 14;
    for (int count = 13; count >= 0; --count)
    {
        --string;
        BSFixedString_dtor(string);
    }
}
}   // namespace ns_atexit_pExperienceMeterModesA

// @f4 0x142bc9ca0
namespace ns_atexit_pExplosiveAmmoTextModesA {
void BSFixedString_dtor(BSFixedString* str);

// Element array of the HUD mode list, released from the back.
extern BSFixedString pDirectionalHitIndicatorsModesA;  // src: PDB 1.10.155

// Dynamic atexit destructor for the explosive ammo text mode strings.
void ExplosiveAmmoTextModesDestructor()  // src: PDB 1.10.155
{
	BSFixedString* item = &pDirectionalHitIndicatorsModesA;

	for (int i = 8; i >= 0; --i)
		BSFixedString_dtor(--item);
}
}   // namespace ns_atexit_pExplosiveAmmoTextModesA

// @f4 0x142bc9ce0
namespace ns_atexit_pExplosiveIndicatorsModesA {
extern StringHandle pExplosiveIndicatorsModesA[5];
void BSFixedString_dtor(StringHandle* string);  // releases a string

// Destroys the 5 strings of the global array at 0x145a62998 at exit, last first.
void atexit_pExplosiveIndicatorsModesA()
{
    StringHandle* string = pExplosiveIndicatorsModesA + 5;
    int count = 4;
    do {
        --string;
        BSFixedString_dtor(string);
    } while (--count >= 0);
}
}   // namespace ns_atexit_pExplosiveIndicatorsModesA

// @f4 0x142bc9d20
namespace ns_atexit_pFQMModesA {
struct FixedStringHandle;

struct LocalFixedStringHandle;
void BSFixedString_dtor(FixedStringHandle*);

extern uint8_t pPerkVaultBoyModesA;

void atexit_pFQMModesA()
{
    char* cursor = (char*)&pPerkVaultBoyModesA;
    int i = 9;
    do {
        cursor -= 8;
        BSFixedString_dtor((FixedStringHandle*)(cursor));
        --i;
    } while (i >= 0);
}
}   // namespace ns_atexit_pFQMModesA

// @f4 0x142bc9d60
namespace ns_atexit_pFlashLightWidgetModesA {
extern unsigned char pTutorialTextModesA[];

extern "C" void BSFixedString_dtor(unsigned char* p);

// Destroys the eight fixed strings of the widget-mode table in reverse order.
// Real name: `anonymous namespace'::`dynamic atexit destructor for 'pFlashLightWidgetModesA''  // src: PDB 1.10.155
void FlashLightWidgetModesAtexitDestructor()
{
    unsigned char* p = pTutorialTextModesA;
    for (int i = 7; i >= 0; --i) {
        p -= 8;
        BSFixedString_dtor(p);
    }
}
}   // namespace ns_atexit_pFlashLightWidgetModesA

// @f4 0x142bc9da0
namespace ns_atexit_pHealthMeterModesA {
struct FixedStringHandle;

struct LocalFixedStringHandle {
    void* unk00;
};

extern LocalFixedStringHandle pEnemyHealthMeterModesA;
void BSFixedString_dtor(FixedStringHandle*);

void atexit_pHealthMeterModesA()
{
    LocalFixedStringHandle* cursor = &pEnemyHealthMeterModesA;
    int count = 7;
    do {
        --cursor;
        BSFixedString_dtor((FixedStringHandle*)cursor);
        --count;
    } while (count >= 0);
}
}   // namespace ns_atexit_pHealthMeterModesA

// @f4 0x142bc9de0
namespace ns_atexit_pHitIndicatorModesA {
struct FixedStringHandle;

void BSFixedString_dtor(FixedStringHandle* str);

extern uint8_t pCompassModesA;

void atexit_pHitIndicatorModesA()
{
    char* cursor = (char*)&pCompassModesA;
    int index = 3;
    do {
        cursor -= 8;
        BSFixedString_dtor((FixedStringHandle*)cursor);
        --index;
    } while (index >= 0);
}
}   // namespace ns_atexit_pHitIndicatorModesA

// @f4 0x142bc9e20
namespace ns_atexit_pItemInfoListModesA {
struct FixedStringHandle;
void BSFixedString_dtor(FixedStringHandle* str);

extern uint8_t pHitIndicatorModesA;

void atexit_pItemInfoListModesA()
{
    char* cursor = (char*)&pHitIndicatorModesA;
    int i = 5;
    do {
        cursor -= 8;
        BSFixedString_dtor((FixedStringHandle*)cursor);
        --i;
    } while (i >= 0);
}
}   // namespace ns_atexit_pItemInfoListModesA

// @f4 0x142bc9e60
namespace ns_atexit_pLocationTextModesA {
struct FixedStringHandle;

struct LocalFixedStringHandle;
void BSFixedString_dtor(FixedStringHandle*);

extern uint8_t pHealthMeterModesA;

void atexit_pLocationTextModesA()
{
    char* cursor = (char*)&pHealthMeterModesA;
    int i = 6;
    do {
        cursor -= 8;
        BSFixedString_dtor((FixedStringHandle*)(cursor));
        --i;
    } while (i >= 0);
}
}   // namespace ns_atexit_pLocationTextModesA

// @f4 0x142bc9ea0
namespace ns_atexit_pMessagesModesA {
struct FixedStringHandle;
void BSFixedString_dtor(FixedStringHandle* str);

extern uint8_t pActionPointsMeterModesA;

void atexit_pMessagesModesA()
{
    char* cursor = (char*)&pActionPointsMeterModesA;
    int i = 20;
    do {
        cursor -= 8;
        BSFixedString_dtor((FixedStringHandle*)cursor);
        --i;
    } while (i >= 0);
}
}   // namespace ns_atexit_pMessagesModesA

// @f4 0x142bc9ee0
namespace ns_atexit_pPerkVaultBoyModesA {
struct FixedStringHandle;

struct LocalFixedStringHandle;
void BSFixedString_dtor(FixedStringHandle*);

extern uint8_t pQuestUpdateModesA;

void atexit_pPerkVaultBoyModesA()
{
    char* cursor = (char*)&pQuestUpdateModesA;
    int count = 0x13;
    do {
        cursor -= 8;
        BSFixedString_dtor((FixedStringHandle*)(cursor));
        --count;
    } while (count >= 0);
}
}   // namespace ns_atexit_pPerkVaultBoyModesA

// @f4 0x142bc9f20
namespace ns_atexit_pPowerArmorGeometryModesA {
struct FixedStringHandle;

struct LocalFixedStringHandle;
void BSFixedString_dtor(FixedStringHandle*);

extern char pLocationTextModesA;

void atexit_pPowerArmorGeometryModesA()
{
    char* cursor = &pLocationTextModesA;
    int i = 8;
    do {
        cursor -= 8;
        BSFixedString_dtor((FixedStringHandle*)(cursor));
        --i;
    } while (i >= 0);
}
}   // namespace ns_atexit_pPowerArmorGeometryModesA

// @f4 0x142bc9f60
namespace ns_atexit_pQuestUpdateModesA {
struct FixedStringHandle;
void BSFixedString_dtor(FixedStringHandle* str);

extern uint8_t pActiveEffectsWidgetModesA;

void atexit_pQuestUpdateModesA()
{
    char* cursor = (char*)&pActiveEffectsWidgetModesA;
    int i = 19;
    do {
        cursor -= 8;
        BSFixedString_dtor((FixedStringHandle*)cursor);
        --i;
    } while (i >= 0);
}
}   // namespace ns_atexit_pQuestUpdateModesA

// @f4 0x142bc9fa0
namespace ns_atexit_pRadiationMeterModesA {
struct FixedStringHandle;

struct LocalFixedStringHandle;

extern uint8_t pExperienceMeterModesA;
void BSFixedString_dtor(FixedStringHandle*);

void atexit_pRadiationMeterModesA()
{
    char* cursor = (char*)&pExperienceMeterModesA;
    int i = 9;
    do {
        cursor -= 8;
        BSFixedString_dtor((FixedStringHandle*)(cursor));
        --i;
    } while (i >= 0);
}
}   // namespace ns_atexit_pRadiationMeterModesA

// @f4 0x142bc9fe0
namespace ns_atexit_pStealthMeterModesA {
struct FixedStringHandle;

struct LocalFixedStringHandle;
void BSFixedString_dtor(FixedStringHandle*);

extern uint8_t pPowerArmorGeometryModesA;

void atexit_pStealthMeterModesA()
{
    char* cursor = (char*)&pPowerArmorGeometryModesA;
    int i = 4;
    do {
        cursor -= 8;
        BSFixedString_dtor((FixedStringHandle*)(cursor));
        --i;
    } while (i >= 0);
}
}   // namespace ns_atexit_pStealthMeterModesA

// @f4 0x142bca020
namespace ns_atexit_pSubtitlesModesA {
struct FixedStringHandle;
void BSFixedString_dtor(FixedStringHandle* str);

extern uint8_t pCritMeterModesA;

void atexit_pSubtitlesModesA()
{
    char* cursor = (char*)&pCritMeterModesA;
    int i = 0xe;
    do {
        cursor -= 8;
        BSFixedString_dtor((FixedStringHandle*)cursor);
        --i;
    } while (i >= 0);
}
}   // namespace ns_atexit_pSubtitlesModesA

// @f4 0x142bca060
namespace ns_atexit_pTutorialTextModesA {
class BSFixedString
{
public:
    void* m_data;
    ~BSFixedString();
};

extern BSFixedString pVaultBoyConditionImageModesA[];

// src: PC_PDB_2019 0x142bca060
void atexit_pTutorialTextModesA()
{
    BSFixedString* item = pVaultBoyConditionImageModesA;
    int remaining = 20;
    do
    {
        --item;
        item->~BSFixedString();
    }
    while (--remaining >= 0);
}
}   // namespace ns_atexit_pTutorialTextModesA

// @f4 0x142bca0a0
namespace ns_atexit_pVaultBoyConditionImageModesA {
struct FixedStringHandle;

struct LocalFixedStringHandle;
void BSFixedString_dtor(FixedStringHandle*);

extern uint8_t atexit_pVaultBoyConditionImageModesA_data;

void atexit_pVaultBoyConditionImageModesA()
{
    char* cursor = (char*)&atexit_pVaultBoyConditionImageModesA_data;
    int i = 5;
    do {
        cursor -= 8;
        BSFixedString_dtor((FixedStringHandle*)(cursor));
        --i;
    } while (i >= 0);
}
}   // namespace ns_atexit_pVaultBoyConditionImageModesA
