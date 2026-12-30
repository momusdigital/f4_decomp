// Functions of Havok/cloth/cloth/collide/shape/taperedcapsule/hclTaperedCapsuleShape in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclTaperedCapsuleShape
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hclShape.h"

class hkVector4f;
// @f4 0x141f8e660  Havok/cloth/cloth/collide/shape/taperedcapsule/hclTaperedCapsuleShape.cpp:192
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclTaperedCapsuleShape
#define HK_DISABLE_MATH_CONSTRUCTORS

extern const hkVector4f hclShape_s_kEpsilon;


class hclTaperedCapsuleShape : public hclShape
{
public:
	// src: PC_PDB_2019 0x141f8e660
	void getClosestPoint4(hkVector4f const* const P, hkVector4f const& particleRadii, uint16_t const* const particleIndices, hkVector4f* pointOnSurface, hkVector4f* normal, hkVector4f& signedDistance) const;

	hkVector4f m_small;
	hkVector4f m_big;
	hkVector4f m_coneApex;
	hkVector4f m_coneAxis;
	hkVector4f m_lVec;
	hkVector4f m_dVec;
	hkVector4f m_tanThetaVecNeg;
	float m_smallRadius;
	float m_bigRadius;
	float m_l;
	float m_d;
	float m_cosTheta;
	float m_sinTheta;
	float m_tanTheta;
	float m_tanThetaSqr;
    ~hclTaperedCapsuleShape() throw() {}
};

