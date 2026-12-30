#include "shared/hclOperator.h"
// src: PC_PDB_2019 0x141e5aa00
#define HK_DISABLE_MATH_CONSTRUCTORS
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hclSkinOperatorCpu[64]; }
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclSkinOperatorCpu
#define g_vectorfConstants str_BroadphaseExit
#include "hkPlanarPrelude.h"
extern "C" { extern const hkQuadFloat32 xmm_3b8080813b8080813b8080813b808081; }
#include "havok_base.h"


class hclSkinOperator : public hclOperator
{
public:
	struct BoneInfluence
	{
		hkUint8 m_boneIndex;
		hkUint8 m_weight;
	};
};

struct hclDualQuaternion
{
	hkVector4f m_nondual;
	hkVector4f m_dual;
};

class SimdSkinOutput
{
public:
	static __forceinline void transformDirection(const hkVector4f& vIn, const hkQuaternionf q, hkVector4f& vOut)
	{
		hkVector4f qxv; qxv.setCross(q.m_vec, vIn);
		hkVector4f uv; uv.setAddMul(qxv, vIn, q.m_vec.getComponent(3));
		hkVector4f uuv;
		uuv.setCross(q.m_vec, uv);
		vOut.setAddMul(vIn, uuv, hkSimdFloat32::getConstant<HK_QUADREAL_2>());	}
	static __forceinline void storeBlend(void* ptr, const hkVector4f& vec)
	{
		*static_cast<hkVector4f*>(ptr) = vec;
	}
};

class FloatSkinOutput
{
public:
	static __forceinline void transformDirection(const hkVector4f& vIn, const hkQuaternionf& q, hkVector4f& vOut)
	{
		hkVector4f qxv; qxv.setCross(q.m_vec, vIn);
		hkVector4f uv; uv.setAddMul(qxv, vIn, q.m_vec.getComponent(3));
		hkVector4f uuv;
		uuv.setCross(q.m_vec, uv);
		vOut.setAddMul(vIn, uuv, hkSimdFloat32::getConstant<HK_QUADREAL_2>());
	}
	static __forceinline void storeBlend(void* ptr, const hkVector4f& vec)
	{
		vec.store<3, HK_IO_BYTE_ALIGNED>(static_cast<hkReal*>(ptr));
	}
};

class EmptySkinInputOutput
{
public:
	static __forceinline void transformDirection(const hkVector4f&, const hkQuaternionf&, hkVector4f&) {}
	static __forceinline void storeBlend(void*, const hkVector4f&) {}
};

class DualQuaternionSkinning
{
public:
	template<class PosOut, class NormOut, class TanOut, class BitanOut>
	static void skinVertex(
		const hkUint16& numEntries,
		const hclSkinOperator::BoneInfluence* __restrict& influences,
		const void* __restrict bones,
		const hkVector4f& posIn,
		const hkVector4f& normIn,
		const hkVector4f& tanIn,
		const hkVector4f& bitanIn,
		void* __restrict posOut,
		void* __restrict normOut,
		void* __restrict tanOut,
		void* __restrict bitanOut);
};

