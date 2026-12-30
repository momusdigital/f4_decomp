// Functions of game/interface/hud/HUDMarkerData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include <stdint.h>
#include "Setting.h"
#include <intrin.h>
#include "shared/FixedString.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "fields/HUDMarkerData.h"
#include "types/BSFixedStringCS.h"
#include "types/HUDMarkerData.h"

// @f4 0x140a385e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDMarkerData_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDMarkerData_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HUDMarkerData_lambda_3917b636_operator_call

// @f4 0x140a38630  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDMarkerData_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDMarkerData_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_HUDMarkerData_lambda_4b841932_operator_call

// @f4 0x140a38680  game/interface/hud/HUDMarkerData.cpp:158
struct Object;

struct Object
{
	unsigned int u0;
	float f4;
	float f8;
	float fc;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned int u30;
	unsigned short u34;
};

extern unsigned int BSUntypedPointerHandle_21_5_hNull;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern unsigned __int64 NiPoint2_ZERO;

Object* HUDMarkerData_ctor(Object* apThis)
{
	apThis->u0 = BSUntypedPointerHandle_21_5_hNull;
	apThis->f4 = NiPoint3_ZERO;
	apThis->f8 = NiPoint3_ZERO_y;
	float v0 = NiPoint3_ZERO_z;
	apThis->fc = v0;
	unsigned __int64 v1 = NiPoint2_ZERO;
	apThis->u30 = 0x5a;
	apThis->u10 = v1;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u34 = 0;
	return apThis;
}

// @f4 0x140a38940  game/interface/hud/HUDMarkerData.cpp:259
// src: PC_PDB_2019 0x140a38940


namespace nsHUDMarkerData
{
	const BSFixedStringCS& QCSQuest();
	const BSFixedStringCS& QCSQuestDoor();
	const BSFixedStringCS& QCSPlayerSet();
	const BSFixedStringCS& QCSEnemy();
	const BSFixedStringCS& QCSLocation();
	const BSFixedStringCS& QCSEnemyTargeted();
	const BSFixedStringCS& QCSRecon();
}


extern unsigned int BSFixedStringCS_QEmptyString_local_static_guard;
extern BSFixedStringCS BSFixedStringCS_QEmptyString_empty;
void BSFixedStringCS_ctor_char(BSFixedStringCS* apString, const char* apText);
void atexit_BSFixedStringCS_QEmptyString_empty_address();
int atexit(void (*)());

const BSFixedStringCS& HUDMarkerData::GetMajorFrame() const
{
	switch (eMarkerIconType) {
	case 1:
		return nsHUDMarkerData::QCSQuest();
	case 2:
		return nsHUDMarkerData::QCSQuestDoor();
	case 3:
		return nsHUDMarkerData::QCSPlayerSet();
	case 4:
		return nsHUDMarkerData::QCSEnemy();
	case 5:
	case 7:
	case 8:
	case 9:
		return nsHUDMarkerData::QCSLocation();
	case 6:
		return nsHUDMarkerData::QCSEnemyTargeted();
	case 10:
		return nsHUDMarkerData::QCSRecon();
	}
	if (!(BSFixedStringCS_QEmptyString_local_static_guard & 1)) {
		BSFixedStringCS_QEmptyString_local_static_guard |= 1;
		BSFixedStringCS_ctor_char(&BSFixedStringCS_QEmptyString_empty, "");
		atexit(atexit_BSFixedStringCS_QEmptyString_empty_address);
	}
	return BSFixedStringCS_QEmptyString_empty;
}

// @f4 0x140a38b10  game/interface/hud/HUDMarkerData.cpp:346
namespace ns_HUDMarkerData_GetFlashSymbolNameForMapMarker {
struct BSFixedString;
enum MapMarkerType {
    kCaveMarker = 0,
    kCityMarker = 1,
    kDiamondCityMarker = 2,
    kEncampmentMarker = 3,
    kFactoryMarker = 4,
    kMonumentMarker = 5,
    kMetroMarker = 6,
    kMilitaryBaseMarker = 7,
    kLandmarkMarker = 8,
    kOfficeMarker = 9,
    kTownRuinsMarker = 10,
    kUrbanRuinsMarker = 11,
    kSancHillsMarker = 12,
    kSettlementMarker = 13,
    kSewerMarker = 14,
    kVaultMarker = 15,
    kAirfieldMarker = 16,
    kBunkerHillMarker = 17,
    kCamperMarker = 18,
    kCarMarker = 19,
    kChurchMarker = 20,
    kCountryClubMarker = 21,
    kCustomHouseMarker = 22,
    kDriveInMarker = 23,
    kElevatedHighwayMarker = 24,
    kFaneuilHallMarker = 25,
    kFarmMarker = 26,
    kFillingStationMarker = 27,
    kForestedMarker = 28,
    kGoodneighborMarker = 29,
    kGraveyardMarker = 30,
    kHospitalMarker = 31,
    kIndustrialDomeMarker = 32,
    kIndustrialStacksMarker = 33,
    kInstituteMarker = 34,
    kIrishPrideMarker = 35,
    kJunkyardMarker = 36,
    kObservatoryMarker = 37,
    kPierMarker = 38,
    kPondLakeMarker = 39,
    kQuarryMarker = 40,
    kRadioactiveAreaMarker = 41,
    kRadioTowerMarker = 42,
    kSalemMarker = 43,
    kSchoolMarker = 44,
    kShipwreckMarker = 45,
    kSubmarineMarker = 46,
    kSwanPondMarker = 47,
    kSynthHeadMarker = 48,
    kTownMarker = 49,
    kBoSMarker = 50,
    kBrownstoneMarker = 51,
    kBunkerMarker = 52,
    kCastleMarker = 53,
    kSkyscraperMarker = 54,
    kLibertaliaMarker = 55,
    kLowRiseMarker = 56,
    kMinutemenMarker = 57,
    kPoliceStationMarker = 58,
    kPrydwenMarker = 59,
    kRailroadFactionMarker = 60,
    kRailroadMarker = 61,
    kSatelliteMarker = 62,
    kSentinelMarker = 63,
    kUSSConstitutionMarker = 64,
    kMechanistMarker = 65,
    kRaiderSettlementMarker = 66,
    kVassalSettlementMarker = 67,
    kPotentialVassalSettlementMarker = 68,
    kBottlingPlantMarker = 69,
    kGalacticMarker = 70,
    kHubMarker = 71,
    kKiddieKingdomeMarker = 72,
    kMonorailMarker = 73,
    kRidesMarker = 74,
    kSafariMarker = 75,
    kWildWestMarker = 76,
    kPOIMarker = 77,
    kDisciplesMarker = 78,
    kOperatorsMarker = 79,
    kPackMarker = 80,
    kDoorMarker = 81,
    kQuestMarker = 82,
    kDoorMarkerAlternate = 83,
    kQuestMarkerAlternate = 84,
    kPlayerSetMarker = 85,
    kPlayerLocMarker = 86,
    kPowerArmorLocMarker = 87,
    kDogmeatMarker = 88,
    kTeammateMarker = 89
};

struct MapMarker {
    char markerData[0x30];
    MapMarkerType type;
};

extern BSFixedString BSFixedStringCS_QEmptyString_empty;
extern unsigned BSFixedStringCS_QEmptyString_local_static_guard;
extern const char str_empty[];
void BSFixedStringCS_ctor_char(BSFixedString*, const char*);
void atexit_BSFixedStringCS_QEmptyString_empty();
int atexit_atonexit(void (*cleanup)());
const BSFixedString& nsHUDMarkerData_QCSCaveMarker();
const BSFixedString& nsHUDMarkerData_QCSCityMarker();
const BSFixedString& nsHUDMarkerData_QCSDiamondCityMarker();
const BSFixedString& nsHUDMarkerData_QCSEncampmentMarker();
const BSFixedString& nsHUDMarkerData_QCSFactoryMarker();
const BSFixedString& nsHUDMarkerData_QCSMonumentMarker();
const BSFixedString& nsHUDMarkerData_QCSMetroMarker();
const BSFixedString& nsHUDMarkerData_QCSMilitaryBaseMarker();
const BSFixedString& nsHUDMarkerData_QCSLandmarkMarker();
const BSFixedString& nsHUDMarkerData_QCSOfficeMarker();
const BSFixedString& nsHUDMarkerData_QCSTownRuinsMarker();
const BSFixedString& nsHUDMarkerData_QCSUrbanRuinsMarker();
const BSFixedString& nsHUDMarkerData_QCSSancHillsMarker();
const BSFixedString& nsHUDMarkerData_QCSSettlementMarker();
const BSFixedString& nsHUDMarkerData_QCSSewerMarker();
const BSFixedString& nsHUDMarkerData_QCSVaultMarker();
const BSFixedString& nsHUDMarkerData_QCSAirfieldMarker();
const BSFixedString& nsHUDMarkerData_QCSBunkerHillMarker();
const BSFixedString& nsHUDMarkerData_QCSCamperMarker();
const BSFixedString& nsHUDMarkerData_QCSCarMarker();
const BSFixedString& nsHUDMarkerData_QCSChurchMarker();
const BSFixedString& nsHUDMarkerData_QCSCountryClubMarker();
const BSFixedString& nsHUDMarkerData_QCSCustomHouseMarker();
const BSFixedString& nsHUDMarkerData_QCSDriveInMarker();
const BSFixedString& nsHUDMarkerData_QCSElevatedHighwayMarker();
const BSFixedString& nsHUDMarkerData_QCSFaneuilHallMarker();
const BSFixedString& nsHUDMarkerData_QCSFarmMarker();
const BSFixedString& nsHUDMarkerData_QCSFillingStationMarker();
const BSFixedString& nsHUDMarkerData_QCSForestedMarker();
const BSFixedString& nsHUDMarkerData_QCSGoodneighborMarker();
const BSFixedString& nsHUDMarkerData_QCSGraveyardMarker();
const BSFixedString& nsHUDMarkerData_QCSHospitalMarker();
const BSFixedString& nsHUDMarkerData_QCSIndustrialDomeMarker();
const BSFixedString& nsHUDMarkerData_QCSIndustrialStacksMarker();
const BSFixedString& nsHUDMarkerData_QCSInstituteMarker();
const BSFixedString& nsHUDMarkerData_QCSIrishPrideMarker();
const BSFixedString& nsHUDMarkerData_QCSJunkyardMarker();
const BSFixedString& nsHUDMarkerData_QCSObservatoryMarker();
const BSFixedString& nsHUDMarkerData_QCSPierMarker();
const BSFixedString& nsHUDMarkerData_QCSPondLakeMarker();
const BSFixedString& nsHUDMarkerData_QCSQuarryMarker();
const BSFixedString& nsHUDMarkerData_QCSRadioactiveAreaMarker();
const BSFixedString& nsHUDMarkerData_QCSRadioTowerMarker();
const BSFixedString& nsHUDMarkerData_QCSSalemMarker();
const BSFixedString& nsHUDMarkerData_QCSSchoolMarker();
const BSFixedString& nsHUDMarkerData_QCSShipwreckMarker();
const BSFixedString& nsHUDMarkerData_QCSSubmarineMarker();
const BSFixedString& nsHUDMarkerData_QCSSwanPondMarker();
const BSFixedString& nsHUDMarkerData_QCSSynthHeadMarker();
const BSFixedString& nsHUDMarkerData_QCSTownMarker();
const BSFixedString& nsHUDMarkerData_QCSBoSMarker();
const BSFixedString& nsHUDMarkerData_QCSBrownstoneMarker();
const BSFixedString& nsHUDMarkerData_QCSBunkerMarker();
const BSFixedString& nsHUDMarkerData_QCSCastleMarker();
const BSFixedString& nsHUDMarkerData_QCSSkyscraperMarker();
const BSFixedString& nsHUDMarkerData_QCSLibertaliaMarker();
const BSFixedString& nsHUDMarkerData_QCSLowRiseMarker();
const BSFixedString& nsHUDMarkerData_QCSMinutemenMarker();
const BSFixedString& nsHUDMarkerData_QCSPoliceStationMarker();
const BSFixedString& nsHUDMarkerData_QCSPrydwenMarker();
const BSFixedString& nsHUDMarkerData_QCSRailroadFactionMarker();
const BSFixedString& nsHUDMarkerData_QCSRailroadMarker();
const BSFixedString& nsHUDMarkerData_QCSSatelliteMarker();
const BSFixedString& nsHUDMarkerData_QCSSentinelMarker();
const BSFixedString& nsHUDMarkerData_QCSUSSConstitutionMarker();
const BSFixedString& nsHUDMarkerData_QCSMechanistMarker();
const BSFixedString& nsHUDMarkerData_QCSRaiderSettlementMarker();
const BSFixedString& nsHUDMarkerData_QCSVassalSettlementMarker();
const BSFixedString& nsHUDMarkerData_QCSPotentialVassalSettlementMarker();
const BSFixedString& nsHUDMarkerData_QCSBottlingPlantMarker();
const BSFixedString& nsHUDMarkerData_QCSGalacticMarker();
const BSFixedString& nsHUDMarkerData_QCSHubMarker();
const BSFixedString& nsHUDMarkerData_QCSKiddieKingdomeMarker();
const BSFixedString& nsHUDMarkerData_QCSMonorailMarker();
const BSFixedString& nsHUDMarkerData_QCSRidesMarker();
const BSFixedString& nsHUDMarkerData_QCSSafariMarker();
const BSFixedString& nsHUDMarkerData_QCSWildWestMarker();
const BSFixedString& nsHUDMarkerData_QCSPOIMarker();
const BSFixedString& nsHUDMarkerData_QCSDisciplesMarker();
const BSFixedString& nsHUDMarkerData_QCSOperatorsMarker();
const BSFixedString& nsHUDMarkerData_QCSPackMarker();
const BSFixedString& nsHUDMarkerData_QCSDoorMarker();
const BSFixedString& nsHUDMarkerData_QCSQuestMarker();
const BSFixedString& nsHUDMarkerData_QCSPlayerSetMarker();
const BSFixedString& nsHUDMarkerData_QCSPlayerLocMarker();
const BSFixedString& nsHUDMarkerData_QCSPowerArmorLocMarker();
const BSFixedString& nsHUDMarkerData_QCSDogmeatMarker();
const BSFixedString& nsHUDMarkerData_QCSTeammateMarker();

const BSFixedString& HUDMarkerData_GetFlashSymbolNameForMapMarker(const MapMarker* marker)
{
    switch (marker->type) {
    case kCaveMarker: return nsHUDMarkerData_QCSCaveMarker();
    case kCityMarker: return nsHUDMarkerData_QCSCityMarker();
    case kDiamondCityMarker: return nsHUDMarkerData_QCSDiamondCityMarker();
    case kEncampmentMarker: return nsHUDMarkerData_QCSEncampmentMarker();
    case kFactoryMarker: return nsHUDMarkerData_QCSFactoryMarker();
    case kMonumentMarker: return nsHUDMarkerData_QCSMonumentMarker();
    case kMetroMarker: return nsHUDMarkerData_QCSMetroMarker();
    case kMilitaryBaseMarker: return nsHUDMarkerData_QCSMilitaryBaseMarker();
    case kLandmarkMarker: return nsHUDMarkerData_QCSLandmarkMarker();
    case kOfficeMarker: return nsHUDMarkerData_QCSOfficeMarker();
    case kTownRuinsMarker: return nsHUDMarkerData_QCSTownRuinsMarker();
    case kUrbanRuinsMarker: return nsHUDMarkerData_QCSUrbanRuinsMarker();
    case kSancHillsMarker: return nsHUDMarkerData_QCSSancHillsMarker();
    case kSettlementMarker: return nsHUDMarkerData_QCSSettlementMarker();
    case kSewerMarker: return nsHUDMarkerData_QCSSewerMarker();
    case kVaultMarker: return nsHUDMarkerData_QCSVaultMarker();
    case kAirfieldMarker: return nsHUDMarkerData_QCSAirfieldMarker();
    case kBunkerHillMarker: return nsHUDMarkerData_QCSBunkerHillMarker();
    case kCamperMarker: return nsHUDMarkerData_QCSCamperMarker();
    case kCarMarker: return nsHUDMarkerData_QCSCarMarker();
    case kChurchMarker: return nsHUDMarkerData_QCSChurchMarker();
    case kCountryClubMarker: return nsHUDMarkerData_QCSCountryClubMarker();
    case kCustomHouseMarker: return nsHUDMarkerData_QCSCustomHouseMarker();
    case kDriveInMarker: return nsHUDMarkerData_QCSDriveInMarker();
    case kElevatedHighwayMarker: return nsHUDMarkerData_QCSElevatedHighwayMarker();
    case kFaneuilHallMarker: return nsHUDMarkerData_QCSFaneuilHallMarker();
    case kFarmMarker: return nsHUDMarkerData_QCSFarmMarker();
    case kFillingStationMarker: return nsHUDMarkerData_QCSFillingStationMarker();
    case kForestedMarker: return nsHUDMarkerData_QCSForestedMarker();
    case kGoodneighborMarker: return nsHUDMarkerData_QCSGoodneighborMarker();
    case kGraveyardMarker: return nsHUDMarkerData_QCSGraveyardMarker();
    case kHospitalMarker: return nsHUDMarkerData_QCSHospitalMarker();
    case kIndustrialDomeMarker: return nsHUDMarkerData_QCSIndustrialDomeMarker();
    case kIndustrialStacksMarker: return nsHUDMarkerData_QCSIndustrialStacksMarker();
    case kInstituteMarker: return nsHUDMarkerData_QCSInstituteMarker();
    case kIrishPrideMarker: return nsHUDMarkerData_QCSIrishPrideMarker();
    case kJunkyardMarker: return nsHUDMarkerData_QCSJunkyardMarker();
    case kObservatoryMarker: return nsHUDMarkerData_QCSObservatoryMarker();
    case kPierMarker: return nsHUDMarkerData_QCSPierMarker();
    case kPondLakeMarker: return nsHUDMarkerData_QCSPondLakeMarker();
    case kQuarryMarker: return nsHUDMarkerData_QCSQuarryMarker();
    case kRadioactiveAreaMarker: return nsHUDMarkerData_QCSRadioactiveAreaMarker();
    case kRadioTowerMarker: return nsHUDMarkerData_QCSRadioTowerMarker();
    case kSalemMarker: return nsHUDMarkerData_QCSSalemMarker();
    case kSchoolMarker: return nsHUDMarkerData_QCSSchoolMarker();
    case kShipwreckMarker: return nsHUDMarkerData_QCSShipwreckMarker();
    case kSubmarineMarker: return nsHUDMarkerData_QCSSubmarineMarker();
    case kSwanPondMarker: return nsHUDMarkerData_QCSSwanPondMarker();
    case kSynthHeadMarker: return nsHUDMarkerData_QCSSynthHeadMarker();
    case kTownMarker: return nsHUDMarkerData_QCSTownMarker();
    case kBoSMarker: return nsHUDMarkerData_QCSBoSMarker();
    case kBrownstoneMarker: return nsHUDMarkerData_QCSBrownstoneMarker();
    case kBunkerMarker: return nsHUDMarkerData_QCSBunkerMarker();
    case kCastleMarker: return nsHUDMarkerData_QCSCastleMarker();
    case kSkyscraperMarker: return nsHUDMarkerData_QCSSkyscraperMarker();
    case kLibertaliaMarker: return nsHUDMarkerData_QCSLibertaliaMarker();
    case kLowRiseMarker: return nsHUDMarkerData_QCSLowRiseMarker();
    case kMinutemenMarker: return nsHUDMarkerData_QCSMinutemenMarker();
    case kPoliceStationMarker: return nsHUDMarkerData_QCSPoliceStationMarker();
    case kPrydwenMarker: return nsHUDMarkerData_QCSPrydwenMarker();
    case kRailroadFactionMarker: return nsHUDMarkerData_QCSRailroadFactionMarker();
    case kRailroadMarker: return nsHUDMarkerData_QCSRailroadMarker();
    case kSatelliteMarker: return nsHUDMarkerData_QCSSatelliteMarker();
    case kSentinelMarker: return nsHUDMarkerData_QCSSentinelMarker();
    case kUSSConstitutionMarker: return nsHUDMarkerData_QCSUSSConstitutionMarker();
    case kDoorMarker:
    case kDoorMarkerAlternate: return nsHUDMarkerData_QCSDoorMarker();
    case kQuestMarker:
    case kQuestMarkerAlternate: return nsHUDMarkerData_QCSQuestMarker();
    case kPlayerSetMarker: return nsHUDMarkerData_QCSPlayerSetMarker();
    case kPlayerLocMarker: return nsHUDMarkerData_QCSPlayerLocMarker();
    case kPowerArmorLocMarker: return nsHUDMarkerData_QCSPowerArmorLocMarker();
    case kDogmeatMarker: return nsHUDMarkerData_QCSDogmeatMarker();
    case kTeammateMarker: return nsHUDMarkerData_QCSTeammateMarker();
    case kMechanistMarker: return nsHUDMarkerData_QCSMechanistMarker();
    case kRaiderSettlementMarker: return nsHUDMarkerData_QCSRaiderSettlementMarker();
    case kVassalSettlementMarker: return nsHUDMarkerData_QCSVassalSettlementMarker();
    case kPotentialVassalSettlementMarker: return nsHUDMarkerData_QCSPotentialVassalSettlementMarker();
    case kBottlingPlantMarker: return nsHUDMarkerData_QCSBottlingPlantMarker();
    case kGalacticMarker: return nsHUDMarkerData_QCSGalacticMarker();
    case kHubMarker: return nsHUDMarkerData_QCSHubMarker();
    case kKiddieKingdomeMarker: return nsHUDMarkerData_QCSKiddieKingdomeMarker();
    case kMonorailMarker: return nsHUDMarkerData_QCSMonorailMarker();
    case kRidesMarker: return nsHUDMarkerData_QCSRidesMarker();
    case kSafariMarker: return nsHUDMarkerData_QCSSafariMarker();
    case kWildWestMarker: return nsHUDMarkerData_QCSWildWestMarker();
    case kPOIMarker: return nsHUDMarkerData_QCSPOIMarker();
    case kDisciplesMarker: return nsHUDMarkerData_QCSDisciplesMarker();
    case kPackMarker: return nsHUDMarkerData_QCSPackMarker();
    case kOperatorsMarker: return nsHUDMarkerData_QCSOperatorsMarker();
    default:
        if (!(BSFixedStringCS_QEmptyString_local_static_guard & 1)) {
            BSFixedStringCS_QEmptyString_local_static_guard |= 1;
            BSFixedStringCS_ctor_char(&BSFixedStringCS_QEmptyString_empty, str_empty);
            atexit_atonexit(atexit_BSFixedStringCS_QEmptyString_empty);
        }
        return BSFixedStringCS_QEmptyString_empty;
    }
}
}   // namespace ns_HUDMarkerData_GetFlashSymbolNameForMapMarker

