// src: rebuilt from the listing and PDB layouts; acos expanded from Havok 2014 SDK Source/Common/Base/Math/Functions/Sse/hkSseMathFuncs.inl:2155 (acos), :2042 (quadAcos), :1830-1895 (quadAsin), constants bound to the game's DAT_ addresses; final bAligned.setMul ported from havokstuff 2014SDK Common/Base/Math/Quaternion/hkQuaternionf.inl:103-116 (HK_FORCE_INLINE there) with q1Real read from the q1Imag copy
// src: PC_PDB_2019 0x141882510
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?alignLocalAxis@hkbUtils@@SAXAEBVhkQuaternionf@@0AEBVhkVector4f@@1AEAV2@MM@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuBehavior/Behavior/hkbBehavior.h -Gd -TP
// source: Havok/Behavior/Behavior/Utils/hkbUtils.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#define hkSse_signMask hkMath_hkSse_signMask
#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_piOver2 hkMath_hkSse_piOver2
#include "hkPlanarPrelude.h"
class hkbUtils;
class hkbUtils
{
public:
	static void alignLocalAxis(hkQuaternionf const & a, hkQuaternionf const & b, hkVector4f const & aAxis, hkVector4f const & bAxis, hkQuaternionf & bAligned, float fraction, float minAngle);
};


extern const hkQuadFloat32 linearLimit_hkbUtils;
extern const hkQuadFloat32 coeff4_hkbUtils;
extern const hkQuadFloat32 coeff3_hkbUtils;
extern const hkQuadFloat32 coeff2_hkbUtils;
extern const hkQuadFloat32 coeff1_hkbUtils;
extern const hkQuadFloat32 coeff0_hkbUtils;
extern float real_40490fdb;

// HELD DEVICES: QX wrapper derived from hkQuaternionf (static_cast) so the ported setMul runs as a member; q1Real taken from q1Imag instead of q1.getRealPart()
struct QX : public hkQuaternionf
{
	__forceinline void setMul(const hkQuaternionf& q0, const hkQuaternionf& q1)
	{

	const hkVector4f q0Imag = q0.getImag();
	const hkVector4f q1Imag = q1.getImag();
	const hkSimdFloat32 q0Real = q0.getRealPart();
	const hkSimdFloat32 q1Real = q1Imag.getComponent<3>();   // SDK: q1.getRealPart()
	hkVector4f vec;
	vec.setCross(q0Imag, q1Imag);
	vec.addMul(q0Real, q1Imag);
	vec.addMul(q1Real, q0Imag);
	const hkSimdFloat32 w = (q0Real * q1Real) - q0Imag.dot<3>(q1Imag);
	m_vec.setXYZ_W(vec, w);
	}
};
void hkbUtils::alignLocalAxis(const hkQuaternionf& a, const hkQuaternionf& b, const hkVector4f& aAxis, const hkVector4f& bAxis, hkQuaternionf& bAligned, float fraction, float minAngle)
{
	hkQuaternionf desiredRotation;
	hkVector4f rotationAxis;
	hkVector4f bLocalAxis;
	hkVector4f aLocalAxis;
	aLocalAxis.setRotatedDir(a, aAxis);
	bLocalAxis.setRotatedDir(b, bAxis);

	float dot = bLocalAxis.dot<3>(aLocalAxis).getReal();

	// hkMath::acos(dot), expanded: Havok 2014 SDK hkSseMathFuncs.inl:2155 (acos), :2042 (quadAcos), :1830-1895 (quadAsin) with the game's constants
	__m128 xx = _mm_load_ss(&dot);
	__m128 aa = _mm_andnot_ps(*(__m128*)hkMath::hkSse_signMask, xx);
	aa = _mm_min_ps(*(__m128*)hkMath::hkSse_floatOne, aa);
	__m128 sign = _mm_and_ps(*(__m128*)hkMath::hkSse_signMask, xx);
	__m128 lessLimit = _mm_cmplt_ps(aa, linearLimit_hkbUtils);
	__m128 zGT = _mm_mul_ps(*(__m128*)hkMath::hkSse_floatHalf, _mm_sub_ps(*(__m128*)hkMath::hkSse_floatOne, aa));
	__m128 xGT = _mm_sqrt_ps(zGT);
	__m128 xLE = aa;
	__m128 zLE = _mm_mul_ps(xLE, xLE);
	__m128 rangeMask = _mm_cmpgt_ps(aa, *(__m128*)hkMath::hkSse_floatHalf);
	__m128 ax = _mm_or_ps(_mm_andnot_ps(rangeMask, xLE), _mm_and_ps(rangeMask, xGT));
	__m128 az = _mm_or_ps(_mm_andnot_ps(rangeMask, zLE), _mm_and_ps(rangeMask, zGT));
	__m128 zz = _mm_mul_ps(coeff4_hkbUtils, az);
	zz = _mm_add_ps(coeff3_hkbUtils, zz);
	zz = _mm_mul_ps(zz, az);
	zz = _mm_add_ps(coeff2_hkbUtils, zz);
	zz = _mm_mul_ps(zz, az);
	zz = _mm_add_ps(coeff1_hkbUtils, zz);
	zz = _mm_mul_ps(zz, az);
	zz = _mm_add_ps(coeff0_hkbUtils, zz);
	zz = _mm_mul_ps(zz, az);
	zz = _mm_mul_ps(zz, ax);
	zz = _mm_add_ps(zz, ax);
	__m128 zzGT = _mm_add_ps(zz, zz);
	zzGT = _mm_sub_ps(*(__m128*)hkMath::hkSse_piOver2, zzGT);
	zz = _mm_or_ps(_mm_andnot_ps(rangeMask, zz), _mm_and_ps(rangeMask, zzGT));
	zz = _mm_or_ps(_mm_andnot_ps(lessLimit, zz), _mm_and_ps(lessLimit, aa));
	zz = _mm_xor_ps(zz, sign);
	__m128 acosx = _mm_sub_ps(*(__m128*)hkMath::hkSse_piOver2, zz);
	float angle = _mm_cvtss_f32(acosx);

	if (!(angle > minAngle))
	{
		bAligned = b;
		return;
	}
	if (angle >= real_40490fdb - minAngle)
	{
		bAligned = a;
		return;
	}
	angle *= fraction;
	rotationAxis.setCross(bLocalAxis, aLocalAxis);
	rotationAxis.normalize<3>();
	desiredRotation.setAxisAngle(rotationAxis, angle);
	static_cast<QX&>(bAligned).setMul(desiredRotation, b);
}
