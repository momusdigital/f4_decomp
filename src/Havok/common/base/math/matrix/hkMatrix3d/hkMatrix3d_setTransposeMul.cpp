#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"

template <typename FT> struct hkMatrix3UtilImpl
{
	static __forceinline void __cdecl _computeTransposeMul(const typename hkRealTypes<FT>::Matrix3& a, const typename hkRealTypes<FT>::Matrix3& b, typename hkRealTypes<FT>::Matrix3& out)
	{
		typename hkRealTypes<FT>::Vector c0, c1, c2;
		hkVector4UtilImpl<FT>::dot3_3vs3(a.template getColumn<0>(), b.template getColumn<0>(), a.template getColumn<1>(), b.template getColumn<0>(), a.template getColumn<2>(), b.template getColumn<0>(), c0);
		hkVector4UtilImpl<FT>::dot3_3vs3(a.template getColumn<0>(), b.template getColumn<1>(), a.template getColumn<1>(), b.template getColumn<1>(), a.template getColumn<2>(), b.template getColumn<1>(), c1);
		hkVector4UtilImpl<FT>::dot3_3vs3(a.template getColumn<0>(), b.template getColumn<2>(), a.template getColumn<1>(), b.template getColumn<2>(), a.template getColumn<2>(), b.template getColumn<2>(), c2);
		out.setCols(c0, c1, c2);
	}
};

// src: PC_PDB_2019 0x141ab1b60
void hkMatrix3d::setTransposeMul(const hkMatrix3d& a, const hkMatrix3d& b)
{
	hkMatrix3UtilImpl<hkDouble64>::_computeTransposeMul(a, b, *this);
}
