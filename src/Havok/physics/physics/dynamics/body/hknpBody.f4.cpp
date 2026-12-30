// Functions of Havok/physics/physics/dynamics/body/hknpBody in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "hkAabb16.h"
#include "shared/hkDiagonalizedMassProperties.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpCollisionQueryContext.h"
#include "shared/hknpQueryFilterData.h"
#include "shared/hknpShapeQueryInfo.h"
#include "hknpSolverInfo.h"
#include "types/hkBlockStreamAllocator.h"
#include "types/hkGeometry.h"
#include "types/hkLocalFrame.h"
#include "types/hkRefCountedProperties.h"
#include "types/hknpBodyIdBaseDiscriminant.h"

// @f4 0x1414db1e0  Havok/physics/physics/dynamics/body/hknpBody.cpp:28
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ??0hknpBodyCinfo@@QEAA@XZ
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Dynamics/Body/hknpBody.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> class hkBlockStream;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class Stream;
}
namespace hkcdGsk {
	struct Cache;
}
struct hknpAabbQuery;
struct hknpBodyCinfo;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpCollisionQueryCollector;
struct hknpMaterialIdBaseDiscriminant;
struct hknpMotionIdBaseDiscriminant;
struct hknpPointQuery;
struct hknpRayCastQuery;
struct hknpShapeCollector;
struct hknpShapeKeyMask;
class hknpShapeSignals;
struct hknpBodyCinfo
{
	hknpBodyCinfo();
	const hknpShape* m_shape;
	hknpBodyId m_reservedBodyId;
	hknpMotionId m_motionId;
	hknpBodyQualityId m_qualityId;
	hknpMaterialId m_materialId;
	unsigned int m_collisionFilterInfo;
	hknpCollisionFlags m_flags;
	float m_collisionLookAheadDistance;
	hkStringPtr m_name;
	unsigned __int64 m_userData;
	hkVector4f m_position;
	hkQuaternionf m_orientation;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	hkRefPtr<hkLocalFrame> m_localFrame;
};
struct hknpMotionIdBaseDiscriminant
{
};
struct hknpBodyQualityIdBaseDiscriminant
{
};
struct hknpMaterialIdBaseDiscriminant
{
};
hknpBodyCinfo::hknpBodyCinfo()
{
	m_shape = 0;
	m_reservedBodyId = hknpBodyId::invalid();
	m_motionId = hknpMotionId::invalid();
	m_qualityId = hknpBodyQualityId::invalid();
	m_materialId = hknpMaterialId(0);
	m_collisionFilterInfo = 0;
	m_flags.clear();
	m_spuFlags.clear();
	m_collisionLookAheadDistance = 0.0f;
	m_userData = 0;
	m_position.setZero();
	m_orientation.setIdentity();
	m_localFrame = 0;
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
