// Functions of bshavok/bhkQuadOrientationController in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_bhkQuadOrientationController
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"
#include "Setting.h"
#include "shared/CFilter.h"
#include "types/bhkICharOrientationController.h"

// @f4 0x141e173f0  bshavok/bhkQuadOrientationController.cpp:539
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_bhkQuadOrientationController

extern Setting bUseCastFromOffset; // bUseCastFromOffset:Havok
extern float bhkCharacterController_fMoveLimitMass; // collector size (src: PC_PDB_2019 0x141e173f0)

class bhkWorld;

// src: PDB 1.10.155 (enumerator values measured from the compare in this function)
struct hknpCharacterState
{
	enum hknpCharacterStateType
	{
		HKNP_CHARACTER_STATE_5 = 5
	};
};

// src: PDB 1.10.155 (getState)
class hknpCharacterContext
{
public:
	hknpCharacterState::hknpCharacterStateType getState() const;

	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t m_stateManager;
	uint64_t unk20;
	uint64_t unk28;
	uint64_t unk30;
	uint64_t unk38;
	uint64_t unk40;
	uint64_t unk48;
	uint64_t unk50;
	uint64_t unk58;
};


// src: PDB 1.10.155 (members, the filter data defaults)
struct hknpQueryFilterData
{
	hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}

	unsigned short m_materialId;
	uint16_t unk02;
	unsigned int m_collisionFilterInfo;
	unsigned __int64 m_userData;
};

struct hknpCollisionFilter;

// src: PDB 1.10.155 (members)
struct hknpCollisionQuery
{
	hknpCollisionQuery()
	{
		m_filter = 0;
		m_levelOfDetail = 0;
	}

	hknpCollisionFilter* m_filter;
	hknpQueryFilterData m_filterData;
	unsigned char m_levelOfDetail;
	uint8_t unk19;
	uint16_t unk1a;
	uint32_t unk1c;
};

// src: PDB 1.10.155 (base, members)
struct hknpRayCastQuery : public hknpCollisionQuery
{
	hknpRayCastQuery() : m_flags(0) {}

	// Havok's hkcdRay::setOriginDirection + hkcdRay::setEndPoints
	__forceinline void setOriginDirection(hkVector4fParameter origin, hkVector4fParameter direction, hkSimdFloat32Parameter fraction)
	{
		hkVector4f dir;
		dir.setXYZ_W(direction, fraction);
		hkVector4f invDirection;
		hkVector4f zero;
		zero.setZero();
		dir.zeroIfTrue(dir.equalZero());
		m_ray.m_origin = origin;
		// Q14: keep the input direction and refine the reciprocal in its destination.
		const hkVector4f rayDirection = dir;
		const __m128 isZero = _mm_cmpeq_ps(zero.m_quad, dir.m_quad);
		const int directionMask = _mm_movemask_ps(_mm_cmple_ps(zero.m_quad, dir.m_quad)) & 7;
		invDirection.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(rayDirection);
		const __m128i signs = _mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(dir.m_quad), 31), 31);
		const __m128 huge = _mm_xor_ps(_mm_set1_ps(3.40282e+38f), _mm_castsi128_ps(signs));
		invDirection.m_quad = _mm_or_ps(_mm_and_ps(isZero, huge), _mm_andnot_ps(isZero, invDirection.m_quad));
		invDirection.setInt24W(directionMask);
		m_ray.m_direction = dir;
		m_ray.m_invDirection = invDirection;
	}

	__forceinline void setStartEnd(hkVector4fParameter aStart, hkVector4fParameter aEnd)
	{
		hkVector4f direction;
		direction.setSub(aEnd, aStart);
		setOriginDirection(aStart, direction, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
	}

	hkcdRay m_ray;
	unsigned int m_flags;
	uint32_t unk54;
	uint64_t unk58;
};

// src: PDB 1.10.155 (members)
struct hknpBodyId
{
	hknpBodyId() : m_serialAndIndex(0x7fffffff) {}
	uint32_t m_serialAndIndex;
};