// @f4 0x140a39000  game/interface/hud/HUDMarkerData.cpp:449
extern float fQuestMarkerMinPercentSize_uValue_str;
extern float fQuestMarkerMaxPercentSize_uValue_str;
extern float fQuestMarkerFullSizeDistance_uValue_str;
extern float fQuestMarkerMinSizeDistance_uValue_str;

float HUDMarkerData_CalculateQuestMarkerDisplayScale(int64_t self)
{
  float value1;
  float value2;

  value2 = ((((fields::HUDMarkerData *)self)->fMarkerDisplayDistance - fQuestMarkerFullSizeDistance_uValue_str) / (fQuestMarkerMinSizeDistance_uValue_str - fQuestMarkerFullSizeDistance_uValue_str)) *
          (fQuestMarkerMinPercentSize_uValue_str - fQuestMarkerMaxPercentSize_uValue_str) + fQuestMarkerMaxPercentSize_uValue_str;
  if (fQuestMarkerMaxPercentSize_uValue_str < value2) {
    return fQuestMarkerMaxPercentSize_uValue_str;
  }
  value1 = fQuestMarkerMinPercentSize_uValue_str;
  if (fQuestMarkerMinPercentSize_uValue_str <= value2) {
    value1 = value2;
  }
  return value1;
}

// @f4 0x140a39150  game/interface/hud/HUDMarkerData.cpp:455
// src: reasoned name. The fields this function touches.
struct Record {
    uint32_t id;  // 0
    char unk4[0x20];
    uint32_t kind;  // 24
};

// src: reasoned name. Whether both records have the same id and kind.
bool HUDMarkerData_IsMatchFor(const Record* record, const Record* other)
{
    if (record->id == other->id && record->kind == other->kind) {
        return true;
    }
    return false;
}

// @f4 0x140a39320  game/interface/hud/HUDMarkerData.cpp:33
namespace ns_nsHUDMarkerData_QCSQuest {
extern int S3_HUDMarkerData;
extern unsigned char QuestStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSQuest_QuestStr();

void* nsHUDMarkerData_QCSQuest()
{
    if ((S3_HUDMarkerData & 1) == 0)
    {
        S3_HUDMarkerData = S3_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(QuestStr, "Quest");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSQuest_QuestStr);
    }
    return QuestStr;
}
}   // namespace ns_nsHUDMarkerData_QCSQuest

// @f4 0x140a39380  game/interface/hud/HUDMarkerData.cpp:34
namespace ns_nsHUDMarkerData_QCSQuestDoor {
extern int S4_HUDMarkerData;
extern unsigned char QuestDoorStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSQuestDoor_QuestDoorStr();

void* nsHUDMarkerData_QCSQuestDoor()
{
    if ((S4_HUDMarkerData & 1) == 0)
    {
        S4_HUDMarkerData = S4_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(QuestDoorStr, "QuestDoor");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSQuestDoor_QuestDoorStr);
    }
    return QuestDoorStr;
}
}   // namespace ns_nsHUDMarkerData_QCSQuestDoor

// @f4 0x140a393e0  game/interface/hud/HUDMarkerData.cpp:35
namespace ns_nsHUDMarkerData_QCSPlayerSet {
struct BSFixedStringCS { uint8_t unknown0[8]; };
extern int S5_HUDMarkerData;
extern BSFixedStringCS PlayerSetStr;
extern void* atexit_nsHUDMarkerData_QCSPlayerSet_PlayerSetStr;
void BSFixedStringCS_ctor_char(BSFixedStringCS* obj, const char* name);
void atexit_atonexit(void* reg);
// Returns the singleton, constructing it on first use.
BSFixedStringCS* nsHUDMarkerData_QCSPlayerSet()
{
    if (!(S5_HUDMarkerData & 1)) {
        S5_HUDMarkerData |= 1;
        BSFixedStringCS_ctor_char(&PlayerSetStr, "PlayerSet");
        atexit_atonexit(&atexit_nsHUDMarkerData_QCSPlayerSet_PlayerSetStr);
    }
    return &PlayerSetStr;
}
}   // namespace ns_nsHUDMarkerData_QCSPlayerSet

// @f4 0x140a39440  game/interface/hud/HUDMarkerData.cpp:36
namespace ns_nsHUDMarkerData_QCSEnemy {
extern int S6_HUDMarkerData;
extern unsigned char EnemyStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSEnemy_EnemyStr();

void* nsHUDMarkerData_QCSEnemy()
{
    if ((S6_HUDMarkerData & 1) == 0)
    {
        S6_HUDMarkerData = S6_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(EnemyStr, "Enemy");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSEnemy_EnemyStr);
    }
    return EnemyStr;
}
}   // namespace ns_nsHUDMarkerData_QCSEnemy

// @f4 0x140a394a0  game/interface/hud/HUDMarkerData.cpp:37
namespace ns_nsHUDMarkerData_QCSLocation {
extern int S7_HUDMarkerData;
extern unsigned char LocationStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSLocation_LocationStr();

void* nsHUDMarkerData_QCSLocation()
{
    if ((S7_HUDMarkerData & 1) == 0)
    {
        S7_HUDMarkerData = S7_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(LocationStr, "Location");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSLocation_LocationStr);
    }
    return LocationStr;
}
}   // namespace ns_nsHUDMarkerData_QCSLocation

// @f4 0x140a39500  game/interface/hud/HUDMarkerData.cpp:38
namespace ns_nsHUDMarkerData_QCSEnemyTargeted {
extern int S8_HUDMarkerData;
extern unsigned char EnemyTargetedStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSEnemyTargeted_EnemyTargetedStr();

void* nsHUDMarkerData_QCSEnemyTargeted()
{
    if ((S8_HUDMarkerData & 1) == 0)
    {
        S8_HUDMarkerData = S8_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(EnemyTargetedStr, "EnemyTargeted");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSEnemyTargeted_EnemyTargetedStr);
    }
    return EnemyTargetedStr;
}
}   // namespace ns_nsHUDMarkerData_QCSEnemyTargeted

// @f4 0x140a39560  game/interface/hud/HUDMarkerData.cpp:39
namespace ns_nsHUDMarkerData_QCSFollower {
extern int S9_HUDMarkerData;
extern unsigned char FollowerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSFollower_FollowerStr();

void* nsHUDMarkerData_QCSFollower()
{
    if ((S9_HUDMarkerData & 1) == 0)
    {
        S9_HUDMarkerData = S9_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(FollowerStr, "Follower");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSFollower_FollowerStr);
    }
    return FollowerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSFollower

// @f4 0x140a395c0  game/interface/hud/HUDMarkerData.cpp:40
namespace ns_nsHUDMarkerData_QCSRecon {
extern int S10_HUDMarkerData;
extern unsigned char ReconStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSRecon_ReconStr();

void* nsHUDMarkerData_QCSRecon()
{
    if ((S10_HUDMarkerData & 1) == 0)
    {
        S10_HUDMarkerData = S10_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(ReconStr, "Recon");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSRecon_ReconStr);
    }
    return ReconStr;
}
}   // namespace ns_nsHUDMarkerData_QCSRecon

// @f4 0x140a39620  game/interface/hud/HUDMarkerData.cpp:41
namespace ns_nsHUDMarkerData_QCSDirection {
extern int S11_HUDMarkerData;
extern unsigned char DirectionStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSDirection_DirectionStr();

void* nsHUDMarkerData_QCSDirection()
{
    if ((S11_HUDMarkerData & 1) == 0)
    {
        S11_HUDMarkerData = S11_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(DirectionStr, "Direction");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSDirection_DirectionStr);
    }
    return DirectionStr;
}
}   // namespace ns_nsHUDMarkerData_QCSDirection

// @f4 0x140a39680  game/interface/hud/HUDMarkerData.cpp:44
namespace ns_nsHUDMarkerData_QCSBelowPlayer {
extern int S12_HUDMarkerData;
extern unsigned char BelowPlayerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSBelowPlayer_BelowPlayerStr();

void* nsHUDMarkerData_QCSBelowPlayer()
{
    if ((S12_HUDMarkerData & 1) == 0)
    {
        S12_HUDMarkerData = S12_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(BelowPlayerStr, "BelowPlayer");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSBelowPlayer_BelowPlayerStr);
    }
    return BelowPlayerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSBelowPlayer

// @f4 0x140a396e0  game/interface/hud/HUDMarkerData.cpp:45
namespace ns_nsHUDMarkerData_QCSLevelWithPlayer {
extern int S13_HUDMarkerData;
extern unsigned char LevelWithPlayerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSLevelWithPlayer_LevelWithPlayerStr();

void* nsHUDMarkerData_QCSLevelWithPlayer()
{
    if ((S13_HUDMarkerData & 1) == 0)
    {
        S13_HUDMarkerData = S13_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(LevelWithPlayerStr, "LevelWithPlayer");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSLevelWithPlayer_LevelWithPlayerStr);
    }
    return LevelWithPlayerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSLevelWithPlayer

// @f4 0x140a39740  game/interface/hud/HUDMarkerData.cpp:46
namespace ns_nsHUDMarkerData_QCSAbovePlayer {
extern int S14_HUDMarkerData;
extern unsigned char AbovePlayerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSAbovePlayer_AbovePlayerStr();

void* nsHUDMarkerData_QCSAbovePlayer()
{
    if ((S14_HUDMarkerData & 1) == 0)
    {
        S14_HUDMarkerData = S14_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(AbovePlayerStr, "AbovePlayer");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSAbovePlayer_AbovePlayerStr);
    }
    return AbovePlayerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSAbovePlayer

// @f4 0x140a397a0  game/interface/hud/HUDMarkerData.cpp:47
namespace ns_nsHUDMarkerData_QCSDiscovered {
extern int S15_HUDMarkerData;
extern unsigned char DiscoveredStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSDiscovered_DiscoveredStr();

void* nsHUDMarkerData_QCSDiscovered()
{
    if ((S15_HUDMarkerData & 1) == 0)
    {
        S15_HUDMarkerData = S15_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(DiscoveredStr, "Discovered");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSDiscovered_DiscoveredStr);
    }
    return DiscoveredStr;
}
}   // namespace ns_nsHUDMarkerData_QCSDiscovered

// @f4 0x140a39800  game/interface/hud/HUDMarkerData.cpp:48
namespace ns_nsHUDMarkerData_QCSUndiscovered {
extern int S16_HUDMarkerData;
extern unsigned char UndiscoveredStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSUndiscovered_UndiscoveredStr();

void* nsHUDMarkerData_QCSUndiscovered()
{
    if ((S16_HUDMarkerData & 1) == 0)
    {
        S16_HUDMarkerData = S16_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(UndiscoveredStr, "Undiscovered");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSUndiscovered_UndiscoveredStr);
    }
    return UndiscoveredStr;
}
}   // namespace ns_nsHUDMarkerData_QCSUndiscovered

// @f4 0x140a39860  game/interface/hud/HUDMarkerData.cpp:49
namespace ns_nsHUDMarkerData_QCSTargeted {
extern int S17_HUDMarkerData;
extern unsigned char TargetedStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSTargeted_TargetedStr();

void* nsHUDMarkerData_QCSTargeted()
{
    if ((S17_HUDMarkerData & 1) == 0)
    {
        S17_HUDMarkerData = S17_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(TargetedStr, "Targeted");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSTargeted_TargetedStr);
    }
    return TargetedStr;
}
}   // namespace ns_nsHUDMarkerData_QCSTargeted

