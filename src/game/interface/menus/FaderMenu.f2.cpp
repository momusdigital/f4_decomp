// Functions of game/interface/menus/FaderMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x14126ee90  bscore/BSTOptional.h:275
class NiColorA
{
public:
	bool operator==(const NiColorA& arOther) const
	{
		if (r == arOther.r && g == arOther.g && b == arOther.b && a == arOther.a)
			return true;
		return false;
	}

	float r;
	float g;
	float b;
	float a;
};

// An optional value: aligned storage for one T and a flag saying whether it holds one.
template <class T>
class BSTOptional
{
public:
	bool HasValue() const { return hasValue; }
	T* GetPtr() { return reinterpret_cast<T*>(AlignedBuffer); }
	const T* GetPtr() const { return reinterpret_cast<const T*>(AlignedBuffer); }

	bool IsEqual(const T& arValue) const { return HasValue() && *GetPtr() == arValue; }
	bool SetValueIfDifferent(const T& arValue);

	__declspec(align(16)) char AlignedBuffer[sizeof(T)];
	bool hasValue;
};

// src: PC_PDB_2019 0x14126ee90
template <class T>
bool BSTOptional<T>::SetValueIfDifferent(const T& arValue)
{
	const bool bDifferent = !IsEqual(arValue);
	if (bDifferent)
	{
		if (HasValue())
		{
			*GetPtr() = arValue;
		}
		else
		{
			new (GetPtr()) T(arValue);
			hasValue = true;
		}
	}
	return bDifferent;
}

template bool BSTOptional<NiColorA>::SetValueIfDifferent(const NiColorA&);