// src: PDB 1.10.155 (members)
struct hknpMaterialId
{
	hknpMaterialId() : m_value(0xffff) {}
	uint16_t m_value;
};

// src: PDB 1.10.155 (members)
struct BodyInfo
{
	void clear()
	{
		m_bodyId = hknpBodyId();
		m_shapeKey = 0xffffffff;
		m_shapeMaterialId = hknpMaterialId();
		m_shapeCollisionFilterInfo = 0;
		m_shapeUserData = 0;
	}

	hknpBodyId m_bodyId;
	hknpMaterialId m_shapeMaterialId;
	uint16_t unk06;
	uint32_t m_shapeKey;
	uint32_t m_shapeCollisionFilterInfo;
	uint64_t m_shapeUserData;
};

// src: PDB 1.10.155 (members)
struct hknpCollisionResult
{
	hknpCollisionResult()
	{
		hkVector4f zero;
		zero.setZero();
		m_position = zero;
		m_hitResult = 0;
		m_normal = zero;
		m_fraction = 3.40282e+38f;
		m_queryBodyInfo.clear();
		m_hitBodyInfo.clear();
	}

	hkVector4f m_position;
	hkVector4f m_normal;
	float m_fraction;
	uint32_t m_queryType;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	uint64_t m_hitResult;
};

// src: PDB 1.10.155 (base, virtual destructor, members)
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	virtual ~hknpCollisionQueryCollector() {}

	uint32_t m_hints;
	uint32_t unk0c;
	hkSimdFloat32 m_earlyOutThreshold;
};

// src: PDB 1.10.155 (base, members)
class hknpClosestHitCollector : public hknpCollisionQueryCollector
{
public:
	virtual ~hknpClosestHitCollector() {}

	hknpCollisionResult m_hit;
	bool m_hasHit;
};

class hknpBSWorld : public hkReferencedObject
{
};

// src: PDB 1.10.155 (members, the collector setter)
class bhkPickData
{
public:
	bhkPickData() : CustomCollideLayers(0), IncrementPickTime(true), AllowFailedPicks(true), bPickFailed(false) {}

	void SetClosestCollector(hknpCollisionQueryCollector* apCollector)
	{
		pnpCollector = apCollector;
		eCollectorType = 1;
	}

	hknpRayCastQuery npCastQuery;
	hknpCollisionResult npResult;
	hkRefPtr<const hknpBSWorld> spCastWorld;
	unsigned __int64 CustomCollideLayers;
	hknpCollisionQueryCollector* pnpCollector;
	int eCollectorType;
	bool IncrementPickTime;
	bool AllowFailedPicks;
	bool bPickFailed;
};

// src: PDB 1.10.155 (PickObject)
class bhkWorld
{
public:
	bool PickObject(bhkPickData& arPickData);
};

namespace
{
	// src: PDB 1.10.155 (base, members, the constructor)
	class hknpBSQuadOrientationCollector : public hknpClosestHitCollector
	{
	public:
		hknpBSQuadOrientationCollector(bhkWorld& arWorld, float afSize);

		bhkWorld* pWorld;
		float fSize;
	};
}

