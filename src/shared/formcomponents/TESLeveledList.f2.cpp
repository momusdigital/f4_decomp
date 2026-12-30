// Functions of shared/formcomponents/TESLeveledList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include <math.h>

// @f4 0x14015c590  shared/formcomponents/TESLeveledList.cpp:1008
// src: PC_PDB_2019 0x14015c590
// Builds a leveled-list result for a reference: level multiplier and all-below
// force from the ref's extra list (unless legendary), calc level, floor product,
// clamp to at least 1, then CalculateCurrentFormList with count 1.

enum LeveledListAllBelowForce
{
	kLeveledListAllBelowForce_None = 0
};

struct CALCED_OBJECT;
struct INSTANCE_FILTER;

template <typename T>
class BSScrapArray;

class ExtraDataList
{
public:
	void GetLevCreaMultiplier(float& afOutMult, LeveledListAllBelowForce& aeOutAllBelowForce);
};

class TESObjectREFR
{
public:
	unsigned short GetCalcLevel(bool abAllowShift) const;

	unsigned char _pad[0x100];
	ExtraDataList* spExtraList;
};


class TESGlobal;
struct LEVELED_OBJECT;

class TESLeveledList : public BaseFormComponent
{
public:
	TESGlobal* pChanceGlobal;
	void* pKeywordChanceA;
	LEVELED_OBJECT* pLeveledListA;
	LEVELED_OBJECT** pScriptAddedListA;
	unsigned char ucScriptListCount;
	unsigned char ucBaseListCount;
	unsigned char cChanceNone;
	unsigned char cLLFlags;
	unsigned char cMaxUseAllCount;

	void CalculateCurrentFormListForRef(TESObjectREFR* apRef, BSScrapArray<CALCED_OBJECT>& arOutCont, bool abLegendary);

	void CalculateCurrentFormList(
		unsigned short asLevel,
		unsigned short asCount,
		BSScrapArray<CALCED_OBJECT>& arOutCont,
		LeveledListAllBelowForce aeAllBelowForce,
		bool abClampToPlayer,
		INSTANCE_FILTER* apInstanceFilter,
		const char* apOverrideName);
};

extern float real_3f800000;

void TESLeveledList::CalculateCurrentFormListForRef(
	TESObjectREFR* apRef,
	BSScrapArray<CALCED_OBJECT>& arOutCont,
	bool abLegendary)
{
	if (!apRef)
		return;

	float flevmult = real_3f800000;
	LeveledListAllBelowForce eallbelowforce = kLeveledListAllBelowForce_None;
	if (!abLegendary)
		apRef->spExtraList->GetLevCreaMultiplier(flevmult, eallbelowforce);

	unsigned short icalclevel = apRef->GetCalcLevel(!abLegendary);
	__int64 ilevel = (__int64)floorf((float)icalclevel * flevmult);
	unsigned short slevel = (unsigned short)ilevel;
	if (slevel < 1)
		slevel = 1;

	CalculateCurrentFormList(slevel, 1, arOutCont, eallbelowforce, false, 0, 0);
}