// @f4 0x140a398c0  game/interface/hud/HUDMarkerData.cpp:52
namespace ns_nsHUDMarkerData_QCSCaveMarker {
extern int S18_HUDMarkerData;
extern unsigned char CaveMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSCaveMarker_CaveMarkerStr();

void* nsHUDMarkerData_QCSCaveMarker()
{
    if ((S18_HUDMarkerData & 1) == 0)
    {
        S18_HUDMarkerData = S18_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(CaveMarkerStr, "CaveMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSCaveMarker_CaveMarkerStr);
    }
    return CaveMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSCaveMarker

// @f4 0x140a39920  game/interface/hud/HUDMarkerData.cpp:53
namespace ns_nsHUDMarkerData_QCSCityMarker {
extern int S19_HUDMarkerData;
extern unsigned char CityMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSCityMarker_CityMarkerStr();

void* nsHUDMarkerData_QCSCityMarker()
{
    if ((S19_HUDMarkerData & 1) == 0)
    {
        S19_HUDMarkerData = S19_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(CityMarkerStr, "CityMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSCityMarker_CityMarkerStr);
    }
    return CityMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSCityMarker

// @f4 0x140a39980  game/interface/hud/HUDMarkerData.cpp:54
namespace ns_nsHUDMarkerData_QCSDiamondCityMarker {
extern int S20_HUDMarkerData;
extern unsigned char DiamondCityMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSDiamondCityMarker_DiamondCityMarkerStr();

void* nsHUDMarkerData_QCSDiamondCityMarker()
{
    if ((S20_HUDMarkerData & 1) == 0)
    {
        S20_HUDMarkerData = S20_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(DiamondCityMarkerStr, "DiamondCityMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSDiamondCityMarker_DiamondCityMarkerStr);
    }
    return DiamondCityMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSDiamondCityMarker

// @f4 0x140a399e0  game/interface/hud/HUDMarkerData.cpp:55
namespace ns_nsHUDMarkerData_QCSEncampmentMarker {
extern int S21_HUDMarkerData;
extern unsigned char EncampmentMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSEncampmentMarker_EncampmentMarkerStr();

void* nsHUDMarkerData_QCSEncampmentMarker()
{
    if ((S21_HUDMarkerData & 1) == 0)
    {
        S21_HUDMarkerData = S21_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(EncampmentMarkerStr, "EncampmentMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSEncampmentMarker_EncampmentMarkerStr);
    }
    return EncampmentMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSEncampmentMarker

// @f4 0x140a39a40  game/interface/hud/HUDMarkerData.cpp:56
namespace ns_nsHUDMarkerData_QCSFactoryMarker {
extern int S22_HUDMarkerData;
extern unsigned char FactoryMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSFactoryMarker_FactoryMarkerStr();

void* nsHUDMarkerData_QCSFactoryMarker()
{
    if ((S22_HUDMarkerData & 1) == 0)
    {
        S22_HUDMarkerData = S22_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(FactoryMarkerStr, "FactoryMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSFactoryMarker_FactoryMarkerStr);
    }
    return FactoryMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSFactoryMarker

// @f4 0x140a39aa0  game/interface/hud/HUDMarkerData.cpp:57
namespace ns_nsHUDMarkerData_QCSMonumentMarker {
extern int S23_HUDMarkerData;
extern unsigned char MonumentMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSMonumentMarker_MonumentMarkerStr();

void* nsHUDMarkerData_QCSMonumentMarker()
{
    if ((S23_HUDMarkerData & 1) == 0)
    {
        S23_HUDMarkerData = S23_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(MonumentMarkerStr, "MonumentMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSMonumentMarker_MonumentMarkerStr);
    }
    return MonumentMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSMonumentMarker

// @f4 0x140a39b00  game/interface/hud/HUDMarkerData.cpp:58
namespace ns_nsHUDMarkerData_QCSMetroMarker {
extern int S24_HUDMarkerData;
extern unsigned char MetroMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSMetroMarker_MetroMarkerStr();

void* nsHUDMarkerData_QCSMetroMarker()
{
    if ((S24_HUDMarkerData & 1) == 0)
    {
        S24_HUDMarkerData = S24_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(MetroMarkerStr, "MetroMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSMetroMarker_MetroMarkerStr);
    }
    return MetroMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSMetroMarker

// @f4 0x140a39b60  game/interface/hud/HUDMarkerData.cpp:59
namespace ns_nsHUDMarkerData_QCSMilitaryBaseMarker {
extern uint32_t S25_HUDMarkerData;
extern BSFixedString MilitaryBaseMarkerStr;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_nsHUDMarkerData_QCSMilitaryBaseMarker_MilitaryBaseMarkerStr();
int atexit_atonexit(void (*func)());

// src: STRING "MilitaryBaseMarker" (function-local static keyword name)
BSFixedString* GetMilitaryBaseMarkerString()
{
    if (!(S25_HUDMarkerData & 1)) {
        S25_HUDMarkerData |= 1;
        BSFixedStringCS_ctor_char(&MilitaryBaseMarkerStr, "MilitaryBaseMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSMilitaryBaseMarker_MilitaryBaseMarkerStr);
    }
    return &MilitaryBaseMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSMilitaryBaseMarker

// @f4 0x140a39bc0  game/interface/hud/HUDMarkerData.cpp:60
namespace ns_nsHUDMarkerData_QCSLandmarkMarker {
extern int S26_HUDMarkerData;
extern unsigned char LandmarkMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSLandmarkMarker_LandmarkMarkerStr();

void* nsHUDMarkerData_QCSLandmarkMarker()
{
    if ((S26_HUDMarkerData & 1) == 0)
    {
        S26_HUDMarkerData = S26_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(LandmarkMarkerStr, "LandmarkMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSLandmarkMarker_LandmarkMarkerStr);
    }
    return LandmarkMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSLandmarkMarker

// @f4 0x140a39c20  game/interface/hud/HUDMarkerData.cpp:61
namespace ns_nsHUDMarkerData_QCSOfficeMarker {
extern int S27_HUDMarkerData;
extern unsigned char OfficeMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSOfficeMarker_OfficeMarkerStr();

void* nsHUDMarkerData_QCSOfficeMarker()
{
    if ((S27_HUDMarkerData & 1) == 0)
    {
        S27_HUDMarkerData = S27_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(OfficeMarkerStr, "OfficeMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSOfficeMarker_OfficeMarkerStr);
    }
    return OfficeMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSOfficeMarker

// @f4 0x140a39c80  game/interface/hud/HUDMarkerData.cpp:62
namespace ns_nsHUDMarkerData_QCSTownRuinsMarker {
extern int S28_HUDMarkerData;
extern unsigned char TownRuinsMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSTownRuinsMarker_TownRuinsMarkerStr();

void* nsHUDMarkerData_QCSTownRuinsMarker()
{
    if ((S28_HUDMarkerData & 1) == 0)
    {
        S28_HUDMarkerData = S28_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(TownRuinsMarkerStr, "TownRuinsMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSTownRuinsMarker_TownRuinsMarkerStr);
    }
    return TownRuinsMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSTownRuinsMarker

// @f4 0x140a39ce0  game/interface/hud/HUDMarkerData.cpp:63
namespace ns_nsHUDMarkerData_QCSUrbanRuinsMarker {

extern FixedString UrbanRuinsMarkerStr;
extern uint32_t S29_HUDMarkerData;
void atexit_nsHUDMarkerData_QCSUrbanRuinsMarker_UrbanRuinsMarkerStr();

void BSFixedStringCS_ctor_char(FixedString* destination, const char* text);
int atexit_atonexit(void (*cleanup)());

FixedString* nsHUDMarkerData_QCSUrbanRuinsMarker()
{
    const uint32_t initialized = 1;
    if (!(S29_HUDMarkerData & initialized))
    {
        S29_HUDMarkerData |= initialized;
        BSFixedStringCS_ctor_char(&UrbanRuinsMarkerStr, "UrbanRuinsMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSUrbanRuinsMarker_UrbanRuinsMarkerStr);
    }
    return &UrbanRuinsMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSUrbanRuinsMarker

// @f4 0x140a39d40  game/interface/hud/HUDMarkerData.cpp:64
namespace ns_nsHUDMarkerData_QCSSancHillsMarker {
extern int S30_HUDMarkerData;
extern unsigned char SancHillsMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSSancHillsMarker_SancHillsMarkerStr();

void* nsHUDMarkerData_QCSSancHillsMarker()
{
    if ((S30_HUDMarkerData & 1) == 0)
    {
        S30_HUDMarkerData = S30_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(SancHillsMarkerStr, "SancHillsMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSSancHillsMarker_SancHillsMarkerStr);
    }
    return SancHillsMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSSancHillsMarker

// @f4 0x140a39da0  game/interface/hud/HUDMarkerData.cpp:65
namespace ns_nsHUDMarkerData_QCSSettlementMarker {
extern int S31_HUDMarkerData;
extern unsigned char SettlementMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSSettlementMarker_SettlementMarkerStr();

void* nsHUDMarkerData_QCSSettlementMarker()
{
    if ((S31_HUDMarkerData & 1) == 0)
    {
        S31_HUDMarkerData = S31_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(SettlementMarkerStr, "SettlementMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSSettlementMarker_SettlementMarkerStr);
    }
    return SettlementMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSSettlementMarker

// @f4 0x140a39e00  game/interface/hud/HUDMarkerData.cpp:66
namespace ns_nsHUDMarkerData_QCSSewerMarker {
extern int S32_HUDMarkerData;
extern unsigned char SewerMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSSewerMarker_SewerMarkerStr();

void* nsHUDMarkerData_QCSSewerMarker()
{
    if ((S32_HUDMarkerData & 1) == 0)
    {
        S32_HUDMarkerData = S32_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(SewerMarkerStr, "SewerMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSSewerMarker_SewerMarkerStr);
    }
    return SewerMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSSewerMarker

// @f4 0x140a39e60  game/interface/hud/HUDMarkerData.cpp:67
namespace ns_nsHUDMarkerData_QCSVaultMarker {
extern int S33_HUDMarkerData;
extern unsigned char VaultMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSVaultMarker_VaultMarkerStr();

void* nsHUDMarkerData_QCSVaultMarker()
{
    if ((S33_HUDMarkerData & 1) == 0)
    {
        S33_HUDMarkerData = S33_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(VaultMarkerStr, "VaultMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSVaultMarker_VaultMarkerStr);
    }
    return VaultMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSVaultMarker

// @f4 0x140a39ec0  game/interface/hud/HUDMarkerData.cpp:68
namespace ns_nsHUDMarkerData_QCSAirfieldMarker {
extern int S34_HUDMarkerData;
extern unsigned char AirfieldMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSAirfieldMarker_AirfieldMarkerStr();

void* nsHUDMarkerData_QCSAirfieldMarker()
{
    if ((S34_HUDMarkerData & 1) == 0)
    {
        S34_HUDMarkerData = S34_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(AirfieldMarkerStr, "AirfieldMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSAirfieldMarker_AirfieldMarkerStr);
    }
    return AirfieldMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSAirfieldMarker

// @f4 0x140a39f20  game/interface/hud/HUDMarkerData.cpp:69
namespace ns_nsHUDMarkerData_QCSBunkerHillMarker {
struct BSFixedStringCS { uint8_t unknown0[8]; };
extern int S35_HUDMarkerData;
extern BSFixedStringCS BunkerHillMarkerStr;
extern void* atexit_nsHUDMarkerData_QCSBunkerHillMarker_BunkerHillMarkerStr;
void BSFixedStringCS_ctor_char(BSFixedStringCS* obj, const char* name);
void atexit_atonexit(void* reg);
// Returns the singleton, constructing it on first use.
BSFixedStringCS* nsHUDMarkerData_QCSBunkerHillMarker()
{
    if (!(S35_HUDMarkerData & 1)) {
        S35_HUDMarkerData |= 1;
        BSFixedStringCS_ctor_char(&BunkerHillMarkerStr, "BunkerHillMarker");
        atexit_atonexit(&atexit_nsHUDMarkerData_QCSBunkerHillMarker_BunkerHillMarkerStr);
    }
    return &BunkerHillMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSBunkerHillMarker

// @f4 0x140a39f80  game/interface/hud/HUDMarkerData.cpp:70
namespace ns_nsHUDMarkerData_QCSCamperMarker {
extern int S36_HUDMarkerData;
extern unsigned char CamperMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSCamperMarker_CamperMarkerStr();

void* nsHUDMarkerData_QCSCamperMarker()
{
    if ((S36_HUDMarkerData & 1) == 0)
    {
        S36_HUDMarkerData = S36_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(CamperMarkerStr, "CamperMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSCamperMarker_CamperMarkerStr);
    }
    return CamperMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSCamperMarker

// @f4 0x140a39fe0  game/interface/hud/HUDMarkerData.cpp:71
namespace ns_nsHUDMarkerData_QCSCarMarker {
extern int S37_HUDMarkerData;
extern unsigned char CarMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSCarMarker_CarMarkerStr();

void* nsHUDMarkerData_QCSCarMarker()
{
    if ((S37_HUDMarkerData & 1) == 0)
    {
        S37_HUDMarkerData = S37_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(CarMarkerStr, "CarMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSCarMarker_CarMarkerStr);
    }
    return CarMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSCarMarker

// @f4 0x140a3a040  game/interface/hud/HUDMarkerData.cpp:72
namespace ns_nsHUDMarkerData_QCSChurchMarker {
extern int S38_HUDMarkerData;
extern unsigned char ChurchMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSChurchMarker_ChurchMarkerStr();

void* nsHUDMarkerData_QCSChurchMarker()
{
    if ((S38_HUDMarkerData & 1) == 0)
    {
        S38_HUDMarkerData = S38_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(ChurchMarkerStr, "ChurchMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSChurchMarker_ChurchMarkerStr);
    }
    return ChurchMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSChurchMarker

// @f4 0x140a3a0a0  game/interface/hud/HUDMarkerData.cpp:73
namespace ns_nsHUDMarkerData_QCSCountryClubMarker {
extern int S39_HUDMarkerData;
extern unsigned char CountryClubMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSCountryClubMarker_CountryClubMarkerStr();

void* nsHUDMarkerData_QCSCountryClubMarker()
{
    if ((S39_HUDMarkerData & 1) == 0)
    {
        S39_HUDMarkerData = S39_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(CountryClubMarkerStr, "CountryClubMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSCountryClubMarker_CountryClubMarkerStr);
    }
    return CountryClubMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSCountryClubMarker

// @f4 0x140a3a100  game/interface/hud/HUDMarkerData.cpp:74
namespace ns_nsHUDMarkerData_QCSCustomHouseMarker {
extern int S40_HUDMarkerData;
extern unsigned char CustomHouseMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSCustomHouseMarker_CustomHouseMarkerStr();

void* nsHUDMarkerData_QCSCustomHouseMarker()
{
    if ((S40_HUDMarkerData & 1) == 0)
    {
        S40_HUDMarkerData = S40_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(CustomHouseMarkerStr, "CustomHouseMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSCustomHouseMarker_CustomHouseMarkerStr);
    }
    return CustomHouseMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSCustomHouseMarker

// @f4 0x140a3a160  game/interface/hud/HUDMarkerData.cpp:75
namespace ns_nsHUDMarkerData_QCSDriveInMarker {
extern int S41_HUDMarkerData;
extern unsigned char DriveInMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSDriveInMarker_DriveInMarkerStr();

void* nsHUDMarkerData_QCSDriveInMarker()
{
    if ((S41_HUDMarkerData & 1) == 0)
    {
        S41_HUDMarkerData = S41_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(DriveInMarkerStr, "DriveInMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSDriveInMarker_DriveInMarkerStr);
    }
    return DriveInMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSDriveInMarker

// @f4 0x140a3a1c0  game/interface/hud/HUDMarkerData.cpp:76
namespace ns_nsHUDMarkerData_QCSElevatedHighwayMarker {
extern int S42_HUDMarkerData;
extern unsigned char ElevatedHighwayMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSElevatedHighwayMarker_ElevatedHighwayMarkerStr();

void* nsHUDMarkerData_QCSElevatedHighwayMarker()
{
    if ((S42_HUDMarkerData & 1) == 0)
    {
        S42_HUDMarkerData = S42_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(ElevatedHighwayMarkerStr, "ElevatedHighwayMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSElevatedHighwayMarker_ElevatedHighwayMarkerStr);
    }
    return ElevatedHighwayMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSElevatedHighwayMarker

// @f4 0x140a3a220  game/interface/hud/HUDMarkerData.cpp:77
namespace ns_nsHUDMarkerData_QCSFaneuilHallMarker {
extern int S43_HUDMarkerData;
extern unsigned char FaneuilHallMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSFaneuilHallMarker_FaneuilHallMarkerStr();

void* nsHUDMarkerData_QCSFaneuilHallMarker()
{
    if ((S43_HUDMarkerData & 1) == 0)
    {
        S43_HUDMarkerData = S43_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(FaneuilHallMarkerStr, "FaneuilHallMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSFaneuilHallMarker_FaneuilHallMarkerStr);
    }
    return FaneuilHallMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSFaneuilHallMarker

// @f4 0x140a3a280  game/interface/hud/HUDMarkerData.cpp:78
namespace ns_nsHUDMarkerData_QCSFarmMarker {
extern int S44_HUDMarkerData;
extern unsigned char FarmMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSFarmMarker_FarmMarkerStr();

void* nsHUDMarkerData_QCSFarmMarker()
{
    if ((S44_HUDMarkerData & 1) == 0)
    {
        S44_HUDMarkerData = S44_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(FarmMarkerStr, "FarmMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSFarmMarker_FarmMarkerStr);
    }
    return FarmMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSFarmMarker

// @f4 0x140a3a2e0  game/interface/hud/HUDMarkerData.cpp:79
namespace ns_nsHUDMarkerData_QCSFillingStationMarker {
extern int S45_HUDMarkerData;
extern unsigned char FillingStationMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSFillingStationMarker_FillingStationMarkerStr();

void* nsHUDMarkerData_QCSFillingStationMarker()
{
    if ((S45_HUDMarkerData & 1) == 0)
    {
        S45_HUDMarkerData = S45_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(FillingStationMarkerStr, "FillingStationMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSFillingStationMarker_FillingStationMarkerStr);
    }
    return FillingStationMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSFillingStationMarker

// @f4 0x140a3a340  game/interface/hud/HUDMarkerData.cpp:80
namespace ns_nsHUDMarkerData_QCSForestedMarker {
extern int S46_HUDMarkerData;
extern unsigned char ForestedMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSForestedMarker_ForestedMarkerStr();

void* nsHUDMarkerData_QCSForestedMarker()
{
    if ((S46_HUDMarkerData & 1) == 0)
    {
        S46_HUDMarkerData = S46_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(ForestedMarkerStr, "ForestedMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSForestedMarker_ForestedMarkerStr);
    }
    return ForestedMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSForestedMarker

// @f4 0x140a3a3a0  game/interface/hud/HUDMarkerData.cpp:81
namespace ns_nsHUDMarkerData_QCSGoodneighborMarker {
extern int S47_HUDMarkerData;
extern unsigned char GoodneighborMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSGoodneighborMarker_GoodneighborMarkerStr();

void* nsHUDMarkerData_QCSGoodneighborMarker()
{
    if ((S47_HUDMarkerData & 1) == 0)
    {
        S47_HUDMarkerData = S47_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(GoodneighborMarkerStr, "GoodneighborMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSGoodneighborMarker_GoodneighborMarkerStr);
    }
    return GoodneighborMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSGoodneighborMarker

// @f4 0x140a3a400  game/interface/hud/HUDMarkerData.cpp:82
namespace ns_nsHUDMarkerData_QCSGraveyardMarker {
class BSFixedString;

extern uint32_t S48_HUDMarkerData;
extern BSFixedString GraveyardMarkerStr;

BSFixedString* BSFixedStringCS_ctor_char(BSFixedString* self, const char* text);
int atexit_atonexit(void (*func)());
void atexit_nsHUDMarkerData_QCSGraveyardMarker_GraveyardMarkerStr();

// Returns the shared "GraveyardMarker" string, creating it on first use.
BSFixedString* nsHUDMarkerData_QCSGraveyardMarker()
{
    if (!(S48_HUDMarkerData & 1)) {
        S48_HUDMarkerData |= 1;
        BSFixedStringCS_ctor_char(&GraveyardMarkerStr, "GraveyardMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSGraveyardMarker_GraveyardMarkerStr);
    }
    return &GraveyardMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSGraveyardMarker

// @f4 0x140a3a460  game/interface/hud/HUDMarkerData.cpp:83
namespace ns_nsHUDMarkerData_QCSHospitalMarker {
extern int S49_HUDMarkerData;
extern unsigned char HospitalMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSHospitalMarker_HospitalMarkerStr();

void* nsHUDMarkerData_QCSHospitalMarker()
{
    if ((S49_HUDMarkerData & 1) == 0)
    {
        S49_HUDMarkerData = S49_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(HospitalMarkerStr, "HospitalMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSHospitalMarker_HospitalMarkerStr);
    }
    return HospitalMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSHospitalMarker

// @f4 0x140a3a4c0  game/interface/hud/HUDMarkerData.cpp:84
namespace ns_nsHUDMarkerData_QCSIndustrialDomeMarker {
extern int S50_HUDMarkerData;
extern unsigned char IndustrialDomeMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSIndustrialDomeMarker_IndustrialDomeMarkerStr();

void* nsHUDMarkerData_QCSIndustrialDomeMarker()
{
    if ((S50_HUDMarkerData & 1) == 0)
    {
        S50_HUDMarkerData = S50_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(IndustrialDomeMarkerStr, "IndustrialDomeMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSIndustrialDomeMarker_IndustrialDomeMarkerStr);
    }
    return IndustrialDomeMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSIndustrialDomeMarker

// @f4 0x140a3a520  game/interface/hud/HUDMarkerData.cpp:85
namespace ns_nsHUDMarkerData_QCSIndustrialStacksMarker {
extern int S51_HUDMarkerData;
extern unsigned char IndustrialStacksMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSIndustrialStacksMarker_IndustrialStacksMarkerStr();

void* nsHUDMarkerData_QCSIndustrialStacksMarker()
{
    if ((S51_HUDMarkerData & 1) == 0)
    {
        S51_HUDMarkerData = S51_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(IndustrialStacksMarkerStr, "IndustrialStacksMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSIndustrialStacksMarker_IndustrialStacksMarkerStr);
    }
    return IndustrialStacksMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSIndustrialStacksMarker

// @f4 0x140a3a580  game/interface/hud/HUDMarkerData.cpp:86
namespace ns_nsHUDMarkerData_QCSInstituteMarker {
extern int S52_HUDMarkerData;
extern unsigned char InstituteMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSInstituteMarker_InstituteMarkerStr();

void* nsHUDMarkerData_QCSInstituteMarker()
{
    if ((S52_HUDMarkerData & 1) == 0)
    {
        S52_HUDMarkerData = S52_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(InstituteMarkerStr, "InstituteMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSInstituteMarker_InstituteMarkerStr);
    }
    return InstituteMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSInstituteMarker

// @f4 0x140a3a5e0  game/interface/hud/HUDMarkerData.cpp:87
namespace ns_nsHUDMarkerData_QCSIrishPrideMarker {
extern int S53_HUDMarkerData;
extern unsigned char IrishPrideMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSIrishPrideMarker_IrishPrideMarkerStr();

void* nsHUDMarkerData_QCSIrishPrideMarker()
{
    if ((S53_HUDMarkerData & 1) == 0)
    {
        S53_HUDMarkerData = S53_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(IrishPrideMarkerStr, "IrishPrideMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSIrishPrideMarker_IrishPrideMarkerStr);
    }
    return IrishPrideMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSIrishPrideMarker

// @f4 0x140a3a640  game/interface/hud/HUDMarkerData.cpp:88
namespace ns_nsHUDMarkerData_QCSJunkyardMarker {
extern int S54_HUDMarkerData;
extern unsigned char JunkyardMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSJunkyardMarker_JunkyardMarkerStr();

void* nsHUDMarkerData_QCSJunkyardMarker()
{
    if ((S54_HUDMarkerData & 1) == 0)
    {
        S54_HUDMarkerData = S54_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(JunkyardMarkerStr, "JunkyardMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSJunkyardMarker_JunkyardMarkerStr);
    }
    return JunkyardMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSJunkyardMarker

// @f4 0x140a3a6a0  game/interface/hud/HUDMarkerData.cpp:89
namespace ns_nsHUDMarkerData_QCSObservatoryMarker {
extern int S55_HUDMarkerData;
extern unsigned char ObservatoryMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSObservatoryMarker_ObservatoryMarkerStr();

void* nsHUDMarkerData_QCSObservatoryMarker()
{
    if ((S55_HUDMarkerData & 1) == 0)
    {
        S55_HUDMarkerData = S55_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(ObservatoryMarkerStr, "ObservatoryMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSObservatoryMarker_ObservatoryMarkerStr);
    }
    return ObservatoryMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSObservatoryMarker

// @f4 0x140a3a700  game/interface/hud/HUDMarkerData.cpp:90
namespace ns_nsHUDMarkerData_QCSMechanistMarker {
extern int S56_HUDMarkerData;
extern unsigned char MechanistMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSMechanistMarker_MechanistMarkerStr();

void* nsHUDMarkerData_QCSMechanistMarker()
{
    if ((S56_HUDMarkerData & 1) == 0)
    {
        S56_HUDMarkerData = S56_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(MechanistMarkerStr, "MechanistMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSMechanistMarker_MechanistMarkerStr);
    }
    return MechanistMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSMechanistMarker

// @f4 0x140a3a760  game/interface/hud/HUDMarkerData.cpp:91
namespace ns_nsHUDMarkerData_QCSRaiderSettlementMarker {
extern int S57_HUDMarkerData;
extern unsigned char RaiderSettlementMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSRaiderSettlementMarker_RaiderSettlementMarkerStr();

void* nsHUDMarkerData_QCSRaiderSettlementMarker()
{
    if ((S57_HUDMarkerData & 1) == 0)
    {
        S57_HUDMarkerData = S57_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(RaiderSettlementMarkerStr, "RaiderSettlementMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSRaiderSettlementMarker_RaiderSettlementMarkerStr);
    }
    return RaiderSettlementMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSRaiderSettlementMarker

// @f4 0x140a3a7c0  game/interface/hud/HUDMarkerData.cpp:92
namespace ns_nsHUDMarkerData_QCSVassalSettlementMarker {
extern int S58_HUDMarkerData;
extern unsigned char VassalSettlementMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSVassalSettlementMarker_VassalSettlementMarkerStr();

void* nsHUDMarkerData_QCSVassalSettlementMarker()
{
    if ((S58_HUDMarkerData & 1) == 0)
    {
        S58_HUDMarkerData = S58_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(VassalSettlementMarkerStr, "VassalSettlementMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSVassalSettlementMarker_VassalSettlementMarkerStr);
    }
    return VassalSettlementMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSVassalSettlementMarker

// @f4 0x140a3a820  game/interface/hud/HUDMarkerData.cpp:93
namespace ns_nsHUDMarkerData_QCSPotentialVassalSettlementMarker {
extern int S59_HUDMarkerData;
extern unsigned char PotentialVassalSettlementMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSPotentialVassalSettlementMarker_PotentialVassalSettlementMarkerStr();

void* nsHUDMarkerData_QCSPotentialVassalSettlementMarker()
{
    if ((S59_HUDMarkerData & 1) == 0)
    {
        S59_HUDMarkerData = S59_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(PotentialVassalSettlementMarkerStr, "PotentialVassalSettlementMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSPotentialVassalSettlementMarker_PotentialVassalSettlementMarkerStr);
    }
    return PotentialVassalSettlementMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSPotentialVassalSettlementMarker

// @f4 0x140a3a880  game/interface/hud/HUDMarkerData.cpp:94
namespace ns_nsHUDMarkerData_QCSPierMarker {
extern int S60_HUDMarkerData;
extern unsigned char PierMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSPierMarker_PierMarkerStr();

void* nsHUDMarkerData_QCSPierMarker()
{
    if ((S60_HUDMarkerData & 1) == 0)
    {
        S60_HUDMarkerData = S60_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(PierMarkerStr, "PierMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSPierMarker_PierMarkerStr);
    }
    return PierMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSPierMarker

// @f4 0x140a3a8e0  game/interface/hud/HUDMarkerData.cpp:95
namespace ns_nsHUDMarkerData_QCSPondLakeMarker {
extern int S61_HUDMarkerData;
extern unsigned char PondLakeMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSPondLakeMarker_PondLakeMarkerStr();

void* nsHUDMarkerData_QCSPondLakeMarker()
{
    if ((S61_HUDMarkerData & 1) == 0)
    {
        S61_HUDMarkerData = S61_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(PondLakeMarkerStr, "PondLakeMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSPondLakeMarker_PondLakeMarkerStr);
    }
    return PondLakeMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSPondLakeMarker

// @f4 0x140a3a940  game/interface/hud/HUDMarkerData.cpp:96
namespace ns_nsHUDMarkerData_QCSQuarryMarker {
// src: string "QuarryMarker"
// Returns the marker object, constructing it on first use.

extern char QuarryMarkerStr[];
extern int32_t S62_HUDMarkerData;
extern char atexit_nsHUDMarkerData_QCSQuarryMarker_QuarryMarkerStr[];

void BSFixedStringCS_ctor_char(void* self, const char* name);
void atexit_atonexit(void* dtor);

void* GetQuarryMarker(void) {
    int32_t guard = S62_HUDMarkerData;
    if ((guard & 1) == 0) {
        guard |= 1;
        S62_HUDMarkerData = guard;
        BSFixedStringCS_ctor_char(QuarryMarkerStr, "QuarryMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSQuarryMarker_QuarryMarkerStr);
    }
    return QuarryMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSQuarryMarker

// @f4 0x140a3a9a0  game/interface/hud/HUDMarkerData.cpp:97
namespace ns_nsHUDMarkerData_QCSRadioactiveAreaMarker {
extern int S63_HUDMarkerData;
extern unsigned char RadioactiveAreaMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSRadioactiveAreaMarker_RadioactiveAreaMarkerStr();

void* nsHUDMarkerData_QCSRadioactiveAreaMarker()
{
    if ((S63_HUDMarkerData & 1) == 0)
    {
        S63_HUDMarkerData = S63_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(RadioactiveAreaMarkerStr, "RadioactiveAreaMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSRadioactiveAreaMarker_RadioactiveAreaMarkerStr);
    }
    return RadioactiveAreaMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSRadioactiveAreaMarker

// @f4 0x140a3aa00  game/interface/hud/HUDMarkerData.cpp:98
namespace ns_nsHUDMarkerData_QCSRadioTowerMarker {
extern int S64_HUDMarkerData;
extern unsigned char RadioTowerMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSRadioTowerMarker_RadioTowerMarkerStr();

void* nsHUDMarkerData_QCSRadioTowerMarker()
{
    if ((S64_HUDMarkerData & 1) == 0)
    {
        S64_HUDMarkerData = S64_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(RadioTowerMarkerStr, "RadioTowerMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSRadioTowerMarker_RadioTowerMarkerStr);
    }
    return RadioTowerMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSRadioTowerMarker

// @f4 0x140a3aa60  game/interface/hud/HUDMarkerData.cpp:99
namespace ns_nsHUDMarkerData_QCSSalemMarker {
extern int S65_HUDMarkerData;
extern unsigned char SalemMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSSalemMarker_SalemMarkerStr();

void* nsHUDMarkerData_QCSSalemMarker()
{
    if ((S65_HUDMarkerData & 1) == 0)
    {
        S65_HUDMarkerData = S65_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(SalemMarkerStr, "SalemMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSSalemMarker_SalemMarkerStr);
    }
    return SalemMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSSalemMarker

// @f4 0x140a3aac0  game/interface/hud/HUDMarkerData.cpp:100
namespace ns_nsHUDMarkerData_QCSSchoolMarker {
extern int S66_HUDMarkerData;
extern unsigned char SchoolMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSSchoolMarker_SchoolMarkerStr();

void* nsHUDMarkerData_QCSSchoolMarker()
{
    if ((S66_HUDMarkerData & 1) == 0)
    {
        S66_HUDMarkerData = S66_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(SchoolMarkerStr, "SchoolMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSSchoolMarker_SchoolMarkerStr);
    }
    return SchoolMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSSchoolMarker

// @f4 0x140a3ab20  game/interface/hud/HUDMarkerData.cpp:101
namespace ns_nsHUDMarkerData_QCSShipwreckMarker {
extern int S67_HUDMarkerData;
extern unsigned char ShipwreckMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSShipwreckMarker_ShipwreckMarkerStr();

void* nsHUDMarkerData_QCSShipwreckMarker()
{
    if ((S67_HUDMarkerData & 1) == 0)
    {
        S67_HUDMarkerData = S67_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(ShipwreckMarkerStr, "ShipwreckMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSShipwreckMarker_ShipwreckMarkerStr);
    }
    return ShipwreckMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSShipwreckMarker

// @f4 0x140a3ab80  game/interface/hud/HUDMarkerData.cpp:102
namespace ns_nsHUDMarkerData_QCSSubmarineMarker {
extern int S68_HUDMarkerData;
extern unsigned char SubmarineMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSSubmarineMarker_SubmarineMarkerStr();

void* nsHUDMarkerData_QCSSubmarineMarker()
{
    if ((S68_HUDMarkerData & 1) == 0)
    {
        S68_HUDMarkerData = S68_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(SubmarineMarkerStr, "SubmarineMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSSubmarineMarker_SubmarineMarkerStr);
    }
    return SubmarineMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSSubmarineMarker

// @f4 0x140a3abe0  game/interface/hud/HUDMarkerData.cpp:103
namespace ns_nsHUDMarkerData_QCSSwanPondMarker {
struct BSFixedStringCS {
    const char* pData;
};

BSFixedStringCS* BSFixedStringCS_ctor_char(BSFixedStringCS* string, const char* text);
int atexit_atonexit(void (*handler)());
void atexit_nsHUDMarkerData_QCSSwanPondMarker_SwanPondMarkerStr();

extern BSFixedStringCS SwanPondMarkerStr;
extern uint32_t S69_HUDMarkerData;

// Returns the shared "SwanPondMarker" string, creating it and registering its exit-time destructor on first use.
BSFixedStringCS* nsHUDMarkerData_QCSSwanPondMarker()
{
    if (!(S69_HUDMarkerData & 1)) {
        S69_HUDMarkerData |= 1;
        BSFixedStringCS_ctor_char(&SwanPondMarkerStr, "SwanPondMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSSwanPondMarker_SwanPondMarkerStr);
    }
    return &SwanPondMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSSwanPondMarker

// @f4 0x140a3ac40  game/interface/hud/HUDMarkerData.cpp:104
namespace ns_nsHUDMarkerData_QCSSynthHeadMarker {
extern int S70_HUDMarkerData;
extern unsigned char SynthHeadMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSSynthHeadMarker_SynthHeadMarkerStr();

void* nsHUDMarkerData_QCSSynthHeadMarker()
{
    if ((S70_HUDMarkerData & 1) == 0)
    {
        S70_HUDMarkerData = S70_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(SynthHeadMarkerStr, "SynthHeadMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSSynthHeadMarker_SynthHeadMarkerStr);
    }
    return SynthHeadMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSSynthHeadMarker

// @f4 0x140a3aca0  game/interface/hud/HUDMarkerData.cpp:105
namespace ns_nsHUDMarkerData_QCSTownMarker {
extern int S71_HUDMarkerData;
extern unsigned char TownMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSTownMarker_TownMarkerStr();

void* nsHUDMarkerData_QCSTownMarker()
{
    if ((S71_HUDMarkerData & 1) == 0)
    {
        S71_HUDMarkerData = S71_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(TownMarkerStr, "TownMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSTownMarker_TownMarkerStr);
    }
    return TownMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSTownMarker

// @f4 0x140a3ad00  game/interface/hud/HUDMarkerData.cpp:106
namespace ns_nsHUDMarkerData_QCSBoSMarker {
extern int S72_HUDMarkerData;
extern unsigned char BoSMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSBoSMarker_BoSMarkerStr();

void* nsHUDMarkerData_QCSBoSMarker()
{
    if ((S72_HUDMarkerData & 1) == 0)
    {
        S72_HUDMarkerData = S72_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(BoSMarkerStr, "BoSMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSBoSMarker_BoSMarkerStr);
    }
    return BoSMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSBoSMarker

// @f4 0x140a3ad60  game/interface/hud/HUDMarkerData.cpp:107
namespace ns_nsHUDMarkerData_QCSBrownstoneMarker {
extern int S73_HUDMarkerData;
extern unsigned char BrownstoneMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSBrownstoneMarker_BrownstoneMarkerStr();

void* nsHUDMarkerData_QCSBrownstoneMarker()
{
    if ((S73_HUDMarkerData & 1) == 0)
    {
        S73_HUDMarkerData = S73_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(BrownstoneMarkerStr, "BrownstoneMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSBrownstoneMarker_BrownstoneMarkerStr);
    }
    return BrownstoneMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSBrownstoneMarker

// @f4 0x140a3adc0  game/interface/hud/HUDMarkerData.cpp:108
extern int S74_HUDMarkerData;
extern unsigned char BunkerMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSBunkerMarker_BunkerMarkerStr();

void* nsHUDMarkerData_QCSBunkerMarker()
{
    if ((S74_HUDMarkerData & 1) == 0)
    {
        S74_HUDMarkerData = S74_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(BunkerMarkerStr, "BunkerMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSBunkerMarker_BunkerMarkerStr);
    }
    return BunkerMarkerStr;
}

// @f4 0x140a3ae20  game/interface/hud/HUDMarkerData.cpp:109
namespace ns_nsHUDMarkerData_QCSCastleMarker {
extern int S75_HUDMarkerData;
extern unsigned char CastleMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSCastleMarker_CastleMarkerStr();

void* nsHUDMarkerData_QCSCastleMarker()
{
    if ((S75_HUDMarkerData & 1) == 0)
    {
        S75_HUDMarkerData = S75_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(CastleMarkerStr, "CastleMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSCastleMarker_CastleMarkerStr);
    }
    return CastleMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSCastleMarker

// @f4 0x140a3ae80  game/interface/hud/HUDMarkerData.cpp:110
namespace ns_nsHUDMarkerData_QCSSkyscraperMarker {
extern int S76_HUDMarkerData;
extern unsigned char SkyscraperMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSSkyscraperMarker_SkyscraperMarkerStr();

void* nsHUDMarkerData_QCSSkyscraperMarker()
{
    if ((S76_HUDMarkerData & 1) == 0)
    {
        S76_HUDMarkerData = S76_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(SkyscraperMarkerStr, "SkyscraperMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSSkyscraperMarker_SkyscraperMarkerStr);
    }
    return SkyscraperMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSSkyscraperMarker

// @f4 0x140a3aee0  game/interface/hud/HUDMarkerData.cpp:111
namespace ns_nsHUDMarkerData_QCSLibertaliaMarker {
extern int S77_HUDMarkerData;
extern unsigned char LibertaliaMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSLibertaliaMarker_LibertaliaMarkerStr();

void* nsHUDMarkerData_QCSLibertaliaMarker()
{
    if ((S77_HUDMarkerData & 1) == 0)
    {
        S77_HUDMarkerData = S77_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(LibertaliaMarkerStr, "LibertaliaMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSLibertaliaMarker_LibertaliaMarkerStr);
    }
    return LibertaliaMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSLibertaliaMarker

// @f4 0x140a3af40  game/interface/hud/HUDMarkerData.cpp:112
namespace ns_nsHUDMarkerData_QCSLowRiseMarker {
extern uint32_t S78_HUDMarkerData;
extern FixedString LowRiseMarkerStr;

void BSFixedStringCS_ctor_char(FixedString* string, const char* text);
int atexit_atonexit(void (*function)());
void atexit_nsHUDMarkerData_QCSLowRiseMarker_LowRiseMarkerStr();

// The marker name, built on first use and released at exit.
const FixedString* nsHUDMarkerData_QCSLowRiseMarker()
{
    if (!(S78_HUDMarkerData & 1))
    {
        S78_HUDMarkerData |= 1;
        BSFixedStringCS_ctor_char(&LowRiseMarkerStr, "LowRiseMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSLowRiseMarker_LowRiseMarkerStr);
    }
    return &LowRiseMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSLowRiseMarker

// @f4 0x140a3b000  game/interface/hud/HUDMarkerData.cpp:114
namespace ns_nsHUDMarkerData_QCSPoliceStationMarker {
extern int S80_HUDMarkerData;
extern unsigned char PoliceStationMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSPoliceStationMarker_PoliceStationMarkerStr();

void* nsHUDMarkerData_QCSPoliceStationMarker()
{
    if ((S80_HUDMarkerData & 1) == 0)
    {
        S80_HUDMarkerData = S80_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(PoliceStationMarkerStr, "PoliceStationMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSPoliceStationMarker_PoliceStationMarkerStr);
    }
    return PoliceStationMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSPoliceStationMarker

// @f4 0x140a3b060  game/interface/hud/HUDMarkerData.cpp:115
namespace ns_nsHUDMarkerData_QCSPrydwenMarker {
extern int S81_HUDMarkerData;
extern unsigned char PrydwenMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSPrydwenMarker_PrydwenMarkerStr();

void* nsHUDMarkerData_QCSPrydwenMarker()
{
    if ((S81_HUDMarkerData & 1) == 0)
    {
        S81_HUDMarkerData = S81_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(PrydwenMarkerStr, "PrydwenMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSPrydwenMarker_PrydwenMarkerStr);
    }
    return PrydwenMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSPrydwenMarker

// @f4 0x140a3b0c0  game/interface/hud/HUDMarkerData.cpp:116
namespace ns_nsHUDMarkerData_QCSRailroadFactionMarker {
extern int S82_HUDMarkerData;
extern unsigned char RailroadFactionMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSRailroadFactionMarker_RailroadFactionMarkerStr();

void* nsHUDMarkerData_QCSRailroadFactionMarker()
{
    if ((S82_HUDMarkerData & 1) == 0)
    {
        S82_HUDMarkerData = S82_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(RailroadFactionMarkerStr, "RailroadFactionMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSRailroadFactionMarker_RailroadFactionMarkerStr);
    }
    return RailroadFactionMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSRailroadFactionMarker

// @f4 0x140a3b120  game/interface/hud/HUDMarkerData.cpp:117
namespace ns_nsHUDMarkerData_QCSRailroadMarker {
extern int S83_HUDMarkerData;
extern unsigned char RailroadMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSRailroadMarker_RailroadMarkerStr();

void* nsHUDMarkerData_QCSRailroadMarker()
{
    if ((S83_HUDMarkerData & 1) == 0)
    {
        S83_HUDMarkerData = S83_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(RailroadMarkerStr, "RailroadMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSRailroadMarker_RailroadMarkerStr);
    }
    return RailroadMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSRailroadMarker

// @f4 0x140a3b180  game/interface/hud/HUDMarkerData.cpp:118
namespace ns_nsHUDMarkerData_QCSSatelliteMarker {
extern int S84_HUDMarkerData;
extern unsigned char SatelliteMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSSatelliteMarker_SatelliteMarkerStr();

void* nsHUDMarkerData_QCSSatelliteMarker()
{
    if ((S84_HUDMarkerData & 1) == 0)
    {
        S84_HUDMarkerData = S84_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(SatelliteMarkerStr, "SatelliteMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSSatelliteMarker_SatelliteMarkerStr);
    }
    return SatelliteMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSSatelliteMarker

// @f4 0x140a3b1e0  game/interface/hud/HUDMarkerData.cpp:119
namespace ns_nsHUDMarkerData_QCSSentinelMarker {
extern int S85_HUDMarkerData;
extern unsigned char SentinelMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSSentinelMarker_SentinelMarkerStr();

void* nsHUDMarkerData_QCSSentinelMarker()
{
    if ((S85_HUDMarkerData & 1) == 0)
    {
        S85_HUDMarkerData = S85_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(SentinelMarkerStr, "SentinelMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSSentinelMarker_SentinelMarkerStr);
    }
    return SentinelMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSSentinelMarker

// @f4 0x140a3b240  game/interface/hud/HUDMarkerData.cpp:120
namespace ns_nsHUDMarkerData_QCSUSSConstitutionMarker {
extern int S86_HUDMarkerData;
extern unsigned char USSConstitutionMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSUSSConstitutionMarker_USSConstitutionMarkerStr();

void* nsHUDMarkerData_QCSUSSConstitutionMarker()
{
    if ((S86_HUDMarkerData & 1) == 0)
    {
        S86_HUDMarkerData = S86_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(USSConstitutionMarkerStr, "USSConstitutionMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSUSSConstitutionMarker_USSConstitutionMarkerStr);
    }
    return USSConstitutionMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSUSSConstitutionMarker

// @f4 0x140a3b2a0  game/interface/hud/HUDMarkerData.cpp:121
namespace ns_nsHUDMarkerData_QCSDoorMarker {
extern int S87_HUDMarkerData;
extern unsigned char DoorMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSDoorMarker_DoorMarkerStr();

void* nsHUDMarkerData_QCSDoorMarker()
{
    if ((S87_HUDMarkerData & 1) == 0)
    {
        S87_HUDMarkerData = S87_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(DoorMarkerStr, "DoorMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSDoorMarker_DoorMarkerStr);
    }
    return DoorMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSDoorMarker

// @f4 0x140a3b300  game/interface/hud/HUDMarkerData.cpp:122
namespace ns_nsHUDMarkerData_QCSQuestMarker {
extern int S88_HUDMarkerData;
extern unsigned char QuestMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSQuestMarker_QuestMarkerStr();

void* nsHUDMarkerData_QCSQuestMarker()
{
    if ((S88_HUDMarkerData & 1) == 0)
    {
        S88_HUDMarkerData = S88_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(QuestMarkerStr, "QuestMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSQuestMarker_QuestMarkerStr);
    }
    return QuestMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSQuestMarker

// @f4 0x140a3b360  game/interface/hud/HUDMarkerData.cpp:123
namespace ns_nsHUDMarkerData_QCSPlayerSetMarker {
extern int S89_HUDMarkerData;
extern unsigned char PlayerSetMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSPlayerSetMarker_PlayerSetMarkerStr();

void* nsHUDMarkerData_QCSPlayerSetMarker()
{
    if ((S89_HUDMarkerData & 1) == 0)
    {
        S89_HUDMarkerData = S89_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(PlayerSetMarkerStr, "PlayerSetMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSPlayerSetMarker_PlayerSetMarkerStr);
    }
    return PlayerSetMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSPlayerSetMarker

// @f4 0x140a3b3c0  game/interface/hud/HUDMarkerData.cpp:124
namespace ns_nsHUDMarkerData_QCSPlayerLocMarker {
extern int S90_HUDMarkerData;
extern unsigned char PlayerLocMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSPlayerLocMarker_PlayerLocMarkerStr();

void* nsHUDMarkerData_QCSPlayerLocMarker()
{
    if ((S90_HUDMarkerData & 1) == 0)
    {
        S90_HUDMarkerData = S90_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(PlayerLocMarkerStr, "PlayerLocMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSPlayerLocMarker_PlayerLocMarkerStr);
    }
    return PlayerLocMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSPlayerLocMarker

// @f4 0x140a3b420  game/interface/hud/HUDMarkerData.cpp:125
namespace ns_nsHUDMarkerData_QCSPowerArmorLocMarker {
extern int S91_HUDMarkerData;
extern unsigned char PowerArmorLocMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSPowerArmorLocMarker_PowerArmorLocMarkerStr();

void* nsHUDMarkerData_QCSPowerArmorLocMarker()
{
    if ((S91_HUDMarkerData & 1) == 0)
    {
        S91_HUDMarkerData = S91_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(PowerArmorLocMarkerStr, "PowerArmorLocMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSPowerArmorLocMarker_PowerArmorLocMarkerStr);
    }
    return PowerArmorLocMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSPowerArmorLocMarker

// @f4 0x140a3b480  game/interface/hud/HUDMarkerData.cpp:126
namespace ns_nsHUDMarkerData_QCSDogmeatMarker {
extern int S92_HUDMarkerData;
extern unsigned char DogmeatMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSDogmeatMarker_DogmeatMarkerStr();

void* nsHUDMarkerData_QCSDogmeatMarker()
{
    if ((S92_HUDMarkerData & 1) == 0)
    {
        S92_HUDMarkerData = S92_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(DogmeatMarkerStr, "DogmeatMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSDogmeatMarker_DogmeatMarkerStr);
    }
    return DogmeatMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSDogmeatMarker

// @f4 0x140a3b4e0  game/interface/hud/HUDMarkerData.cpp:127
namespace ns_nsHUDMarkerData_QCSTeammateMarker {
extern uint32_t S93_HUDMarkerData;
extern FixedString TeammateMarkerStr;

void BSFixedStringCS_ctor_char(FixedString* string, const char* text);
int atexit_atonexit(void (*function)());
void atexit_nsHUDMarkerData_QCSTeammateMarker_TeammateMarkerStr();

// The "TeammateMarker" name, built on first use and released at exit.
const FixedString* nsHUDMarkerData_QCSTeammateMarker()
{
    if (!(S93_HUDMarkerData & 1))
    {
        S93_HUDMarkerData |= 1;
        BSFixedStringCS_ctor_char(&TeammateMarkerStr, "TeammateMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSTeammateMarker_TeammateMarkerStr);
    }
    return &TeammateMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSTeammateMarker

// @f4 0x140a3b540  game/interface/hud/HUDMarkerData.cpp:128
namespace ns_nsHUDMarkerData_QCSBottlingPlantMarker {
extern int S94;
extern unsigned char BottlingPlantMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSBottlingPlantMarker_BottlingPlantMarkerStr();

void* nsHUDMarkerData_QCSBottlingPlantMarker()
{
    if ((S94 & 1) == 0)
    {
        S94 = S94 | 1;
        BSFixedStringCS_ctor_char(BottlingPlantMarkerStr, "BottlingPlantMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSBottlingPlantMarker_BottlingPlantMarkerStr);
    }
    return BottlingPlantMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSBottlingPlantMarker

// @f4 0x140a3b5a0  game/interface/hud/HUDMarkerData.cpp:129
namespace ns_nsHUDMarkerData_QCSGalacticMarker {
extern int S95;
extern unsigned char GalacticMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSGalacticMarker_GalacticMarkerStr();

void* nsHUDMarkerData_QCSGalacticMarker()
{
    if ((S95 & 1) == 0)
    {
        S95 = S95 | 1;
        BSFixedStringCS_ctor_char(GalacticMarkerStr, "GalacticMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSGalacticMarker_GalacticMarkerStr);
    }
    return GalacticMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSGalacticMarker

// @f4 0x140a3b600  game/interface/hud/HUDMarkerData.cpp:130
namespace ns_nsHUDMarkerData_QCSHubMarker {
extern int S96;
extern unsigned char HubMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSHubMarker_HubMarkerStr();

void* nsHUDMarkerData_QCSHubMarker()
{
    if ((S96 & 1) == 0)
    {
        S96 = S96 | 1;
        BSFixedStringCS_ctor_char(HubMarkerStr, "HubMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSHubMarker_HubMarkerStr);
    }
    return HubMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSHubMarker

// @f4 0x140a3b660  game/interface/hud/HUDMarkerData.cpp:131
namespace ns_nsHUDMarkerData_QCSKiddieKingdomeMarker {
extern const char str_KiddieKingdomeMarker[];  // "KiddieKingdomeMarker"
extern unsigned char KiddieKingdomeMarkerStr[];  // the static KiddieKingdomeMarkerStr
extern unsigned S97;         // its one-time-initialization guard

void BSFixedStringCS_ctor_char(__int64, __int64);  // BSFixedStringCS::BSFixedStringCS(const char*)  // src: PDB 1.10.155
void atexit_atonexit(__int64);           // register an atexit callback
void atexit_nsHUDMarkerData_QCSKiddieKingdomeMarker_KiddieKingdomeMarkerStr();                  // dynamic atexit destructor for KiddieKingdomeMarkerStr  // src: PDB 1.10.155

// nsHUDMarkerData::QCSKiddieKingdomeMarker  // src: PDB 1.10.155
const unsigned char* nsHUDMarkerData_QCSKiddieKingdomeMarker()
{
	if ((S97 & 1) == 0)
	{
		S97 |= 1;
		BSFixedStringCS_ctor_char((__int64)KiddieKingdomeMarkerStr, (__int64)str_KiddieKingdomeMarker);
		atexit_atonexit((__int64)&atexit_nsHUDMarkerData_QCSKiddieKingdomeMarker_KiddieKingdomeMarkerStr);
	}
	return KiddieKingdomeMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSKiddieKingdomeMarker

// @f4 0x140a3b6c0  game/interface/hud/HUDMarkerData.cpp:132
namespace ns_nsHUDMarkerData_QCSMonorailMarker {
struct MonorailMarkerName {
    const char* text;
};

extern MonorailMarkerName MonorailMarkerStr;
extern uint32_t S98;

void BSFixedStringCS_ctor_char(MonorailMarkerName* name, const char* text);
void atexit_nsHUDMarkerData_QCSMonorailMarker_MonorailMarkerStr();
int atexit_atonexit(void (*callback)());

// src: string "MonorailMarker" used to initialize the cached marker name.
const MonorailMarkerName& GetMonorailMarkerName()
{
    const uint32_t flags = S98;
    MonorailMarkerName* name = &MonorailMarkerStr;
    if ((flags & 1) == 0) {
        S98 = flags | 1;
        BSFixedStringCS_ctor_char(name, "MonorailMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSMonorailMarker_MonorailMarkerStr);
    }
    return *name;
}
}   // namespace ns_nsHUDMarkerData_QCSMonorailMarker

// @f4 0x140a3b720  game/interface/hud/HUDMarkerData.cpp:133
namespace ns_nsHUDMarkerData_QCSRidesMarker {
extern int S99;
extern unsigned char RidesMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSRidesMarker_RidesMarkerStr();

void* nsHUDMarkerData_QCSRidesMarker()
{
    if ((S99 & 1) == 0)
    {
        S99 = S99 | 1;
        BSFixedStringCS_ctor_char(RidesMarkerStr, "RidesMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSRidesMarker_RidesMarkerStr);
    }
    return RidesMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSRidesMarker

// @f4 0x140a3b780  game/interface/hud/HUDMarkerData.cpp:134
namespace ns_nsHUDMarkerData_QCSSafariMarker {
extern int S100_HUDMarkerData;
extern unsigned char SafariMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSSafariMarker_SafariMarkerStr();

void* nsHUDMarkerData_QCSSafariMarker()
{
    if ((S100_HUDMarkerData & 1) == 0)
    {
        S100_HUDMarkerData = S100_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(SafariMarkerStr, "SafariMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSSafariMarker_SafariMarkerStr);
    }
    return SafariMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSSafariMarker

// @f4 0x140a3b7e0  game/interface/hud/HUDMarkerData.cpp:135
namespace ns_nsHUDMarkerData_QCSWildWestMarker {
extern int S101_HUDMarkerData;
extern unsigned char WildWestMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSWildWestMarker_WildWestMarkerStr();

void* nsHUDMarkerData_QCSWildWestMarker()
{
    if ((S101_HUDMarkerData & 1) == 0)
    {
        S101_HUDMarkerData = S101_HUDMarkerData | 1;
        BSFixedStringCS_ctor_char(WildWestMarkerStr, "WildWestMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSWildWestMarker_WildWestMarkerStr);
    }
    return WildWestMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSWildWestMarker

// @f4 0x140a3b840  game/interface/hud/HUDMarkerData.cpp:136
namespace ns_nsHUDMarkerData_QCSPOIMarker {
extern int S102;
extern unsigned char POIMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSPOIMarker_POIMarkerStr();

void* nsHUDMarkerData_QCSPOIMarker()
{
    if ((S102 & 1) == 0)
    {
        S102 = S102 | 1;
        BSFixedStringCS_ctor_char(POIMarkerStr, "POIMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSPOIMarker_POIMarkerStr);
    }
    return POIMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSPOIMarker

// @f4 0x140a3b8a0  game/interface/hud/HUDMarkerData.cpp:137
namespace ns_nsHUDMarkerData_QCSDisciplesMarker {
extern uint32_t S103;
extern FixedString DisciplesMarkerStr;

void BSFixedStringCS_ctor_char(FixedString* string, const char* text);
int atexit_atonexit(void (*function)());
void atexit_nsHUDMarkerData_QCSDisciplesMarker_DisciplesMarkerStr();

// The marker name, built on first use and released at exit.
const FixedString* nsHUDMarkerData_QCSDisciplesMarker()
{
    if (!(S103 & 1))
    {
        S103 |= 1;
        BSFixedStringCS_ctor_char(&DisciplesMarkerStr, "DisciplesMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSDisciplesMarker_DisciplesMarkerStr);
    }
    return &DisciplesMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSDisciplesMarker

// @f4 0x140a3b900  game/interface/hud/HUDMarkerData.cpp:138
namespace ns_nsHUDMarkerData_QCSPackMarker {
extern int S104;
extern unsigned char PackMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSPackMarker_PackMarkerStr();

void* nsHUDMarkerData_QCSPackMarker()
{
    if ((S104 & 1) == 0)
    {
        S104 = S104 | 1;
        BSFixedStringCS_ctor_char(PackMarkerStr, "PackMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSPackMarker_PackMarkerStr);
    }
    return PackMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSPackMarker

// @f4 0x140a3b960  game/interface/hud/HUDMarkerData.cpp:139
namespace ns_nsHUDMarkerData_QCSOperatorsMarker {
extern int S105;
extern unsigned char OperatorsMarkerStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsHUDMarkerData_QCSOperatorsMarker_OperatorsMarkerStr();

void* nsHUDMarkerData_QCSOperatorsMarker()
{
    if ((S105 & 1) == 0)
    {
        S105 = S105 | 1;
        BSFixedStringCS_ctor_char(OperatorsMarkerStr, "OperatorsMarker");
        atexit_atonexit(atexit_nsHUDMarkerData_QCSOperatorsMarker_OperatorsMarkerStr);
    }
    return OperatorsMarkerStr;
}
}   // namespace ns_nsHUDMarkerData_QCSOperatorsMarker

// @f4 0x140a3b9d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDMarkerData_lambda_89de7597_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDMarkerData_lambda_89de7597_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HUDMarkerData_lambda_89de7597_operator_call

// @f4 0x140a3ba50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDMarkerData_lambda_696d31bf_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDMarkerData_lambda_696d31bf_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HUDMarkerData_lambda_696d31bf_operator_call

// @f4 0x140a3bae0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDMarkerData_lambda_a1da7e27_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDMarkerData_lambda_a1da7e27_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_HUDMarkerData_lambda_a1da7e27_operator_call

// @f4 0x140a3bb30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDMarkerData_lambda_a1da7e27_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDMarkerData_lambda_a1da7e27_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_HUDMarkerData_lambda_a1da7e27_helper_func_cdecl

// @f4 0x140a3bbb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDMarkerData_lambda_2b60c168_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HUDMarkerData_lambda_2b60c168_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDMarkerData_lambda_2b60c168_operator_call

// @f4 0x140a3bbd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDMarkerData_lambda_2b60c168_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDMarkerData_lambda_2b60c168_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDMarkerData_lambda_2b60c168_helper_func_cdecl

// @f4 0x142a7a630  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDMarkerData {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDMarkerData();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDMarkerData() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDMarkerData);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDMarkerData

// @f4 0x142a7a660  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HUDMarkerData()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a7a670  bscore/bstsingleton.h:138
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142a7a6c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMarkerData {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMarkerData;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMarkerData()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMarkerData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMarkerData

// @f4 0x142a7a6d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_HUDMarkerData {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_HUDMarkerData;

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_HUDMarkerData()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_HUDMarkerData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_HUDMarkerData

// @f4 0x142a7a6e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMarkerData {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMarkerData;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMarkerData()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMarkerData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMarkerData

// @f4 0x142a7a6f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_HUDMarkerData {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_HUDMarkerData;

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_HUDMarkerData()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_HUDMarkerData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_HUDMarkerData

// @f4 0x142a7a700  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDMarkerData {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDMarkerData;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDMarkerData()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDMarkerData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDMarkerData

// @f4 0x142a7a710  game/interface/hud/HUDMarkerData.cpp:143
extern int32_t iMapMarkerFullAlphaDistance_uValue_str;
extern float HUDMarkerData_fMarkerFullAlphaDistanceSqr;

// Stores the square of the setting at 0x143730340 as a float in 0x145a61484.
void init_HUDMarkerData_fMarkerFullAlphaDistanceSqr()
{
    HUDMarkerData_fMarkerFullAlphaDistanceSqr = static_cast<float>(iMapMarkerFullAlphaDistance_uValue_str * iMapMarkerFullAlphaDistance_uValue_str);
}

// @f4 0x142a7a730  game/interface/hud/HUDMarkerData.cpp:142
extern int32_t iMapMarkerFadeStartDistance_uValue_str;
extern float HUDMarkerData_fMarkerRevealDistSqr;

// Stores the square of the setting at 0x143730358 as a float in 0x145a61480.
void init_HUDMarkerData_fMarkerRevealDistSqr()
{
    HUDMarkerData_fMarkerRevealDistSqr = static_cast<float>(iMapMarkerFadeStartDistance_uValue_str * iMapMarkerFadeStartDistance_uValue_str);
}

// @f4 0x142a7a750  bscore/bscoremath.h:47
namespace ns_init_DEG_15_HUDMarkerData {
extern float DEG_1_HUDMarkerData;
extern float real_41700000;
extern float DEG_15_HUDMarkerData;

void init_DEG_15_HUDMarkerData()
{
	DEG_15_HUDMarkerData = real_41700000 * DEG_1_HUDMarkerData;
}
}   // namespace ns_init_DEG_15_HUDMarkerData

// @f4 0x142a7a770  bscore/bscoremath.h:44
namespace ns_init_DEG_1_HUDMarkerData {
extern float DEG_TO_RAD_HUDMarkerData;
extern float DEG_1_HUDMarkerData;

void init_DEG_1_HUDMarkerData()
{
    DEG_1_HUDMarkerData = DEG_TO_RAD_HUDMarkerData;
}
}   // namespace ns_init_DEG_1_HUDMarkerData

// @f4 0x142a7a790  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_HUDMarkerData[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HUDMarkerData()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HUDMarkerData, 0);
}

// @f4 0x142a7a7a0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDMarkerData {
extern float fHk2BSScaleSC_HUDMarkerData;
extern float fBS2HkScaleSC_HUDMarkerData;

float init_bhkConvert_fBS2HkScaleSC_HUDMarkerData()
{
    fBS2HkScaleSC_HUDMarkerData = 1.0f / fHk2BSScaleSC_HUDMarkerData;
    return 1.0f / fHk2BSScaleSC_HUDMarkerData;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDMarkerData

// @f4 0x142a7a830  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDMarkerData {
extern float DEG_15_HUDMarkerData;
extern float fMaxAngleToConsiderForwardC_HUDMarkerData;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDMarkerData()
{
    fMaxAngleToConsiderForwardC_HUDMarkerData = DEG_15_HUDMarkerData;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDMarkerData

// @f4 0x142a7a850  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_HUDMarkerData {
extern float DEG_1_HUDMarkerData;
extern float fSmallAngleS_HUDMarkerData;

void init_Movement_Constants_fSmallAngleS_HUDMarkerData()
{
    fSmallAngleS_HUDMarkerData = DEG_1_HUDMarkerData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_HUDMarkerData

// @f4 0x142a7a870  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDMarkerData {
extern float DEG_1_HUDMarkerData;
extern float fSmallAngleSpeedS_HUDMarkerData;

void init_Movement_Constants_fSmallAngleSpeedS_HUDMarkerData()
{
    fSmallAngleSpeedS_HUDMarkerData = DEG_1_HUDMarkerData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDMarkerData

// @f4 0x142a7a890  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDMarkerData {
extern float fBS2HkScaleSC_HUDMarkerData;
extern float vBS2HkScaleSC_HUDMarkerData;
extern float vBS2HkScaleSC_m128_f32_1_HUDMarkerData;
extern float vBS2HkScaleSC_m128_f32_2_HUDMarkerData;

void init_bhkConvert_vBS2HkScaleSC_HUDMarkerData()
{
	vBS2HkScaleSC_HUDMarkerData = fBS2HkScaleSC_HUDMarkerData;
	vBS2HkScaleSC_m128_f32_1_HUDMarkerData = fBS2HkScaleSC_HUDMarkerData;
	vBS2HkScaleSC_m128_f32_2_HUDMarkerData = fBS2HkScaleSC_HUDMarkerData;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDMarkerData

// @f4 0x142a7a8c0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_HUDMarkerData {
extern float fHk2BSScaleSC_HUDMarkerData;
extern float vHk2BSScaleSC_HUDMarkerData;
extern float vHk2BSScaleSC_m128_f32_1_HUDMarkerData;
extern float vHk2BSScaleSC_m128_f32_2_HUDMarkerData;

void init_bhkConvert_vHk2BSScaleSC_HUDMarkerData()
{
	vHk2BSScaleSC_HUDMarkerData = fHk2BSScaleSC_HUDMarkerData;
	vHk2BSScaleSC_m128_f32_1_HUDMarkerData = fHk2BSScaleSC_HUDMarkerData;
	vHk2BSScaleSC_m128_f32_2_HUDMarkerData = fHk2BSScaleSC_HUDMarkerData;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_HUDMarkerData

// @f4 0x142bc8da0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDMarkerData {
extern "C" {
extern uint8_t BSTSingletonSDMBase_pinstanceS_Pathing;
long _InterlockedExchangeAdd(long* p, long value);
}

struct Elem {
    void* obj;
    uint64_t pad;
};

// atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDMarkerData: release a batch of referenced objects.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDMarkerData()
{
    int i = 0x1fffff;
    Elem* p = (Elem*)&BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        void* obj = p->obj;
        if (obj) {
            long old = _InterlockedExchangeAdd((long*)((char*)obj + 8), -1);
            long now = old - 1;
            if ((now & 0x3ff) == 0) {
                void** vt = *(void***)obj;
                ((void(__fastcall*)(void*))vt[1])(obj);
            }
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDMarkerData

// @f4 0x142bc8e00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMarkerData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMarkerData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMarkerData

// @f4 0x142bc8e10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_HUDMarkerData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_HUDMarkerData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_HUDMarkerData

// @f4 0x142bc8e20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMarkerData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMarkerData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMarkerData

// @f4 0x142bc8e30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_HUDMarkerData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_HUDMarkerData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_HUDMarkerData

// @f4 0x142bc8e40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDMarkerData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDMarkerData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDMarkerData

// @f4 0x142bc8e50
namespace ns_atexit_nsHUDMarkerData_QCSAbovePlayer_AbovePlayerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AbovePlayerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSAbovePlayer_AbovePlayerStr() { BSFixedStringCS_dtor(&AbovePlayerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSAbovePlayer_AbovePlayerStr

// @f4 0x142bc8e60
namespace ns_atexit_nsHUDMarkerData_QCSAirfieldMarker_AirfieldMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AirfieldMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSAirfieldMarker_AirfieldMarkerStr() { BSFixedStringCS_dtor(&AirfieldMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSAirfieldMarker_AirfieldMarkerStr

// @f4 0x142bc8e70
namespace ns_atexit_nsHUDMarkerData_QCSBelowPlayer_BelowPlayerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BelowPlayerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSBelowPlayer_BelowPlayerStr() { BSFixedStringCS_dtor(&BelowPlayerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSBelowPlayer_BelowPlayerStr

// @f4 0x142bc8e80
namespace ns_atexit_nsHUDMarkerData_QCSBoSMarker_BoSMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BoSMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSBoSMarker_BoSMarkerStr() { BSFixedStringCS_dtor(&BoSMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSBoSMarker_BoSMarkerStr

// @f4 0x142bc8e90
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BottlingPlantMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSBottlingPlantMarker_BottlingPlantMarkerStr() { BSFixedStringCS_dtor(&BottlingPlantMarkerStr); }

// @f4 0x142bc8ea0
namespace ns_atexit_nsHUDMarkerData_QCSBrownstoneMarker_BrownstoneMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BrownstoneMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSBrownstoneMarker_BrownstoneMarkerStr() { BSFixedStringCS_dtor(&BrownstoneMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSBrownstoneMarker_BrownstoneMarkerStr

// @f4 0x142bc8eb0
namespace ns_atexit_nsHUDMarkerData_QCSBunkerHillMarker_BunkerHillMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BunkerHillMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSBunkerHillMarker_BunkerHillMarkerStr() { BSFixedStringCS_dtor(&BunkerHillMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSBunkerHillMarker_BunkerHillMarkerStr

// @f4 0x142bc8ec0
namespace ns_atexit_nsHUDMarkerData_QCSBunkerMarker_BunkerMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BunkerMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSBunkerMarker_BunkerMarkerStr() { BSFixedStringCS_dtor(&BunkerMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSBunkerMarker_BunkerMarkerStr

// @f4 0x142bc8ed0
namespace ns_atexit_nsHUDMarkerData_QCSCamperMarker_CamperMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CamperMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSCamperMarker_CamperMarkerStr() { BSFixedStringCS_dtor(&CamperMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSCamperMarker_CamperMarkerStr

// @f4 0x142bc8ee0
namespace ns_atexit_nsHUDMarkerData_QCSCarMarker_CarMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CarMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSCarMarker_CarMarkerStr() { BSFixedStringCS_dtor(&CarMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSCarMarker_CarMarkerStr

// @f4 0x142bc8ef0
namespace ns_atexit_nsHUDMarkerData_QCSCastleMarker_CastleMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CastleMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSCastleMarker_CastleMarkerStr() { BSFixedStringCS_dtor(&CastleMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSCastleMarker_CastleMarkerStr

// @f4 0x142bc8f00
namespace ns_atexit_nsHUDMarkerData_QCSCaveMarker_CaveMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CaveMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSCaveMarker_CaveMarkerStr() { BSFixedStringCS_dtor(&CaveMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSCaveMarker_CaveMarkerStr

// @f4 0x142bc8f10
namespace ns_atexit_nsHUDMarkerData_QCSChurchMarker_ChurchMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ChurchMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSChurchMarker_ChurchMarkerStr() { BSFixedStringCS_dtor(&ChurchMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSChurchMarker_ChurchMarkerStr

// @f4 0x142bc8f20
namespace ns_atexit_nsHUDMarkerData_QCSCityMarker_CityMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CityMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSCityMarker_CityMarkerStr() { BSFixedStringCS_dtor(&CityMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSCityMarker_CityMarkerStr

// @f4 0x142bc8f30
namespace ns_atexit_nsHUDMarkerData_QCSCountryClubMarker_CountryClubMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CountryClubMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSCountryClubMarker_CountryClubMarkerStr() { BSFixedStringCS_dtor(&CountryClubMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSCountryClubMarker_CountryClubMarkerStr

// @f4 0x142bc8f40
namespace ns_atexit_nsHUDMarkerData_QCSCustomHouseMarker_CustomHouseMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CustomHouseMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSCustomHouseMarker_CustomHouseMarkerStr() { BSFixedStringCS_dtor(&CustomHouseMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSCustomHouseMarker_CustomHouseMarkerStr

// @f4 0x142bc8f50
namespace ns_atexit_nsHUDMarkerData_QCSDiamondCityMarker_DiamondCityMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DiamondCityMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSDiamondCityMarker_DiamondCityMarkerStr() { BSFixedStringCS_dtor(&DiamondCityMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSDiamondCityMarker_DiamondCityMarkerStr

// @f4 0x142bc8f60
namespace ns_atexit_nsHUDMarkerData_QCSDirection_DirectionStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DirectionStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSDirection_DirectionStr() { BSFixedStringCS_dtor(&DirectionStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSDirection_DirectionStr

// @f4 0x142bc8f70
namespace ns_atexit_nsHUDMarkerData_QCSDisciplesMarker_DisciplesMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DisciplesMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSDisciplesMarker_DisciplesMarkerStr() { BSFixedStringCS_dtor(&DisciplesMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSDisciplesMarker_DisciplesMarkerStr

// @f4 0x142bc8f80
namespace ns_atexit_nsHUDMarkerData_QCSDiscovered_DiscoveredStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DiscoveredStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSDiscovered_DiscoveredStr() { BSFixedStringCS_dtor(&DiscoveredStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSDiscovered_DiscoveredStr

// @f4 0x142bc8f90
namespace ns_atexit_nsHUDMarkerData_QCSDogmeatMarker_DogmeatMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DogmeatMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSDogmeatMarker_DogmeatMarkerStr() { BSFixedStringCS_dtor(&DogmeatMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSDogmeatMarker_DogmeatMarkerStr

// @f4 0x142bc8fa0
namespace ns_atexit_nsHUDMarkerData_QCSDoorMarker_DoorMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DoorMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSDoorMarker_DoorMarkerStr() { BSFixedStringCS_dtor(&DoorMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSDoorMarker_DoorMarkerStr

// @f4 0x142bc8fb0
namespace ns_atexit_nsHUDMarkerData_QCSDriveInMarker_DriveInMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DriveInMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSDriveInMarker_DriveInMarkerStr() { BSFixedStringCS_dtor(&DriveInMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSDriveInMarker_DriveInMarkerStr

// @f4 0x142bc8fc0
namespace ns_atexit_nsHUDMarkerData_QCSElevatedHighwayMarker_ElevatedHighwayMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ElevatedHighwayMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSElevatedHighwayMarker_ElevatedHighwayMarkerStr() { BSFixedStringCS_dtor(&ElevatedHighwayMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSElevatedHighwayMarker_ElevatedHighwayMarkerStr

// @f4 0x142bc8fd0
namespace ns_atexit_nsHUDMarkerData_QCSEncampmentMarker_EncampmentMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char EncampmentMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSEncampmentMarker_EncampmentMarkerStr() { BSFixedStringCS_dtor(&EncampmentMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSEncampmentMarker_EncampmentMarkerStr

// @f4 0x142bc8fe0
namespace ns_atexit_nsHUDMarkerData_QCSEnemy_EnemyStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char EnemyStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSEnemy_EnemyStr() { BSFixedStringCS_dtor(&EnemyStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSEnemy_EnemyStr

// @f4 0x142bc8ff0
namespace ns_atexit_nsHUDMarkerData_QCSEnemyTargeted_EnemyTargetedStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char EnemyTargetedStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSEnemyTargeted_EnemyTargetedStr() { BSFixedStringCS_dtor(&EnemyTargetedStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSEnemyTargeted_EnemyTargetedStr

// @f4 0x142bc9000
namespace ns_atexit_nsHUDMarkerData_QCSFactoryMarker_FactoryMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FactoryMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSFactoryMarker_FactoryMarkerStr() { BSFixedStringCS_dtor(&FactoryMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSFactoryMarker_FactoryMarkerStr

// @f4 0x142bc9010
namespace ns_atexit_nsHUDMarkerData_QCSFaneuilHallMarker_FaneuilHallMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FaneuilHallMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSFaneuilHallMarker_FaneuilHallMarkerStr() { BSFixedStringCS_dtor(&FaneuilHallMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSFaneuilHallMarker_FaneuilHallMarkerStr

// @f4 0x142bc9020
namespace ns_atexit_nsHUDMarkerData_QCSFarmMarker_FarmMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FarmMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSFarmMarker_FarmMarkerStr() { BSFixedStringCS_dtor(&FarmMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSFarmMarker_FarmMarkerStr

// @f4 0x142bc9030
namespace ns_atexit_nsHUDMarkerData_QCSFillingStationMarker_FillingStationMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FillingStationMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSFillingStationMarker_FillingStationMarkerStr() { BSFixedStringCS_dtor(&FillingStationMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSFillingStationMarker_FillingStationMarkerStr

// @f4 0x142bc9040
namespace ns_atexit_nsHUDMarkerData_QCSFollower_FollowerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FollowerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSFollower_FollowerStr() { BSFixedStringCS_dtor(&FollowerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSFollower_FollowerStr

// @f4 0x142bc9050
namespace ns_atexit_nsHUDMarkerData_QCSForestedMarker_ForestedMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ForestedMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSForestedMarker_ForestedMarkerStr() { BSFixedStringCS_dtor(&ForestedMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSForestedMarker_ForestedMarkerStr

// @f4 0x142bc9060
namespace ns_atexit_nsHUDMarkerData_QCSGalacticMarker_GalacticMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char GalacticMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSGalacticMarker_GalacticMarkerStr() { BSFixedStringCS_dtor(&GalacticMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSGalacticMarker_GalacticMarkerStr

// @f4 0x142bc9070
namespace ns_atexit_nsHUDMarkerData_QCSGoodneighborMarker_GoodneighborMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char GoodneighborMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSGoodneighborMarker_GoodneighborMarkerStr() { BSFixedStringCS_dtor(&GoodneighborMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSGoodneighborMarker_GoodneighborMarkerStr

// @f4 0x142bc9080
namespace ns_atexit_nsHUDMarkerData_QCSGraveyardMarker_GraveyardMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char GraveyardMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSGraveyardMarker_GraveyardMarkerStr() { BSFixedStringCS_dtor(&GraveyardMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSGraveyardMarker_GraveyardMarkerStr

// @f4 0x142bc9090
namespace ns_atexit_nsHUDMarkerData_QCSHospitalMarker_HospitalMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HospitalMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSHospitalMarker_HospitalMarkerStr() { BSFixedStringCS_dtor(&HospitalMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSHospitalMarker_HospitalMarkerStr

// @f4 0x142bc90a0
namespace ns_atexit_nsHUDMarkerData_QCSHubMarker_HubMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HubMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSHubMarker_HubMarkerStr() { BSFixedStringCS_dtor(&HubMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSHubMarker_HubMarkerStr

// @f4 0x142bc90b0
namespace ns_atexit_nsHUDMarkerData_QCSIndustrialDomeMarker_IndustrialDomeMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IndustrialDomeMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSIndustrialDomeMarker_IndustrialDomeMarkerStr() { BSFixedStringCS_dtor(&IndustrialDomeMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSIndustrialDomeMarker_IndustrialDomeMarkerStr

// @f4 0x142bc90c0
namespace ns_atexit_nsHUDMarkerData_QCSIndustrialStacksMarker_IndustrialStacksMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IndustrialStacksMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSIndustrialStacksMarker_IndustrialStacksMarkerStr() { BSFixedStringCS_dtor(&IndustrialStacksMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSIndustrialStacksMarker_IndustrialStacksMarkerStr

// @f4 0x142bc90d0
namespace ns_atexit_nsHUDMarkerData_QCSInstituteMarker_InstituteMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char InstituteMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSInstituteMarker_InstituteMarkerStr() { BSFixedStringCS_dtor(&InstituteMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSInstituteMarker_InstituteMarkerStr

// @f4 0x142bc90e0
namespace ns_atexit_nsHUDMarkerData_QCSIrishPrideMarker_IrishPrideMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IrishPrideMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSIrishPrideMarker_IrishPrideMarkerStr() { BSFixedStringCS_dtor(&IrishPrideMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSIrishPrideMarker_IrishPrideMarkerStr

// @f4 0x142bc90f0
namespace ns_atexit_nsHUDMarkerData_QCSJunkyardMarker_JunkyardMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char JunkyardMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSJunkyardMarker_JunkyardMarkerStr() { BSFixedStringCS_dtor(&JunkyardMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSJunkyardMarker_JunkyardMarkerStr

// @f4 0x142bc9100
namespace ns_atexit_nsHUDMarkerData_QCSKiddieKingdomeMarker_KiddieKingdomeMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KiddieKingdomeMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSKiddieKingdomeMarker_KiddieKingdomeMarkerStr() { BSFixedStringCS_dtor(&KiddieKingdomeMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSKiddieKingdomeMarker_KiddieKingdomeMarkerStr

// @f4 0x142bc9110
namespace ns_atexit_nsHUDMarkerData_QCSLandmarkMarker_LandmarkMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LandmarkMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSLandmarkMarker_LandmarkMarkerStr() { BSFixedStringCS_dtor(&LandmarkMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSLandmarkMarker_LandmarkMarkerStr

// @f4 0x142bc9120
namespace ns_atexit_nsHUDMarkerData_QCSLevelWithPlayer_LevelWithPlayerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LevelWithPlayerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSLevelWithPlayer_LevelWithPlayerStr() { BSFixedStringCS_dtor(&LevelWithPlayerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSLevelWithPlayer_LevelWithPlayerStr

// @f4 0x142bc9130
namespace ns_atexit_nsHUDMarkerData_QCSLibertaliaMarker_LibertaliaMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LibertaliaMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSLibertaliaMarker_LibertaliaMarkerStr() { BSFixedStringCS_dtor(&LibertaliaMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSLibertaliaMarker_LibertaliaMarkerStr

// @f4 0x142bc9140
namespace ns_atexit_nsHUDMarkerData_QCSLocation_LocationStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LocationStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSLocation_LocationStr() { BSFixedStringCS_dtor(&LocationStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSLocation_LocationStr

// @f4 0x142bc9150
namespace ns_atexit_nsHUDMarkerData_QCSLowRiseMarker_LowRiseMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LowRiseMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSLowRiseMarker_LowRiseMarkerStr() { BSFixedStringCS_dtor(&LowRiseMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSLowRiseMarker_LowRiseMarkerStr

// @f4 0x142bc9160
namespace ns_atexit_nsHUDMarkerData_QCSMechanistMarker_MechanistMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MechanistMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSMechanistMarker_MechanistMarkerStr() { BSFixedStringCS_dtor(&MechanistMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSMechanistMarker_MechanistMarkerStr

// @f4 0x142bc9170
namespace ns_atexit_nsHUDMarkerData_QCSMetroMarker_MetroMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MetroMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSMetroMarker_MetroMarkerStr() { BSFixedStringCS_dtor(&MetroMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSMetroMarker_MetroMarkerStr

// @f4 0x142bc9180
namespace ns_atexit_nsHUDMarkerData_QCSMilitaryBaseMarker_MilitaryBaseMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MilitaryBaseMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSMilitaryBaseMarker_MilitaryBaseMarkerStr() { BSFixedStringCS_dtor(&MilitaryBaseMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSMilitaryBaseMarker_MilitaryBaseMarkerStr

// @f4 0x142bc9190
namespace ns_atexit_nsHUDMarkerData_QCSMinutemenMarker_MinutemenMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MinutemenMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSMinutemenMarker_MinutemenMarkerStr() { BSFixedStringCS_dtor(&MinutemenMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSMinutemenMarker_MinutemenMarkerStr

// @f4 0x142bc91a0
namespace ns_atexit_nsHUDMarkerData_QCSMonorailMarker_MonorailMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MonorailMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSMonorailMarker_MonorailMarkerStr() { BSFixedStringCS_dtor(&MonorailMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSMonorailMarker_MonorailMarkerStr

// @f4 0x142bc91b0
namespace ns_atexit_nsHUDMarkerData_QCSMonumentMarker_MonumentMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MonumentMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSMonumentMarker_MonumentMarkerStr() { BSFixedStringCS_dtor(&MonumentMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSMonumentMarker_MonumentMarkerStr

// @f4 0x142bc91c0
namespace ns_atexit_nsHUDMarkerData_QCSObservatoryMarker_ObservatoryMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ObservatoryMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSObservatoryMarker_ObservatoryMarkerStr() { BSFixedStringCS_dtor(&ObservatoryMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSObservatoryMarker_ObservatoryMarkerStr

// @f4 0x142bc91d0
namespace ns_atexit_nsHUDMarkerData_QCSOfficeMarker_OfficeMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char OfficeMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSOfficeMarker_OfficeMarkerStr() { BSFixedStringCS_dtor(&OfficeMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSOfficeMarker_OfficeMarkerStr

// @f4 0x142bc91e0
namespace ns_atexit_nsHUDMarkerData_QCSOperatorsMarker_OperatorsMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char OperatorsMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSOperatorsMarker_OperatorsMarkerStr() { BSFixedStringCS_dtor(&OperatorsMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSOperatorsMarker_OperatorsMarkerStr

// @f4 0x142bc91f0
namespace ns_atexit_nsHUDMarkerData_QCSPOIMarker_POIMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char POIMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSPOIMarker_POIMarkerStr() { BSFixedStringCS_dtor(&POIMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSPOIMarker_POIMarkerStr

// @f4 0x142bc9200
namespace ns_atexit_nsHUDMarkerData_QCSPackMarker_PackMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PackMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSPackMarker_PackMarkerStr() { BSFixedStringCS_dtor(&PackMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSPackMarker_PackMarkerStr

// @f4 0x142bc9210
namespace ns_atexit_nsHUDMarkerData_QCSPierMarker_PierMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PierMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSPierMarker_PierMarkerStr() { BSFixedStringCS_dtor(&PierMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSPierMarker_PierMarkerStr

// @f4 0x142bc9220
namespace ns_atexit_nsHUDMarkerData_QCSPlayerLocMarker_PlayerLocMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayerLocMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSPlayerLocMarker_PlayerLocMarkerStr() { BSFixedStringCS_dtor(&PlayerLocMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSPlayerLocMarker_PlayerLocMarkerStr

// @f4 0x142bc9230
namespace ns_atexit_nsHUDMarkerData_QCSPlayerSetMarker_PlayerSetMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayerSetMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSPlayerSetMarker_PlayerSetMarkerStr() { BSFixedStringCS_dtor(&PlayerSetMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSPlayerSetMarker_PlayerSetMarkerStr

// @f4 0x142bc9240
namespace ns_atexit_nsHUDMarkerData_QCSPlayerSet_PlayerSetStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayerSetStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSPlayerSet_PlayerSetStr() { BSFixedStringCS_dtor(&PlayerSetStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSPlayerSet_PlayerSetStr

// @f4 0x142bc9250
namespace ns_atexit_nsHUDMarkerData_QCSPoliceStationMarker_PoliceStationMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PoliceStationMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSPoliceStationMarker_PoliceStationMarkerStr() { BSFixedStringCS_dtor(&PoliceStationMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSPoliceStationMarker_PoliceStationMarkerStr

// @f4 0x142bc9260
namespace ns_atexit_nsHUDMarkerData_QCSPondLakeMarker_PondLakeMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PondLakeMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSPondLakeMarker_PondLakeMarkerStr() { BSFixedStringCS_dtor(&PondLakeMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSPondLakeMarker_PondLakeMarkerStr

// @f4 0x142bc9270
namespace ns_atexit_nsHUDMarkerData_QCSPotentialVassalSettlementMarker_PotentialVassalSettlementMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PotentialVassalSettlementMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSPotentialVassalSettlementMarker_PotentialVassalSettlementMarkerStr() { BSFixedStringCS_dtor(&PotentialVassalSettlementMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSPotentialVassalSettlementMarker_PotentialVassalSettlementMarkerStr

// @f4 0x142bc9280
namespace ns_atexit_nsHUDMarkerData_QCSPowerArmorLocMarker_PowerArmorLocMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmorLocMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSPowerArmorLocMarker_PowerArmorLocMarkerStr() { BSFixedStringCS_dtor(&PowerArmorLocMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSPowerArmorLocMarker_PowerArmorLocMarkerStr

// @f4 0x142bc9290
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PrydwenMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSPrydwenMarker_PrydwenMarkerStr() { BSFixedStringCS_dtor(&PrydwenMarkerStr); }

// @f4 0x142bc92a0
namespace ns_atexit_nsHUDMarkerData_QCSQuarryMarker_QuarryMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char QuarryMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSQuarryMarker_QuarryMarkerStr() { BSFixedStringCS_dtor(&QuarryMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSQuarryMarker_QuarryMarkerStr

// @f4 0x142bc92b0
namespace ns_atexit_nsHUDMarkerData_QCSQuestDoor_QuestDoorStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char QuestDoorStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSQuestDoor_QuestDoorStr() { BSFixedStringCS_dtor(&QuestDoorStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSQuestDoor_QuestDoorStr

// @f4 0x142bc92c0
namespace ns_atexit_nsHUDMarkerData_QCSQuestMarker_QuestMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char QuestMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSQuestMarker_QuestMarkerStr() { BSFixedStringCS_dtor(&QuestMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSQuestMarker_QuestMarkerStr

// @f4 0x142bc92d0
namespace ns_atexit_nsHUDMarkerData_QCSQuest_QuestStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char QuestStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSQuest_QuestStr() { BSFixedStringCS_dtor(&QuestStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSQuest_QuestStr

// @f4 0x142bc92e0
namespace ns_atexit_nsHUDMarkerData_QCSRadioTowerMarker_RadioTowerMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RadioTowerMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSRadioTowerMarker_RadioTowerMarkerStr() { BSFixedStringCS_dtor(&RadioTowerMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSRadioTowerMarker_RadioTowerMarkerStr

// @f4 0x142bc92f0
namespace ns_atexit_nsHUDMarkerData_QCSRadioactiveAreaMarker_RadioactiveAreaMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RadioactiveAreaMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSRadioactiveAreaMarker_RadioactiveAreaMarkerStr() { BSFixedStringCS_dtor(&RadioactiveAreaMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSRadioactiveAreaMarker_RadioactiveAreaMarkerStr

// @f4 0x142bc9300
namespace ns_atexit_nsHUDMarkerData_QCSRaiderSettlementMarker_RaiderSettlementMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RaiderSettlementMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSRaiderSettlementMarker_RaiderSettlementMarkerStr() { BSFixedStringCS_dtor(&RaiderSettlementMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSRaiderSettlementMarker_RaiderSettlementMarkerStr

// @f4 0x142bc9310
namespace ns_atexit_nsHUDMarkerData_QCSRailroadFactionMarker_RailroadFactionMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RailroadFactionMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSRailroadFactionMarker_RailroadFactionMarkerStr() { BSFixedStringCS_dtor(&RailroadFactionMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSRailroadFactionMarker_RailroadFactionMarkerStr

// @f4 0x142bc9320
namespace ns_atexit_nsHUDMarkerData_QCSRailroadMarker_RailroadMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RailroadMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSRailroadMarker_RailroadMarkerStr() { BSFixedStringCS_dtor(&RailroadMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSRailroadMarker_RailroadMarkerStr

// @f4 0x142bc9330
namespace ns_atexit_nsHUDMarkerData_QCSRecon_ReconStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ReconStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSRecon_ReconStr() { BSFixedStringCS_dtor(&ReconStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSRecon_ReconStr

// @f4 0x142bc9340
namespace ns_atexit_nsHUDMarkerData_QCSRidesMarker_RidesMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RidesMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSRidesMarker_RidesMarkerStr() { BSFixedStringCS_dtor(&RidesMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSRidesMarker_RidesMarkerStr

// @f4 0x142bc9350
namespace ns_atexit_nsHUDMarkerData_QCSSafariMarker_SafariMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SafariMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSSafariMarker_SafariMarkerStr() { BSFixedStringCS_dtor(&SafariMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSSafariMarker_SafariMarkerStr

// @f4 0x142bc9360
namespace ns_atexit_nsHUDMarkerData_QCSSalemMarker_SalemMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SalemMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSSalemMarker_SalemMarkerStr() { BSFixedStringCS_dtor(&SalemMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSSalemMarker_SalemMarkerStr

// @f4 0x142bc9370
namespace ns_atexit_nsHUDMarkerData_QCSSancHillsMarker_SancHillsMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SancHillsMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSSancHillsMarker_SancHillsMarkerStr() { BSFixedStringCS_dtor(&SancHillsMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSSancHillsMarker_SancHillsMarkerStr

// @f4 0x142bc9380
namespace ns_atexit_nsHUDMarkerData_QCSSatelliteMarker_SatelliteMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SatelliteMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSSatelliteMarker_SatelliteMarkerStr() { BSFixedStringCS_dtor(&SatelliteMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSSatelliteMarker_SatelliteMarkerStr

// @f4 0x142bc9390
namespace ns_atexit_nsHUDMarkerData_QCSSchoolMarker_SchoolMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SchoolMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSSchoolMarker_SchoolMarkerStr() { BSFixedStringCS_dtor(&SchoolMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSSchoolMarker_SchoolMarkerStr

// @f4 0x142bc93a0
namespace ns_atexit_nsHUDMarkerData_QCSSentinelMarker_SentinelMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SentinelMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSSentinelMarker_SentinelMarkerStr() { BSFixedStringCS_dtor(&SentinelMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSSentinelMarker_SentinelMarkerStr

// @f4 0x142bc93b0
namespace ns_atexit_nsHUDMarkerData_QCSSettlementMarker_SettlementMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SettlementMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSSettlementMarker_SettlementMarkerStr() { BSFixedStringCS_dtor(&SettlementMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSSettlementMarker_SettlementMarkerStr

// @f4 0x142bc93c0
namespace ns_atexit_nsHUDMarkerData_QCSSewerMarker_SewerMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SewerMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSSewerMarker_SewerMarkerStr() { BSFixedStringCS_dtor(&SewerMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSSewerMarker_SewerMarkerStr

// @f4 0x142bc93d0
namespace ns_atexit_nsHUDMarkerData_QCSShipwreckMarker_ShipwreckMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ShipwreckMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSShipwreckMarker_ShipwreckMarkerStr() { BSFixedStringCS_dtor(&ShipwreckMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSShipwreckMarker_ShipwreckMarkerStr

// @f4 0x142bc93e0
namespace ns_atexit_nsHUDMarkerData_QCSSkyscraperMarker_SkyscraperMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SkyscraperMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSSkyscraperMarker_SkyscraperMarkerStr() { BSFixedStringCS_dtor(&SkyscraperMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSSkyscraperMarker_SkyscraperMarkerStr

// @f4 0x142bc93f0
namespace ns_atexit_nsHUDMarkerData_QCSSubmarineMarker_SubmarineMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SubmarineMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSSubmarineMarker_SubmarineMarkerStr() { BSFixedStringCS_dtor(&SubmarineMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSSubmarineMarker_SubmarineMarkerStr

// @f4 0x142bc9400
namespace ns_atexit_nsHUDMarkerData_QCSSwanPondMarker_SwanPondMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SwanPondMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSSwanPondMarker_SwanPondMarkerStr() { BSFixedStringCS_dtor(&SwanPondMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSSwanPondMarker_SwanPondMarkerStr

// @f4 0x142bc9410
namespace ns_atexit_nsHUDMarkerData_QCSSynthHeadMarker_SynthHeadMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SynthHeadMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSSynthHeadMarker_SynthHeadMarkerStr() { BSFixedStringCS_dtor(&SynthHeadMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSSynthHeadMarker_SynthHeadMarkerStr

// @f4 0x142bc9420
namespace ns_atexit_nsHUDMarkerData_QCSTargeted_TargetedStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TargetedStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSTargeted_TargetedStr() { BSFixedStringCS_dtor(&TargetedStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSTargeted_TargetedStr

// @f4 0x142bc9430
namespace ns_atexit_nsHUDMarkerData_QCSTeammateMarker_TeammateMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TeammateMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSTeammateMarker_TeammateMarkerStr() { BSFixedStringCS_dtor(&TeammateMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSTeammateMarker_TeammateMarkerStr

// @f4 0x142bc9440
namespace ns_atexit_nsHUDMarkerData_QCSTownMarker_TownMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TownMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSTownMarker_TownMarkerStr() { BSFixedStringCS_dtor(&TownMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSTownMarker_TownMarkerStr

// @f4 0x142bc9450
namespace ns_atexit_nsHUDMarkerData_QCSTownRuinsMarker_TownRuinsMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TownRuinsMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSTownRuinsMarker_TownRuinsMarkerStr() { BSFixedStringCS_dtor(&TownRuinsMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSTownRuinsMarker_TownRuinsMarkerStr

// @f4 0x142bc9460
namespace ns_atexit_nsHUDMarkerData_QCSUSSConstitutionMarker_USSConstitutionMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char USSConstitutionMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSUSSConstitutionMarker_USSConstitutionMarkerStr() { BSFixedStringCS_dtor(&USSConstitutionMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSUSSConstitutionMarker_USSConstitutionMarkerStr

// @f4 0x142bc9470
namespace ns_atexit_nsHUDMarkerData_QCSUndiscovered_UndiscoveredStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UndiscoveredStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSUndiscovered_UndiscoveredStr() { BSFixedStringCS_dtor(&UndiscoveredStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSUndiscovered_UndiscoveredStr

// @f4 0x142bc9480
namespace ns_atexit_nsHUDMarkerData_QCSUrbanRuinsMarker_UrbanRuinsMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UrbanRuinsMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSUrbanRuinsMarker_UrbanRuinsMarkerStr() { BSFixedStringCS_dtor(&UrbanRuinsMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSUrbanRuinsMarker_UrbanRuinsMarkerStr

// @f4 0x142bc9490
namespace ns_atexit_nsHUDMarkerData_QCSVassalSettlementMarker_VassalSettlementMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VassalSettlementMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSVassalSettlementMarker_VassalSettlementMarkerStr() { BSFixedStringCS_dtor(&VassalSettlementMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSVassalSettlementMarker_VassalSettlementMarkerStr

// @f4 0x142bc94a0
namespace ns_atexit_nsHUDMarkerData_QCSVaultMarker_VaultMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VaultMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSVaultMarker_VaultMarkerStr() { BSFixedStringCS_dtor(&VaultMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSVaultMarker_VaultMarkerStr

// @f4 0x142bc94b0
namespace ns_atexit_nsHUDMarkerData_QCSWildWestMarker_WildWestMarkerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WildWestMarkerStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsHUDMarkerData_QCSWildWestMarker_WildWestMarkerStr() { BSFixedStringCS_dtor(&WildWestMarkerStr); }
}   // namespace ns_atexit_nsHUDMarkerData_QCSWildWestMarker_WildWestMarkerStr
