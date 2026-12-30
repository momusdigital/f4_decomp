// Functions of bsdevices/BSRumble in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "shared/BSTArrayIteratorBase.h"

// @f4 0x141b264a0  bsdevices/BSRumble.cpp:234
template <class TElement, class TArrayAllocator = BSTArrayHeapAllocator>
class BSTArrayIterator : public BSTArrayIteratorBase
{
public:
	BSTArrayIterator(TElement* apItem) : pItem(apItem) {}
	BSTArrayIterator(const BSTArrayIterator& arOther) : pItem(arOther.pItem) {}

	bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }
	TElement& operator*() const { return *pItem; }
	TElement* operator->() const { return pItem; }
	BSTArrayIterator& operator++() { ++pItem; return *this; }

	TElement* pItem;    // 00
};

template <class TElement, class TArrayAllocator = BSTArrayHeapAllocator>
class BSTArray : public TArrayAllocator, public BSTArrayBase
{
public:
	typedef BSTArrayIterator<TElement, TArrayAllocator> iterator;

	iterator begin() { return iterator(!this->size ? 0 : (TElement*)this->data); }
	iterator end() { return iterator(!this->size ? 0 : (TElement*)this->data + this->size); }

	iterator RemoveFast(iterator aIter)
	{
		uint32_t uiIndex = (uint32_t)(aIter.pItem - (TElement*)this->data);
		uint32_t uiMove = this->size - uiIndex - 1;
		uiMove = uiMove < 1 ? uiMove : 1;
		MoveItems(this->data, uiIndex, this->size - uiMove, uiMove, sizeof(TElement));
		--this->size;
		if (!this->size)
			return iterator(0);
		return iterator((TElement*)this->data + uiIndex);
	}
};

namespace
{
	struct Continuous
	{
		float fIntensity;			// 00
		uint8_t unknown004[4];		// 04
	};

	struct Timed
	{
		float fIntensity;			// 00
		float fRemainingTime;		// 04
	};

	struct Pattern
	{
		float fIntensity;			// 00
		float fDuration;			// 04
		uint32_t uiType;			// 08
		uint32_t uiPeriod;			// 0C
		uint32_t uiElapsed;			// 10
	};

	class BSGamepadDevice
	{
	public:
		virtual void Initialize() = 0;
		virtual void Poll(float afElapsedTime) = 0;
		virtual void Shutdown() = 0;
		virtual bool IsConnected() const = 0;
		virtual void* unknownVirtual020(uint32_t auiFlags) = 0;
		virtual void ClearInputState() = 0;
		virtual void SetVibration(float afBigRumble, float afSmallRumble) = 0;
	};

	class BSInputDeviceManager
	{
	public:
		BSGamepadDevice* QGamepad();	// BSInputDeviceManager::QGamepad
	};

	struct PatternUpdater
	{
		float afElapsedTime;	// 00

		inline void BSRumble_lambda_88d37b3a_operator_call(float& arRumble, BSTArray<Pattern, BSTArrayHeapAllocator>& arPatterns) const
		{
			BSTArray<Pattern, BSTArrayHeapAllocator>::iterator it = arPatterns.begin();
			while (it != arPatterns.end())
			{
				uint32_t uiPhase = it->uiElapsed % it->uiPeriod;
				float fHalfPeriod = (float)it->uiPeriod * 0.5f;
				float fPhase = (float)uiPhase;
				float fValue;
				switch (it->uiType)
				{
				case 1:
					if (fPhase > fHalfPeriod)
						fValue = it->fIntensity;
					else
						fValue = 0.0f;
					break;
				case 2:
					if ((float)it->uiElapsed < fHalfPeriod)
						fValue = (fPhase / fHalfPeriod) * it->fIntensity;
					else
						fValue = (1.0f - ((fPhase - fHalfPeriod) / fHalfPeriod)) * it->fIntensity;
					break;
				case 3:
					if (fPhase < fHalfPeriod)
						fValue = (fPhase / fHalfPeriod) * it->fIntensity;
					else
						fValue = ((fPhase - fHalfPeriod) / fHalfPeriod) * it->fIntensity;
					break;
				default:
					fValue = it->fIntensity;
					break;
				}
				if (arRumble <= fValue)
					arRumble = fValue;
				it->uiElapsed += (uint32_t)(afElapsedTime * 1000.0f);
				if ((float)it->uiElapsed > it->fDuration)
					it = arPatterns.RemoveFast(it);
				else
					++it;
			}
		}
	};
}

