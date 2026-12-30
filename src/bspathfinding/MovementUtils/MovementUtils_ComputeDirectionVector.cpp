#include "f4_common.h"
#include "NiMatrix3.h"
#include <xmmintrin.h>
#include <math.h>
#include <atomic>

// src: PC_PDB_2019 0x1424ea800 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, the layouts of the stand-in types; untouched ranges are gaps named by their offset)

namespace DirectX
{
	// src: PC_PDB_2019 0x14018a1b0 (XMScalarSinCos)
	void XMScalarSinCos(float* pfSin, float* pfCos, float fAngle);
}

extern const __m128 DirectX_g_XMNegateX;
extern const __m128 DirectX_g_XMIdentityR2;
extern NiPoint3 NiPoint3_UNIT_Y;

// src: PC_PDB_2019 0x140187f70 (MakeZRotation), 0x14013e380 (the matrix product);
// src: PDB 1.10.155 (the rotation method, the matrix product and the point product with their parameters)
inline void NiMatrix3::MakeZRotation(float fAngle)
{
	float fSin;
	float fCos;
	DirectX::XMScalarSinCos(&fSin, &fCos, -fAngle);
	__m128 vSin = _mm_set_ss(fSin);
	__m128 vCos = _mm_set_ss(fCos);
	vCos = _mm_unpacklo_ps(vCos, vSin);
	__m128 rows[2];
	rows[0] = vCos;
	rows[1] = _mm_mul_ps(_mm_shuffle_ps(vCos, vCos, _MM_SHUFFLE(3, 2, 0, 1)), DirectX_g_XMNegateX);
	memcpy(m_pEntry, rows, sizeof(rows));
	std::atomic_signal_fence(std::memory_order_seq_cst);
	_mm_store_ps(m_pEntry[2].m_pt, DirectX_g_XMIdentityR2);
}

inline NiMatrix3 NiMatrix3::operator*(const NiMatrix3& mat) const
{
	NiMatrix3 result;
	__m128 m0 = _mm_load_ps(mat.m_pEntry[0].m_pt);
	__m128 m1 = _mm_load_ps(mat.m_pEntry[1].m_pt);
	__m128 t0 = _mm_load_ps(m_pEntry[0].m_pt);
	__m128 t1 = _mm_load_ps(m_pEntry[1].m_pt);
	__m128 t2 = _mm_load_ps(m_pEntry[2].m_pt);
	const __m128& r0x = _mm_mul_ps(_mm_shuffle_ps(m0, m0, _MM_SHUFFLE(0, 0, 0, 0)), t0);
	const __m128& r0y = _mm_mul_ps(_mm_shuffle_ps(m0, m0, _MM_SHUFFLE(1, 1, 1, 1)), t1);
	const __m128& r0z = _mm_mul_ps(_mm_shuffle_ps(m0, m0, _MM_SHUFFLE(2, 2, 2, 2)), t2);
	__m128 r0 = _mm_add_ps(_mm_add_ps(r0y, r0x), r0z);
	__m128 r1 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(m1, m1, _MM_SHUFFLE(1, 1, 1, 1)), t1), _mm_mul_ps(_mm_shuffle_ps(m1, m1, _MM_SHUFFLE(0, 0, 0, 0)), t0)), _mm_mul_ps(_mm_shuffle_ps(m1, m1, _MM_SHUFFLE(2, 2, 2, 2)), t2));
	__m128 r2 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(_mm_load_ps(mat.m_pEntry[2].m_pt), _mm_load_ps(mat.m_pEntry[2].m_pt), _MM_SHUFFLE(1, 1, 1, 1)), t1), _mm_mul_ps(_mm_shuffle_ps(_mm_load_ps(mat.m_pEntry[2].m_pt), _mm_load_ps(mat.m_pEntry[2].m_pt), _MM_SHUFFLE(0, 0, 0, 0)), t0)), _mm_mul_ps(_mm_shuffle_ps(_mm_load_ps(mat.m_pEntry[2].m_pt), _mm_load_ps(mat.m_pEntry[2].m_pt), _MM_SHUFFLE(2, 2, 2, 2)), t2));
	_mm_store_ps(result.m_pEntry[0].m_pt, r0);
	_mm_store_ps(result.m_pEntry[1].m_pt, r1);
	_mm_store_ps(result.m_pEntry[2].m_pt, r2);
	return result;
}

namespace MovementUtils
{
	// src: PC_PDB_2019 0x1424e9d80 (ComputeRotationFromEulerAngles)
	void ComputeRotationFromEulerAngles(float afZAngle, float afXAngle, float afYAngle, NiMatrix3& arOutRotation);

// src: PC_PDB_2019 0x1424ea800
void ComputeDirectionVector(const NiPoint3& arActorEuler, const NiPoint3& arActorMovementEuler, NiPoint3& arRetVector,
							bool abHeadingOnly)
{
	if (arActorEuler.x == 0.0f && arActorEuler.y == 0.0f && arActorMovementEuler.x == 0.0f &&
		arActorMovementEuler.y == 0.0f)
	{
		float fAngle = arActorEuler.z + arActorMovementEuler.z; // Q14: the summed heading angle kept for the sine and cosine calls (the PDB lists no such local)
		arRetVector.x = sinf(fAngle);
		arRetVector.y = cosf(fAngle);
		arRetVector.z = 0.0f;
	}
	else
	{
		NiMatrix3 movementRot;
		NiMatrix3 actorRot;
		if (abHeadingOnly)
		{
			actorRot.MakeZRotation(arActorEuler.z);
		}
		else
		{
			ComputeRotationFromEulerAngles(arActorEuler.z, arActorEuler.x, arActorEuler.y, actorRot);
		}
		ComputeRotationFromEulerAngles(arActorMovementEuler.z, arActorMovementEuler.x, arActorMovementEuler.y,
									   movementRot);
		NiPoint3 kResult = actorRot * movementRot * NiPoint3_UNIT_Y;
		arRetVector.x = kResult.x;
		(&arRetVector.z)[0] = kResult.z;
		(&arRetVector.y)[0] = kResult.y;
	}
}
}