// src: PDB 1.10.155 (virtual slots by offset, GetCollisionFilterInfo)
class bhkNPCollisionObject
{
public:
	virtual ~bhkNPCollisionObject();
	virtual void VSlot01();
	virtual void VSlot02();
	virtual void VSlot03();
	virtual void VSlot04();
	virtual void VSlot05();
	virtual void VSlot06();
	virtual void VSlot07();
	virtual void VSlot08();
	virtual void VSlot09();
	virtual void VSlot10();
	virtual void VSlot11();
	virtual void VSlot12();
	virtual void VSlot13();
	virtual void VSlot14();
	virtual void VSlot15();
	virtual void VSlot16();
	virtual void VSlot17();
	virtual void VSlot18();
	virtual void VSlot19();
	virtual void VSlot20();
	virtual void VSlot21();
	virtual void VSlot22();
	virtual void VSlot23();
	virtual void VSlot24();
	virtual void VSlot25();
	virtual void VSlot26();
	virtual void VSlot27();
	virtual void VSlot28();
	virtual void VSlot29();
	virtual void VSlot30();
	virtual void VSlot31();
	virtual void VSlot32();
	virtual void VSlot33();
	virtual void VSlot34();
	virtual void VSlot35();
	virtual void VSlot36();
	virtual void VSlot37();
	virtual void VSlot38();
	virtual void VSlot39();
	virtual void VSlot40();
	virtual void VSlot41();
	virtual void VSlot42();
	virtual void VSlot43();
	virtual void VSlot44();
	virtual void VSlot45();
	virtual void VSlot46();
	virtual void VSlot47();
	virtual void VSlot48();
	virtual float GetKeepDistance() const;
	virtual void VSlot50();
	virtual void VSlot51();
	virtual void VSlot52();
	virtual void VSlot53();
	virtual void VSlot54();
	virtual void GetTransform(hkTransformf& arTransform) const;
	virtual void VSlot56();
	virtual void VSlot57();
	virtual void VSlot58();
	virtual void VSlot59();
	virtual void VSlot60();
	virtual void VSlot61();
	virtual void VSlot62();
	virtual void VSlot63();
	virtual bhkWorld* GetWorld() const;

	CFilter GetCollisionFilterInfo() const;
};

// src: PDB 1.10.155 (members used here)
class bhkCharacterController : public bhkNPCollisionObject
{
public:
	uint64_t unk008[83];
	hknpCharacterContext Context;
	unsigned int iFlags;
};


// Q14: share the X and Y masks when reading the paired support. This follows
// hkVector4f::getComponent(int) in the shared hkPlanarPrelude.h.
static __forceinline hkSimdFloat32 supportComponent(const hkQuadFloat32& raw, hkVector4fComparisonParameter mask)
{
	hkVector4f selected;
	selected.m_quad = raw;
	selected.zeroIfFalse(mask);
	__m128 value = selected.m_quad;
	__m128 shuffle = _mm_shuffle_ps(value, value, _MM_SHUFFLE(1, 0, 3, 2));
	value = _mm_or_ps(value, shuffle);
	shuffle = _mm_shuffle_ps(value, value, _MM_SHUFFLE(2, 3, 0, 1));
	return hkSimdFloat32::convert(_mm_or_ps(value, shuffle));
}

// src: PDB 1.10.155 (base, members)
class bhkQuadOrientationController : public bhkICharOrientationController
{
private:
	bool FindSupportPoint(bhkCharacterController& arCharCon, unsigned int aiSupportIdx, const hkVector4f& arContact, hkVector4f& arPos);

	hkVector4f SupportQueryPosA_WS[4];
	hkVector4f SupportQueryPosA_BS[4];
	hkVector4f SupportHeight[4];
	unsigned int SupportHeightCount[4];
};

