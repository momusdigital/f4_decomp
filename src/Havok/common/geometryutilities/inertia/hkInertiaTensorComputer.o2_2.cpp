// Functions of Havok/common/geometryutilities/inertia/hkInertiaTensorComputer in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkInertiaTensorComputer
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkInertiaTensorComputer.h"
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hkInertiaTensorComputer[16*4]; }

// @f4 0x141768030  Havok/common/geometryutilities/inertia/hkInertiaTensorComputer.cpp:1002
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
// hkInertiaTensorComputer::shiftInertiaToCom  // src: PC_PDB_2019 0x141768030
// Written after the Havok 2014.1.0 SDK (Common/GeometryUtilities/Inertia/hkInertiaTensorComputer.h).
// Shifts an inertia tensor by the parallel-axis terms of a point mass at shift (to the inertia around the center of mass).
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkInertiaTensorComputer   // this unit's float comparison mask table, as the shared header asks
// src: Havok 2014.1.0 SDK, Common/Base/Math/Vector/Sse/hkSseVector4Comparison.inl: each unit holds its own
// hkVector4fComparison_maskToComparison table, declared HK_ALIGN16 (hkInt32 is int)



// src: Havok 2014.1.0 SDK, hkGeometryUtilities.lib (hkInertiaTensorComputer.obj): the .cpp is not shipped; the body
// follows its debug build (statement order, blocks, calls and variable names)
void __cdecl hkInertiaTensorComputer::shiftInertiaToCom( hkVector4Parameter shift, hkSimdRealParameter mass, hkMatrix3& inertia )
{
	hkVector4 diag;
	hkVector4 off_diag;

	// the diagonal: -mass * (y*y + z*z, x*x + z*z, x*x + y*y)
	{
		diag.setMul( shift, shift );
		hkVector4 dYXX; dYXX.setPermutation<hkVectorPermutation::YXXY>( diag );
		hkVector4 dZZY; dZZY.setPermutation<hkVectorPermutation::ZZYY>( diag );
		diag.setAdd( dYXX, dZZY );
		diag.mul( -mass );
		diag.zeroComponent<3>();
	}

	// the off-diagonal terms: mass * (x*y, y*z, z*x)
	{
		hkVector4 shiftYZX; shiftYZX.setPermutation<hkVectorPermutation::YZXW>( shift );
		off_diag.setMul( shift, shiftYZX );
		off_diag.mul( mass );
	}

	{
		hkVector4 perm; perm.setPermutation<hkVectorPermutation::XXZZ>( off_diag );
		hkVector4 col; col.setSelect<hkVector4ComparisonMask::MASK_XW>( diag, perm );
		inertia.getColumn<0>().add( col );
	}

	{
		hkVector4 perm; perm.setPermutation<hkVectorPermutation::XXYY>( off_diag );
		hkVector4 col; col.setSelect<hkVector4ComparisonMask::MASK_YW>( diag, perm );
		inertia.getColumn<1>().add( col );
	}

	{
		hkVector4 perm; perm.setPermutation<hkVectorPermutation::ZYZW>( off_diag );
		hkVector4 col; col.setSelect<hkVector4ComparisonMask::MASK_ZW>( diag, perm );
		inertia.getColumn<2>().add( col );
	}
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