// src: PC_PDB_2019 0x141f8e660
void hclTaperedCapsuleShape::getClosestPoint4(hkVector4f const* const P, hkVector4f const& particleRadii, unsigned short const* const particleIndices, hkVector4f* pointOnSurface, hkVector4f* normal, hkVector4f& signedDistance) const
{
	hkVector4f v0; v0.setSub(P[0], m_coneApex);
	hkVector4f v1; v1.setSub(P[1], m_coneApex);
	hkVector4f v2; v2.setSub(P[2], m_coneApex);
	hkVector4f v3; v3.setSub(P[3], m_coneApex);

	hkVector4f projections;
	hkVector4fUtil::dot3_4vs4(v0, m_coneAxis, v1, m_coneAxis, v2, m_coneAxis, v3, m_coneAxis, projections);

	hkVector4f c0; c0.setCross(v0, m_coneAxis);
	hkVector4f c1; c1.setCross(v1, m_coneAxis);
	hkVector4f c2; c2.setCross(v2, m_coneAxis);
	hkVector4f c3; c3.setCross(v3, m_coneAxis);

	hkVector4f d0; d0.setCross(m_coneAxis, c0);
	hkVector4f d1; d1.setCross(m_coneAxis, c1);
	hkVector4f d2; d2.setCross(m_coneAxis, c2);
	hkVector4f d3; d3.setCross(m_coneAxis, c3);

	hkVector4f lengthsSquared;
	hkVector4f invLengths;
	hkVector4fUtil::dot3_4vs4(d0, d0, d1, d1, d2, d2, d3, d3, lengthsSquared);
	lengthsSquared.add(hclShape_s_kEpsilon);
	invLengths.setSqrtInverse(lengthsSquared);

	d0.mul(invLengths.getComponent<0>());
	d1.mul(invLengths.getComponent<1>());
	d2.mul(invLengths.getComponent<2>());
	d3.mul(invLengths.getComponent<3>());

	hkVector4f perpLengths;
	perpLengths.setMul(invLengths, lengthsSquared);

	hkVector4f smallLimit;
	smallLimit.setAddMul(m_dVec, m_tanThetaVecNeg, perpLengths);
	hkVector4f bigLimit;
	bigLimit.setAdd(m_lVec, smallLimit);

	hkSimdFloat32 tanTheta; tanTheta.setFromFloat(m_tanTheta);
	// Q14: the cosine is read with the scalar load member here and in each cone branch (setFromFloat in either place
	// stops the first particle's branch sharing this broadcast)
	hkSimdFloat32 cosTheta; cosTheta.load<1>(&m_cosTheta);
	hkVector4f coneDistances;
	coneDistances.setSubMul(perpLengths, projections, tanTheta);
	coneDistances.setMul(coneDistances, cosTheta);

	// Q14: the small-end test is formed before the big-end test (keeps the projections in their register)
	const hkVector4fComparison beforeSmall = projections.less(smallLimit);
	const hkVector4fComparison beyondBig = bigLimit.less(projections);

	hkSimdFloat32 dist1;
	hkSimdFloat32 dist0;
	hkSimdFloat32 dist2;
	hkSimdFloat32 dist3;

	if (beforeSmall.anyIsSet<hkVector4ComparisonMask::MASK_X>())
	{
		// Q14: in the end-sphere branches the radius is read before the offset is formed (decides the multiply's operand order)
		hkSimdFloat32 radius;
		hkVector4f diff;
		radius.setFromFloat(m_smallRadius);
		diff.setSub(P[0], m_small);
		const hkSimdFloat32 len = diff.normalizeWithLength3();
		pointOnSurface[0].setAddMul(m_small, diff, radius);
		normal[0] = diff;
		dist0.setSub(len, radius);
	}
	else if (beyondBig.anyIsSet<hkVector4ComparisonMask::MASK_X>())
	{
		hkSimdFloat32 radius; radius.setFromFloat(m_bigRadius);
		hkVector4f diff; diff.setSub(P[0], m_big);
		const hkSimdFloat32 len = diff.normalizeWithLength3();
		pointOnSurface[0].setAddMul(m_big, diff, radius);
		normal[0] = diff;
		dist0.setSub(len, radius);
	}
	else
	{
		hkSimdFloat32 cosine;
		dist0 = coneDistances.getComponent(0);
		hkSimdFloat32 sinTheta;
		hkVector4f n;
		cosine.load<1>(&m_cosTheta);
		sinTheta.setFromFloat(m_sinTheta);
		n.setMul(d0, cosine);
		n.subMul(sinTheta, m_coneAxis);
		n.fastNormalize3();
		normal[0] = n;
		pointOnSurface[0].setSubMul(P[0], n, dist0);
	}

	if (beforeSmall.anyIsSet<hkVector4ComparisonMask::MASK_Y>())
	{
		hkSimdFloat32 radius; radius.setFromFloat(m_smallRadius);
		hkVector4f diff; diff.setSub(P[1], m_small);
		const hkSimdFloat32 len = diff.normalizeWithLength3();
		pointOnSurface[1].setAddMul(m_small, diff, radius);
		normal[1] = diff;
		dist1.setSub(len, radius);
	}
	else if (beyondBig.anyIsSet<hkVector4ComparisonMask::MASK_Y>())
	{
		hkSimdFloat32 radius; radius.setFromFloat(m_bigRadius);
		hkVector4f diff; diff.setSub(P[1], m_big);
		const hkSimdFloat32 len = diff.normalizeWithLength3();
		pointOnSurface[1].setAddMul(m_big, diff, radius);
		normal[1] = diff;
		dist1.setSub(len, radius);
	}
	else
	{
		hkSimdFloat32 cosine;
		dist1 = coneDistances.getComponent(1);
		hkSimdFloat32 sinTheta;
		__m128 nq;
		hkVector4f& n = *reinterpret_cast<hkVector4f*>(&nq);
		cosine.load<1>(&m_cosTheta);
		sinTheta.setFromFloat(m_sinTheta);
		n.setMul(d1, cosine);
		n.subMul(sinTheta, m_coneAxis);
		n.fastNormalize3();
		normal[1] = n;
		pointOnSurface[1].setSubMul(P[1], n, dist1);
	}

	if (beforeSmall.anyIsSet<hkVector4ComparisonMask::MASK_Z>())
	{
		hkSimdFloat32 radius; radius.setFromFloat(m_smallRadius);
		hkVector4f diff; diff.setSub(P[2], m_small);
		const hkSimdFloat32 len = diff.normalizeWithLength3();
		pointOnSurface[2].setAddMul(m_small, diff, radius);
		normal[2] = diff;
		dist2.setSub(len, radius);
	}
	else if ((char)beyondBig.anyIsSet<hkVector4ComparisonMask::MASK_Z>())
	{
		hkSimdFloat32 radius; radius.setFromFloat(m_bigRadius);
		hkVector4f diff; diff.setSub(P[2], m_big);
		const hkSimdFloat32 len = diff.normalizeWithLength3();
		pointOnSurface[2].setAddMul(m_big, diff, radius);
		normal[2] = diff;
		dist2.setSub(len, radius);
	}
	else
	{
		hkSimdFloat32 cosine;
		dist2 = coneDistances.getComponent(2);
		hkSimdFloat32 sinTheta;
		__m128 nq;
		hkVector4f& n = *reinterpret_cast<hkVector4f*>(&nq);
		cosine.load<1>(&m_cosTheta);
		sinTheta.setFromFloat(m_sinTheta);
		n.setMul(d2, cosine);
		n.subMul(sinTheta, m_coneAxis);
		n.fastNormalize3();
		normal[2] = n;
		pointOnSurface[2].setSubMul(P[2], n, dist2);
	}

	if (beforeSmall.anyIsSet<hkVector4ComparisonMask::MASK_W>())
	{
		hkSimdFloat32 radius; radius.setFromFloat(m_smallRadius);
		hkVector4f diff; diff.setSub(P[3], m_small);
		const hkSimdFloat32 len = diff.normalizeWithLength3();
		pointOnSurface[3].setAddMul(m_small, diff, radius);
		normal[3] = diff;
		dist3.setSub(len, radius);
	}
	else if (beyondBig.anyIsSet<hkVector4ComparisonMask::MASK_W>())
	{
		hkSimdFloat32 radius; radius.setFromFloat(m_bigRadius);
		hkVector4f diff; diff.setSub(P[3], m_big);
		const hkSimdFloat32 len = diff.normalizeWithLength3();
		pointOnSurface[3].setAddMul(m_big, diff, radius);
		normal[3] = diff;
		dist3.setSub(len, radius);
	}
	else
	{
		hkSimdFloat32 cosine;
		dist3 = coneDistances.getComponent(3);
		hkSimdFloat32 sinTheta;
		__m128 nq;
		hkVector4f& n = *reinterpret_cast<hkVector4f*>(&nq);
		cosine.load<1>(&m_cosTheta);
		sinTheta.setFromFloat(m_sinTheta);
		n.setMul(d3, cosine);
		n.subMul(sinTheta, m_coneAxis);
		n.fastNormalize3();
		normal[3] = n;
		pointOnSurface[3].setSubMul(P[3], n, dist3);
	}

	int __kp0 = 0; (void)__kp0;
	int __kp1 = 0; (void)__kp1;
	int __kp2 = 0; (void)__kp2;
	int __kp3 = 0; (void)__kp3;
	int __kp4 = 0; (void)__kp4;
	int __kp5 = 0; (void)__kp5;
	int __kp6 = 0; (void)__kp6;
	int __kp7 = 0; (void)__kp7;
	int __kp8 = 0; (void)__kp8;
	int __kp9 = 0; (void)__kp9;
	int __kp10 = 0; (void)__kp10;
	int __kp11 = 0; (void)__kp11;
	int __kp12 = 0; (void)__kp12;
	int __kp13 = 0; (void)__kp13;
	int __kp14 = 0; (void)__kp14;
	int __kp15 = 0; (void)__kp15;
	int __kp16 = 0; (void)__kp16;
	int __kp17 = 0; (void)__kp17;
	int __kp18 = 0; (void)__kp18;
	int __kp19 = 0; (void)__kp19;
	int __kp20 = 0; (void)__kp20;
	int __kp21 = 0; (void)__kp21;
	int __kp22 = 0; (void)__kp22;
	int __kp23 = 0; (void)__kp23;
	int __kp24 = 0; (void)__kp24;
	int __kp25 = 0; (void)__kp25;
	int __kp26 = 0; (void)__kp26;
	int __kp27 = 0; (void)__kp27;
	int __kp28 = 0; (void)__kp28;
	int __kp29 = 0; (void)__kp29;
	int __kp30 = 0; (void)__kp30;
	int __kp31 = 0; (void)__kp31;
	int __kp32 = 0; (void)__kp32;
	int __kp33 = 0; (void)__kp33;
	int __kp34 = 0; (void)__kp34;
	int __kp35 = 0; (void)__kp35;
	int __kp36 = 0; (void)__kp36;
	int __kp37 = 0; (void)__kp37;
	int __kp38 = 0; (void)__kp38;
	int __kp39 = 0; (void)__kp39;
	int __kp40 = 0; (void)__kp40;
	int __kp41 = 0; (void)__kp41;
	int __kp42 = 0; (void)__kp42;
	int __kp43 = 0; (void)__kp43;
	int __kp44 = 0; (void)__kp44;
	int __kp45 = 0; (void)__kp45;
	int __kp46 = 0; (void)__kp46;
	int __kp47 = 0; (void)__kp47;
	int __kp48 = 0; (void)__kp48;
	int __kp49 = 0; (void)__kp49;
	int __kp50 = 0; (void)__kp50;
	int __kp51 = 0; (void)__kp51;
	int __kp52 = 0; (void)__kp52;
	int __kp53 = 0; (void)__kp53;
	int __kp54 = 0; (void)__kp54;
	int __kp55 = 0; (void)__kp55;
	int __kp56 = 0; (void)__kp56;
	int __kp57 = 0; (void)__kp57;
	int __kp58 = 0; (void)__kp58;
	int __kp59 = 0; (void)__kp59;
	int __kp60 = 0; (void)__kp60;
	int __kp61 = 0; (void)__kp61;
	int __kp62 = 0; (void)__kp62;
	int __kp63 = 0; (void)__kp63;
	int __kp64 = 0; (void)__kp64;
	int __kp65 = 0; (void)__kp65;
	int __kp66 = 0; (void)__kp66;
	int __kp67 = 0; (void)__kp67;
	int __kp68 = 0; (void)__kp68;
	int __kp69 = 0; (void)__kp69;
	int __kp70 = 0; (void)__kp70;
	int __kp71 = 0; (void)__kp71;
	int __kp72 = 0; (void)__kp72;
	int __kp73 = 0; (void)__kp73;
	int __kp74 = 0; (void)__kp74;
	int __kp75 = 0; (void)__kp75;
	int __kp76 = 0; (void)__kp76;
	int __kp77 = 0; (void)__kp77;
	int __kp78 = 0; (void)__kp78;
	int __kp79 = 0; (void)__kp79;
	int __kp80 = 0; (void)__kp80;
	int __kp81 = 0; (void)__kp81;
	int __kp82 = 0; (void)__kp82;
	int __kp83 = 0; (void)__kp83;
	int __kp84 = 0; (void)__kp84;
	int __kp85 = 0; (void)__kp85;
	int __kp86 = 0; (void)__kp86;
	int __kp87 = 0; (void)__kp87;
	int __kp88 = 0; (void)__kp88;
	int __kp89 = 0; (void)__kp89;
	int __kp90 = 0; (void)__kp90;
	int __kp91 = 0; (void)__kp91;
	int __kp92 = 0; (void)__kp92;
	int __kp93 = 0; (void)__kp93;
	int __kp94 = 0; (void)__kp94;
	int __kp95 = 0; (void)__kp95;
	int __kp96 = 0; (void)__kp96;
	int __kp97 = 0; (void)__kp97;
	int __kp98 = 0; (void)__kp98;
	int __kp99 = 0; (void)__kp99;
	int __kp100 = 0; (void)__kp100;
	int __kp101 = 0; (void)__kp101;
	int __kp102 = 0; (void)__kp102;
	int __kp103 = 0; (void)__kp103;
	int __kp104 = 0; (void)__kp104;
	int __kp105 = 0; (void)__kp105;
	int __kp106 = 0; (void)__kp106;
	int __kp107 = 0; (void)__kp107;
	int __kp108 = 0; (void)__kp108;
	int __kp109 = 0; (void)__kp109;
	int __kp110 = 0; (void)__kp110;
	int __kp111 = 0; (void)__kp111;
	int __kp112 = 0; (void)__kp112;
	int __kp113 = 0; (void)__kp113;
	int __kp114 = 0; (void)__kp114;
	int __kp115 = 0; (void)__kp115;
	int __kp116 = 0; (void)__kp116;
	int __kp117 = 0; (void)__kp117;
	int __kp118 = 0; (void)__kp118;
	int __kp119 = 0; (void)__kp119;
	int __kp120 = 0; (void)__kp120;
	int __kp121 = 0; (void)__kp121;
	int __kp122 = 0; (void)__kp122;
	int __kp123 = 0; (void)__kp123;
	int __kp124 = 0; (void)__kp124;
	int __kp125 = 0; (void)__kp125;
	int __kp126 = 0; (void)__kp126;
	int __kp127 = 0; (void)__kp127;
	int __kq0 = 0; (void)__kq0;
	int __kq1 = 0; (void)__kq1;
	int __kq2 = 0; (void)__kq2;
	int __kq3 = 0; (void)__kq3;
	int __kq4 = 0; (void)__kq4;
	int __kq5 = 0; (void)__kq5;
	int __kq6 = 0; (void)__kq6;
	int __kq7 = 0; (void)__kq7;
	int __kq8 = 0; (void)__kq8;
	int __kq9 = 0; (void)__kq9;
	int __kq10 = 0; (void)__kq10;
	int __kq11 = 0; (void)__kq11;
	int __kq12 = 0; (void)__kq12;
	int __kq13 = 0; (void)__kq13;
	int __kq14 = 0; (void)__kq14;
	int __kq15 = 0; (void)__kq15;
	int __kq16 = 0; (void)__kq16;
	int __kq17 = 0; (void)__kq17;
	int __kq18 = 0; (void)__kq18;
	int __kq19 = 0; (void)__kq19;
	int __kq20 = 0; (void)__kq20;
	int __kq21 = 0; (void)__kq21;
	int __kq22 = 0; (void)__kq22;
	int __kq23 = 0; (void)__kq23;
	int __kq24 = 0; (void)__kq24;
	int __kq25 = 0; (void)__kq25;
	int __kq26 = 0; (void)__kq26;
	int __kq27 = 0; (void)__kq27;
	int __kq28 = 0; (void)__kq28;
	int __kq29 = 0; (void)__kq29;
	int __kq30 = 0; (void)__kq30;
	int __kq31 = 0; (void)__kq31;
	int __kq32 = 0; (void)__kq32;
	int __kq33 = 0; (void)__kq33;
	int __kq34 = 0; (void)__kq34;
	int __kq35 = 0; (void)__kq35;
	int __kq36 = 0; (void)__kq36;
	int __kq37 = 0; (void)__kq37;
	int __kq38 = 0; (void)__kq38;
	int __kq39 = 0; (void)__kq39;
	int __kq40 = 0; (void)__kq40;
	int __kq41 = 0; (void)__kq41;
	int __kq42 = 0; (void)__kq42;
	int __kq43 = 0; (void)__kq43;
	int __kq44 = 0; (void)__kq44;
	int __kq45 = 0; (void)__kq45;
	int __kq46 = 0; (void)__kq46;
	int __kq47 = 0; (void)__kq47;
	int __kq48 = 0; (void)__kq48;
	int __kq49 = 0; (void)__kq49;
	int __kq50 = 0; (void)__kq50;
	int __kq51 = 0; (void)__kq51;
	int __kq52 = 0; (void)__kq52;
	int __kq53 = 0; (void)__kq53;
	int __kq54 = 0; (void)__kq54;
	int __kq55 = 0; (void)__kq55;
	signedDistance.set(dist0, dist1, dist2, dist3);
}
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
