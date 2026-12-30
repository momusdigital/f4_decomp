// Functions of shared/formulas/GamePlayFormulas in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include <math.h>
#include "Setting.h"
#include "BSTSingletonImplicit.h"
#include "Actor.h"
#include "types/TBO_InstanceData.h"

// @f4 0x1406650e0  shared/formulas/GamePlayFormulas.cpp:1626
extern "C" void* ExtraHealth_HealthPrefixData;
extern "C" void* ExtraHealth_HealthPrefixData_5_pHealthGS;
extern "C" float real_3f800000;
extern "C" float fSmithingWeaponMax_uValue_str;

extern "C" float GamePlayFormulas_CalculateItemHealthDamageBonus(float xmm0)
{
    void* rcx = ExtraHealth_HealthPrefixData;
    float xmm2 = real_3f800000;
    float xmm1 = xmm0;
    float xmm3 = 0.0f;
    float xmm4;
    float xmm0out;
    if (rcx != nullptr && ExtraHealth_HealthPrefixData_5_pHealthGS != nullptr) {
        xmm4 = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(rcx) + 8);
        xmm0out = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(ExtraHealth_HealthPrefixData_5_pHealthGS) + 8) - xmm4;
        if (xmm0out == xmm3) {
            xmm0out = xmm2;
        }
    } else {
        xmm4 = xmm2;
        xmm0out = xmm2;
    }
    xmm1 = (xmm1 - xmm4) / xmm0out;
    xmm1 = xmm1 * (fSmithingWeaponMax_uValue_str - xmm2) + xmm2;
    if (xmm1 > xmm3) {
        return xmm1;
    }
    return xmm3;
}

// @f4 0x140665150  shared/formulas/GamePlayFormulas.cpp:1640
namespace ns_GamePlayFormulas_CalculateItemHealthArmorBonus {
struct TESGlobal
{
	uint64_t unk00;  // 00
	float    value;  // 08
};

extern TESGlobal* ExtraHealth_HealthPrefixData;  // minimum
extern TESGlobal* ExtraHealth_HealthPrefixData_5_pHealthGS;  // maximum
extern const float real_3f800000;  // 1.0
extern const float fSmithingArmorMax_uValue_str;  // scale
extern const float real_40000000;  // keyword multiplier

class BGSKeywordForm
{
public:
	virtual void Unk00();
	virtual bool HasKeyword(void* a_keyword, void* a_data);  // 08
};

struct Actor
{
	uint8_t        unk000[0x210];
	BGSKeywordForm keywords;  // 210
};

class BGSDefaultObjectManager  // src: RTTI
{
public:
	uint8_t unk000[0xB28];
	void*   keyword;  // B28
};


float GamePlayFormulas_CalculateItemHealthArmorBonus(float afItemHealth, Actor* apArmor, void* apData)
{
	float minimum;
	float range;
	if (ExtraHealth_HealthPrefixData && ExtraHealth_HealthPrefixData_5_pHealthGS) {
		minimum = ExtraHealth_HealthPrefixData->value;
		range = ExtraHealth_HealthPrefixData_5_pHealthGS->value - minimum;
		if (range == 0.0f)
			range = real_3f800000;
	} else {
		minimum = real_3f800000;
		range = real_3f800000;
	}
	float result = (afItemHealth - minimum) / range * (fSmithingArmorMax_uValue_str - real_3f800000) + real_3f800000;
	void* keyword = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().keyword;
	if (keyword && apArmor && apArmor->keywords.HasKeyword(keyword, apData))
		result *= real_40000000;
	return result > 0.0f ? result : 0.0f;
}
}   // namespace ns_GamePlayFormulas_CalculateItemHealthArmorBonus

// @f4 0x140665370  shared/formulas/GamePlayFormulas.cpp:1753
namespace ns_GamePlayFormulas_GetAdjustedScrapCount {
class PlayerCharacter;


class TESFileArray;
class TESForm : public BaseFormComponent {
public:
    enum { kComponent = 8 };

    TESFileArray* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class BGSComponent : public TESForm {
public:
    float GetModScrapItemScalar() const;
};

class BGSEntryPoint {
public:
    enum ENTRY_POINT { kModScrapReward = 0x31 };
    static bool HandleEntryPoint(ENTRY_POINT entryPoint, Actor* actor, ...);
};

extern PlayerCharacter* pPlayer_2;

namespace GamePlayFormulas {
// src: PC_PDB_2019 0x140665370
unsigned int GetAdjustedScrapCount(const TESForm& arRewardItem, unsigned int aOriginalCount, bool aBuildable, bool aMiscItem) {
    float multiplier = aBuildable ? 0.5f : 1.0f;
    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModScrapReward, reinterpret_cast<Actor*>(pPlayer_2), &multiplier);
    aOriginalCount = static_cast<unsigned int>(aOriginalCount * multiplier);
    if (!aMiscItem) {
        const TESForm* form = &arRewardItem;
        if (form && form->cFormType == TESForm::kComponent) {
            const BGSComponent* component = static_cast<const BGSComponent*>(form);
            aOriginalCount = static_cast<unsigned int>(floorf(aOriginalCount * component->GetModScrapItemScalar()));
        }
    }
    return aOriginalCount;
}
}  // namespace GamePlayFormulas
}   // namespace ns_GamePlayFormulas_GetAdjustedScrapCount