template<class PosOut, class NormOut, class TanOut, class BitanOut>
void DualQuaternionSkinning::skinVertex(
	const hkUint16& numEntries, const hclSkinOperator::BoneInfluence* __restrict& inf,
	const void* __restrict bones, const hkVector4f& Pin, const hkVector4f& Nin,
	const hkVector4f& Tin, const hkVector4f& Bin, void* __restrict Pout,
	void* __restrict Nout, void* __restrict Tout, void* __restrict Bout)
{
	const hkSimdFloat32 inv255 = hkSimdFloat32::convert(xmm_3b8080813b8080813b8080813b808081);
	const hclDualQuaternion* dqBones = static_cast<const hclDualQuaternion*>(bones);
	hkVector4f nondual; nondual.setZero(); hkVector4f dual; dual.setZero();
	switch (numEntries) {
	case 1: nondual = dqBones[inf->m_boneIndex].m_nondual; dual = dqBones[inf->m_boneIndex].m_dual; inf++; break;
	case 2: { const hclDualQuaternion& dq0 = dqBones[inf->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf0 = inf++; const hclDualQuaternion& dq1 = dqBones[inf->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf1 = inf++; hkVector4f w0; w0.setAll(hkFloat32(inf0->m_weight)); hkVector4f w1; w1.setAll(hkFloat32(inf1->m_weight)); w0.mul(inv255); w1.mul(inv255); hkVector4f n0; n0.setMul(dq0.m_nondual, w0); hkVector4f d0; d0.setMul(dq0.m_dual, w0); nondual.setAddMul(n0, dq1.m_nondual, w1); dual.setAddMul(d0, dq1.m_dual, w1); const hkSimdFloat32 invLen = nondual.lengthInverse<4, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(); nondual.mul(invLen); dual.mul(invLen); break; }
	case 3: { const hclDualQuaternion& dq0 = dqBones[inf->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf0 = inf++; const hclDualQuaternion& dq1 = dqBones[inf->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf1 = inf++; const hclDualQuaternion& dq2 = dqBones[inf->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf2 = inf++; hkVector4f w0; w0.setAll(hkFloat32(inf0->m_weight)); hkVector4f w1; w1.setAll(hkFloat32(inf1->m_weight)); hkVector4f w2; w2.setAll(hkFloat32(inf2->m_weight)); w0.mul(inv255); w1.mul(inv255); w2.mul(inv255); hkVector4f n0; n0.setMul(dq0.m_nondual, w0); hkVector4f d0; d0.setMul(dq0.m_dual, w0); nondual.setAddMul(n0, dq1.m_nondual, w1); dual.setAddMul(d0, dq1.m_dual, w1); nondual.addMul(dq2.m_nondual, w2); dual.addMul(dq2.m_dual, w2); const hkSimdFloat32 invLen = nondual.lengthInverse<4, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(); nondual.mul(invLen); dual.mul(invLen); break; }
	case 4: { const hclDualQuaternion& dq0 = dqBones[inf->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf0 = inf++; const hclDualQuaternion& dq1 = dqBones[inf->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf1 = inf++; const hclDualQuaternion& dq2 = dqBones[inf->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf2 = inf++; const hclDualQuaternion& dq3 = dqBones[inf->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf3 = inf++; hkVector4f w0; w0.setAll(hkFloat32(inf0->m_weight)); hkVector4f w1; w1.setAll(hkFloat32(inf1->m_weight)); hkVector4f w2; w2.setAll(hkFloat32(inf2->m_weight)); hkVector4f w3; w3.setAll(hkFloat32(inf3->m_weight)); w0.mul(inv255); w1.mul(inv255); w2.mul(inv255); w3.mul(inv255); hkVector4f n0; n0.setMul(dq0.m_nondual, w0); nondual.setAddMul(n0, dq1.m_nondual, w1); nondual.addMul(dq2.m_nondual, w2); nondual.addMul(dq3.m_nondual, w3); hkVector4f d0; d0.setMul(dq0.m_dual, w0); dual.setAddMul(d0, dq1.m_dual, w1); dual.addMul(dq2.m_dual, w2); dual.addMul(dq3.m_dual, w3); const hkSimdFloat32 invLen = nondual.lengthInverse<4, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(); nondual.mul(invLen); dual.mul(invLen); break; }
	}
	hkQuaternionf q; q.m_vec = nondual; hkVector4f& nondual2 = q.m_vec; hkVector4f& dual2 = dual;
	hkVector4f posT, normT, tanT, bitanT;
	PosOut::transformDirection(Pin, q, posT); NormOut::transformDirection(Nin, q, normT);
	TanOut::transformDirection(Tin, q, tanT); BitanOut::transformDirection(Bin, q, bitanT);
	hkVector4f t; t.setCross(nondual2, dual2); t.subMul(nondual2, dual2.getComponent(3)); t.addMul(dual2, nondual2.getComponent(3));
	posT.addMul(t, hkSimdFloat32::getConstant<HK_QUADREAL_2>());
	PosOut::storeBlend(Pout, posT); NormOut::storeBlend(Nout, normT); TanOut::storeBlend(Tout, tanT); BitanOut::storeBlend(Bout, bitanT);
}
template void DualQuaternionSkinning::skinVertex<SimdSkinOutput, SimdSkinOutput, FloatSkinOutput, EmptySkinInputOutput>(
	const hkUint16&, const hclSkinOperator::BoneInfluence* __restrict&, const void* __restrict,
	const hkVector4f&, const hkVector4f&, const hkVector4f&, const hkVector4f&,
	void* __restrict, void* __restrict, void* __restrict, void* __restrict);