extern BSSpinLock RumbleLock;
extern uint32_t AutoRumblePauseObjCount;
extern BSTArray<Timed, BSTArrayHeapAllocator> BigMotorDiscreteA;
extern BSTArray<Timed, BSTArrayHeapAllocator> SmallMotorDiscreteA;
extern BSTArray<Continuous, BSTArrayHeapAllocator> BigMotorContinuousA;
extern BSTArray<Continuous, BSTArrayHeapAllocator> SmallMotorContinuousA;
extern BSTArray<Pattern, BSTArrayHeapAllocator> BigMotorPatternA;
extern BSTArray<Pattern, BSTArrayHeapAllocator> SmallMotorPatternA;
extern float fSmallVibrationFactor_uValue_str;
extern float fBigVibrationFactor_uValue_str;
extern bool bRumble;
extern uint32_t uiLeftMotorMax;
extern uint32_t uiRightMotorMax;
extern BSInputDeviceManager* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;

namespace Rumble
{

// src: PC_PDB_2019 0x141b264a0
void Update(float afElapsedTime)
{
	BSAutoLock<BSSpinLock> autoLock(RumbleLock);

	if (AutoRumblePauseObjCount != 0)
		return;
	if (afElapsedTime <= 0.0f)
		return;

	float fbigRumble = 0.0f;
	float fsmallRumble = 0.0f;
	PatternUpdater patternUpdater = { afElapsedTime };

	for (Continuous& rContinuous : BigMotorContinuousA)
	{
		if (fbigRumble <= rContinuous.fIntensity)
			fbigRumble = rContinuous.fIntensity;
	}

	BSTArray<Timed, BSTArrayHeapAllocator>::iterator itTimed = BigMotorDiscreteA.begin();
	while (itTimed != BigMotorDiscreteA.end())
	{
		if (fbigRumble <= itTimed->fIntensity)
			fbigRumble = itTimed->fIntensity;
		if (itTimed->fRemainingTime > afElapsedTime)
		{
			itTimed->fRemainingTime -= afElapsedTime;
			++itTimed;
		}
		else
			itTimed = BigMotorDiscreteA.RemoveFast(itTimed);
	}

	patternUpdater.BSRumble_lambda_88d37b3a_operator_call(fbigRumble, BigMotorPatternA);

	for (Continuous& rContinuous : SmallMotorContinuousA)
	{
		if (fsmallRumble <= rContinuous.fIntensity)
			fsmallRumble = rContinuous.fIntensity;
	}

	BSTArray<Timed, BSTArrayHeapAllocator>::iterator itTimedSmall = SmallMotorDiscreteA.begin();
	while (itTimedSmall != SmallMotorDiscreteA.end())
	{
		if (fsmallRumble <= itTimedSmall->fIntensity)
			fsmallRumble = itTimedSmall->fIntensity;
		if (itTimedSmall->fRemainingTime > afElapsedTime)
		{
			itTimedSmall->fRemainingTime -= afElapsedTime;
			++itTimedSmall;
		}
		else
			itTimedSmall = SmallMotorDiscreteA.RemoveFast(itTimedSmall);
	}

	patternUpdater.BSRumble_lambda_88d37b3a_operator_call(fsmallRumble, SmallMotorPatternA);

	fsmallRumble *= fSmallVibrationFactor_uValue_str;
	fbigRumble *= fBigVibrationFactor_uValue_str;
	if (fsmallRumble > 1.0f)
		fsmallRumble = 1.0f;
	else if (fsmallRumble < 0.0f)
		fsmallRumble = 0.0f;
	if (fbigRumble > 1.0f)
		fbigRumble = 1.0f;
	else if (fbigRumble < 0.0f)
		fbigRumble = 0.0f;

	if (bRumble)
	{
		uint16_t usBigRumble = (uint16_t)((float)uiLeftMotorMax * fbigRumble);
		uint16_t usSmallRumble = (uint16_t)((float)uiRightMotorMax * fsmallRumble);
		BSGamepadDevice* pGamepad = BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager->QGamepad();
		if (pGamepad)
			pGamepad->SetVibration((float)usBigRumble, (float)usSmallRumble);
	}
}

}
