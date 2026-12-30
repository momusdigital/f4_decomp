// Functions of gamebryo/corelibs/nianimation/NiFloatKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>

// @f4 0x141c2d170  gamebryo/corelibs/nianimation/NiFloatKey.cpp:104
struct Obj
{
    char pad00[4];
    float value;    // 4
    bool NiFloatKey_Equal(const Obj* other) const;
};

bool NiAnimationKey_Equal(const Obj* a, const Obj* b);

bool Obj::NiFloatKey_Equal(const Obj* key1) const
{
    if (!NiAnimationKey_Equal(this, key1))
        return false;
    return value == key1->value;
}

// @f4 0x141c2d1d0  gamebryo/corelibs/nianimation/NiFloatKey.cpp:41
// src: PC_PDB_2019 0x141c2d1d0

class NiAnimationKey {
public:
	enum KeyType {
		NOINTERP,
		LINKEY,
		BEZKEY,
		TCBKEY,
		EULERKEY,
		STEPKEY,
		NUMKEYTYPES
	};

	float m_fTime;
};

class NiFloatKey : public NiAnimationKey {
public:
	static float GenInterp(float fTime, NiFloatKey* pkKeys, NiAnimationKey::KeyType eType, unsigned int uiNumKeys, unsigned int& uiLastIdx, unsigned char ucSize);

	NiFloatKey* GetKeyAt(unsigned int uiIndex, unsigned char ucSize)
	{
		return (NiFloatKey*)((char*)this + uiIndex * ucSize);
	}

	float m_fValue;
};

typedef void (*NiFloatKeyInterpFunction)(float fTime, NiFloatKey* pkKey0, NiFloatKey* pkKey1, float* pfResult);
extern NiFloatKeyInterpFunction NiAnimationKey_ms_interps[];

float NiFloatKey::GenInterp(float fTime, NiFloatKey* pkKeys, NiAnimationKey::KeyType eType, unsigned int uiNumKeys, unsigned int& uiLastIdx, unsigned char ucSize)
{
	if (uiNumKeys == 1 || fTime == -FLT_MAX)
		return pkKeys->m_fValue;

	unsigned int uiLastKey = uiNumKeys - 1;
	unsigned int uiLast = uiLastIdx;
	float fTime0 = pkKeys->GetKeyAt(uiLast, ucSize)->m_fTime;
	if (fTime < fTime0) {
		uiLast = 0;
		fTime0 = pkKeys->m_fTime;
	}

	unsigned int uiNext = uiLast + 1;
	float fTime1 = 0.0f;
	while (uiNext <= uiLastKey) {
		fTime1 = pkKeys->GetKeyAt(uiNext, ucSize)->m_fTime;
		if (fTime <= fTime1)
			break;
		fTime0 = fTime1;
		++uiNext;
		++uiLast;
	}

	float fReturn;
	if (uiNext < uiNumKeys) {
		float fNormTime = (fTime - fTime0) / (fTime1 - fTime0);
		NiAnimationKey_ms_interps[eType](fNormTime, pkKeys->GetKeyAt(uiLast, ucSize), pkKeys->GetKeyAt(uiNext, ucSize), &fReturn);
	} else {
		fReturn = pkKeys->GetKeyAt(uiLast, ucSize)->m_fValue;
	}
	uiLastIdx = uiLast;
	return fReturn;
}

// @f4 0x141c2d3a0  gamebryo/corelibs/nianimation/NiFloatKey.cpp:123
struct KeyF { float time; float value; };
float NiFloatKey_GenInterp(unsigned lo, const char* table, int a, unsigned count, unsigned* tmp, uint8_t stride);
extern float NiFloatKey_ms_fDefault;

float NiFloatKey_GenInterpDefault(float fTime, const char* pkKeys, int eType, unsigned count, uint8_t ucSize)
{
    if (count != 0) {
        const KeyF* first = (const KeyF*)pkKeys;
        if (fTime < first->time)
            return first->value;
        unsigned last = (count - 1) * ucSize;
        const KeyF* end = (const KeyF*)(pkKeys + last);
        if (fTime > end->time)
            return end->value;
        unsigned tmp = 0;
        return NiFloatKey_GenInterp(last, pkKeys, eType, count, &tmp, ucSize);
    }
    return NiFloatKey_ms_fDefault;
}
