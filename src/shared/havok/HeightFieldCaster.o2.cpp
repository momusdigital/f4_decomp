// Functions of shared/havok/HeightFieldCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <cstdint>
#include "hknpCollisionTypes.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpMaterialIdBaseDiscriminant.h"

// @f4 0x140067af0  Havok/physics/physics/collide/query/collector/hknpFlippedGetClosestPointsQueryCollector.inl:38
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?addHit@hknpFlippedGetClosestPointsQueryCollector@@UEAAXAEBUhknpCollisionResult@@@Z
// unit:   -Zi -Wall -WX -O2 -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -YuAppPCH.h -Gd -TP
// source: Shared/Havok/HeightFieldCaster.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
class hknpCollisionQueryCollector;
struct hknpCollisionQueryType;
struct hknpCollisionResult;
class hknpFlippedGetClosestPointsQueryCollector;
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	virtual void reset() = 0;   // slot 2: real name, read from hknpClosestHitCollector's vtable in the exe (PDB names the overrides)
	virtual void addHit(hknpCollisionResult const & hit) = 0;
	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
};
class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
	virtual void addHit(hknpCollisionResult const & flippedHit);
	hknpCollisionQueryCollector* m_childCollector;
};
struct hknpCollisionQueryType
{
	enum Enum {};
};
struct hknpCollisionResult
{
	struct BodyInfo;
	struct BodyInfo
	{
		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hkPadSpu<unsigned int> m_shapeKey;
		hkPadSpu<unsigned int> m_shapeCollisionFilterInfo;
		hkPadSpu<unsigned __int64> m_shapeUserData;
	};
	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<float> m_fraction;
	hknpCollisionResult::BodyInfo m_queryBodyInfo;
	hknpCollisionResult::BodyInfo m_hitBodyInfo;
	hknpCollisionQueryType::Enum m_queryType;
	hkPadSpu<unsigned int> m_hitResult;
};
void hknpFlippedGetClosestPointsQueryCollector::addHit(hknpCollisionResult const & flippedHit)
{
	hkSimdFloat32 f = hkSimdFloat32::fromFloat(flippedHit.m_fraction);
	hknpCollisionResult hit = flippedHit;
	hit.m_position.setAddMul(flippedHit.m_position, flippedHit.m_normal, f);
	hit.m_normal.setNeg<3>(flippedHit.m_normal);
	hit.m_queryBodyInfo = flippedHit.m_hitBodyInfo;
	hit.m_hitBodyInfo = flippedHit.m_queryBodyInfo;
	m_childCollector->addHit(hit);
	m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
}
