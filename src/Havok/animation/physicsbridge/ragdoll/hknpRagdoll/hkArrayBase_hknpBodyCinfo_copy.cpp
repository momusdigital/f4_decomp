// hkArrayBase<hknpBodyCinfo>::copy
// src: PC_PDB_2019 0x1418dde20
#include "f4_common.h"

#include "hkPlanarPrelude.h"
#include "types/hkLocalFrame.h"

class hknpShape;

struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyId>
{
};
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, hknpMotionId>
{
};
struct hknpBodyQualityId : hkHandle<hkUint8, 0xff, hknpBodyQualityId>
{
};
struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpCollisionFlags
{
	enum Enum
	{
		IS_STATIC = 1 << 0
	};
};
typedef hkFlags<hknpCollisionFlags::Enum, hkUint32> hknpCollisionFlagsT;

class hknpBody
{
public:
	enum SpuFlagsEnum
	{
		FORCE_NARROW_PHASE_PPU = 1 << 0
	};
};

struct hknpBodyCinfo
{
	const hknpShape* m_shape;                                   // 00
	hknpBodyId m_reservedBodyId;                                // 08
	hknpMotionId m_motionId;                                    // 0c
	hknpBodyQualityId m_qualityId;                              // 10
	hknpMaterialId m_materialId;                                // 12
	hkUint32 m_collisionFilterInfo;                             // 14
	hknpCollisionFlagsT m_flags;                                // 18
	hkReal m_collisionLookAheadDistance;                        // 1c
	hkStringPtr m_name;                                         // 20
	hkUint64 m_userData;                                        // 28
	hkVector4f m_position;                                      // 30
	hkQuaternionf m_orientation;                                // 40
	hkFlags<hknpBody::SpuFlagsEnum, hkUint8> m_spuFlags;        // 50
	hkRefPtr<hkLocalFrame> m_localFrame;                        // 58
};

template void __cdecl hkArrayBase<hknpBodyCinfo>::copy(hknpBodyCinfo* dst, const hknpBodyCinfo* src, int n);