// src: PC_PDB_2019 0x141e173f0
bool bhkQuadOrientationController::FindSupportPoint(bhkCharacterController& arCharCon, unsigned int aiSupportIdx, const hkVector4f& arContact, hkVector4f& arPos)
{
	bool bResult = false;
	bhkWorld* pWorld = arCharCon.GetWorld();
	if (pWorld)
	{
		bhkPickData pickRes;
		hknpBSQuadOrientationCollector collector(*pWorld, bhkCharacterController_fMoveLimitMass);
		pickRes.SetClosestCollector(&collector);

		arPos = SupportQueryPosA_WS[aiSupportIdx];
		if (arContact.getComponent(2) != 1.175494351e-38f && bUseCastFromOffset.uValue.b)
		{
			// Q14: take the paired position by value so both coordinates use the same load.
			hkVector4f otherPos;
			if ((aiSupportIdx & 1) == 0)
				otherPos = SupportQueryPosA_WS[aiSupportIdx + 1];
			else
				otherPos = SupportQueryPosA_WS[aiSupportIdx - 1];

			hkVector4fComparison xMask;
			xMask.set<hkVector4ComparisonMask::MASK_X>();
			hkVector4fComparison yMask;
			yMask.set<hkVector4ComparisonMask::MASK_Y>();

			float fDeltaX;
			float fDeltaY;
			if (arPos.getComponent(0) > supportComponent(otherPos.m_quad, xMask))
			{
				fDeltaY = arPos.getComponent(1) - supportComponent(otherPos.m_quad, yMask);
				fDeltaX = arPos.getComponent(0) - supportComponent(otherPos.m_quad, xMask);
			}
			else if (arPos.getComponent(0) < supportComponent(otherPos.m_quad, xMask))
			{
				fDeltaY = supportComponent(otherPos.m_quad, yMask) - arPos.getComponent(1);
				fDeltaX = supportComponent(otherPos.m_quad, xMask) - arPos.getComponent(0);
			}
			else if (arPos.getComponent(1) > supportComponent(otherPos.m_quad, yMask))
			{
				fDeltaY = arPos.getComponent(1) - supportComponent(otherPos.m_quad, yMask);
				fDeltaX = arPos.getComponent(0) - supportComponent(otherPos.m_quad, xMask);
			}
			else
			{
				fDeltaY = supportComponent(otherPos.m_quad, yMask) - arPos.getComponent(1);
				fDeltaX = supportComponent(otherPos.m_quad, xMask) - arPos.getComponent(0);
			}

			float fSlope;
			if (fDeltaX != 0.0f)
				fSlope = fDeltaY / fDeltaX;
			else
				fSlope = 0.0f;
			float fPerpSlope;
			if (fDeltaY != 0.0f)
				fPerpSlope = -(fDeltaX / fDeltaY);
			else
				fPerpSlope = 0.0f;
			float fPosX;
			fPosX = arPos.getComponent(0);
			float fContactX = arContact.getComponent(0);
			float fPosY = arPos.getComponent(1);
			float fContactY = arContact.getComponent(1);
			float fSlopeDiff = fPerpSlope - fSlope;
			float fContactSlopeTerm = -(fSlope * fContactX);
			float fX = (fSlopeDiff != 0.0f) ? (fContactSlopeTerm + fContactY + fPerpSlope * fPosX - fPosY) / fSlopeDiff : 0.0f;
			float fY = fSlope * fX - fSlope * fContactX + fContactY;

			hkVector4f newPos;
			newPos.set(fX, fY, arPos.getComponent(2));
			arPos.setXYZ(newPos);
		}

		hkVector4f castStart;
		castStart = arPos;
		hkTransformf curTransf;
		arCharCon.GetTransform(curTransf);
		hkVector4f castDir;
		castDir.setRotatedDir(curTransf.getRotation(), hkVector4f::getConstant<HK_QUADREAL_0010>());
		float fCastLength = (arCharCon.Context.getState() == hknpCharacterState::HKNP_CHARACTER_STATE_5) ? -0.3f : -2.5f;
		hkVector4f castEnd;
		castEnd.setAddMul(castStart, castDir, fCastLength);
		pickRes.npCastQuery.setStartEnd(castStart, castEnd);

		CFilter iflt = arCharCon.GetCollisionFilterInfo();
		pickRes.npCastQuery.m_filterData.m_collisionFilterInfo = iflt.uiFilter;

		bool bQueriesDisabled = (arCharCon.iFlags >> 18) & 1;
		if (!bQueriesDisabled)
		{
			bResult = pWorld->PickObject(pickRes);
			if (bResult)
			{
				arPos = collector.m_hit.m_position;
				arPos.addMul(castDir, arCharCon.GetKeepDistance());
			}
		}
	}
	return bResult;
}
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
