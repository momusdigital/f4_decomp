#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include <DirectXMath.h>
#include <xmmintrin.h>
#include "NiRefObject.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "NiExtraData.h"
#include "types/NiNode.h"
#include "types/NiTimeController.h"
#include "NiAVObject.h"

namespace BSContainer
{
	enum ForEachResult
	{
		Stop = 0,
		Continue = 1
	};
}



// Loads a matrix row into a vector register.
inline DirectX::XMVECTOR LoadRow(const NiPoint4 arRow) { return _mm_load_ps(arRow.m_pt); }

NiMatrix3& NiMatrix3::Transpose(NiMatrix3& arTrans) const
{
    __m128 vRow0 = LoadRow(m_pEntry[0]);
    __m128 vRow1 = LoadRow(m_pEntry[1]);
    __m128 vRow2 = LoadRow(m_pEntry[2]);
    __m128 vRow3 = DirectX::g_XMIdentityR3;
    _MM_TRANSPOSE4_PS(vRow0, vRow1, vRow2, vRow3);
    _mm_store_ps(arTrans.m_pEntry[0].m_pt, vRow0);
    _mm_store_ps(arTrans.m_pEntry[1].m_pt, vRow1);
    _mm_store_ps(arTrans.m_pEntry[2].m_pt, vRow2);
    return arTrans;
}

// Q14: statement order chosen for this caller. The standalone copy (0x14013e380) keeps its stores to the end, so its
// own source is written differently.
NiMatrix3 NiMatrix3::operator*(const NiMatrix3& mat) const
{
	NiMatrix3 result;
	DirectX::XMVECTOR vMatRow0 = _mm_load_ps(mat.m_pEntry[0].m_pt);
	DirectX::XMVECTOR vMatRow1 = _mm_load_ps(mat.m_pEntry[1].m_pt);
	DirectX::XMVECTOR vRow0 = _mm_load_ps(m_pEntry[0].m_pt);
	DirectX::XMVECTOR vRow1 = _mm_load_ps(m_pEntry[1].m_pt);
	DirectX::XMVECTOR vRow2 = _mm_load_ps(m_pEntry[2].m_pt);
	const DirectX::XMVECTOR& vX = _mm_mul_ps(_mm_shuffle_ps(vMatRow0, vMatRow0, 0), vRow0);
	DirectX::XMVECTOR vResult0 = _mm_add_ps(vX, _mm_mul_ps(_mm_shuffle_ps(vMatRow0, vMatRow0, 85), vRow1));
	vResult0 = _mm_add_ps(vResult0, _mm_mul_ps(_mm_shuffle_ps(vMatRow0, vMatRow0, 170), vRow2));
	_mm_store_ps(result.m_pEntry[0].m_pt, vResult0);
	DirectX::XMVECTOR vResult1 = _mm_mul_ps(_mm_shuffle_ps(vMatRow1, vMatRow1, 0), vRow0);
	vResult1 = _mm_add_ps(vResult1, _mm_mul_ps(_mm_shuffle_ps(vMatRow1, vMatRow1, 85), vRow1));
	vResult1 = _mm_add_ps(vResult1, _mm_mul_ps(_mm_shuffle_ps(vMatRow1, vMatRow1, 170), vRow2));
	_mm_store_ps(result.m_pEntry[1].m_pt, vResult1);
	DirectX::XMVECTOR vMatRow2 = _mm_load_ps(mat.m_pEntry[2].m_pt);
	DirectX::XMVECTOR vResult2 = _mm_mul_ps(_mm_shuffle_ps(vMatRow2, vMatRow2, 0), vRow0);
	vResult2 = _mm_add_ps(vResult2, _mm_mul_ps(_mm_shuffle_ps(vMatRow2, vMatRow2, 85), vRow1));
	vResult2 = _mm_add_ps(vResult2, _mm_mul_ps(_mm_shuffle_ps(vMatRow2, vMatRow2, 170), vRow2));
	_mm_store_ps(result.m_pEntry[2].m_pt, vResult2);
	return result;
}

// The particle visitor: makes each object's local rotation the parent's inverse rotation times the given one.
struct lambda_1b931a86bab5ae2777a1a22085aba727
{
	NiMatrix3* mat;
	NiMatrix3* matPI;

	BSContainer::ForEachResult operator()(NiAVObject* apObject);
};

// src: PC_PDB_2019 0x140735970
BSContainer::ForEachResult lambda_1b931a86bab5ae2777a1a22085aba727::operator()(NiAVObject* apObject)
{
	// Q14: the two restricted pointers are chosen for the order of the first loads. They promise only what holds here:
	// the parent link, the local rotation and both matrices do not overlap.
	const NiAVObject* __restrict pkObject = apObject;
	NiMatrix3* __restrict pkLocalRotate = &apObject->m_kLocal.m_Rotate;

	pkObject->m_pkParent->m_kWorld.m_Rotate.Transpose(*mat);
	*pkLocalRotate = *mat * *matPI;

	return BSContainer::Continue;
}
