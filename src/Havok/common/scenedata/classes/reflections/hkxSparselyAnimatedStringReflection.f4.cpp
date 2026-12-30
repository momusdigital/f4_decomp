// Functions of Havok/common/scenedata/classes/reflections/hkxSparselyAnimatedStringReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141ab91a0
// Havok 2014.1 hkxSparselyAnimatedString.h
class __declspec(novtable) hkxSparselyAnimatedString : public hkReferencedObject
{
	public:
		virtual ~hkxSparselyAnimatedString();

		hkArray<hkStringPtr> m_strings;
		hkArray<float> m_times;
};

// src: PC_PDB_2019 0x141ab91a0
hkxSparselyAnimatedString::~hkxSparselyAnimatedString()
{
}
