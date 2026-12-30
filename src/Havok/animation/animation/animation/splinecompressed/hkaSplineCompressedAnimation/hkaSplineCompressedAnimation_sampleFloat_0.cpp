#include "f4_common.h"
#include <xmmintrin.h>

class hkVector4f
{
public:
	void setZero() { m_quad = _mm_setzero_ps(); }
	float getComponent0() const { return _mm_cvtss_f32(m_quad); }
	__m128 m_quad;
};

class hkaSplineCompressedAnimation
{
public:
	template <int N> void sampleFloat(float time, unsigned char quantizedTime, unsigned char mask, const unsigned char*& dataInOut, float& out) const;

private:
	template <int N> void readNURBSCurve(const unsigned char* __restrict& dataInOut, unsigned char quantizedTime, float frameDuration, float u, unsigned char mask, const hkVector4f& I, hkVector4f& out) const;

public:
	uint8_t unk00[0x50];
	float m_frameDuration;  // 50
};

// src: PC_PDB_2019 0x141ec72f0
template <>
void hkaSplineCompressedAnimation::sampleFloat<0>(float time, unsigned char quantizedTime, unsigned char mask, const unsigned char*& dataInOut, float& out) const
{
	if (!mask) {
		out = 0.0f;
	} else {
		hkVector4f I;
		I.setZero();
		hkVector4f vout;
		vout.setZero();
		readNURBSCurve<0>(const_cast<const unsigned char* __restrict&>(dataInOut), quantizedTime, m_frameDuration, time, mask, I, vout);
		out = vout.getComponent0();
	}
	dataInOut = reinterpret_cast<const unsigned char*>((reinterpret_cast<uintptr_t>(dataInOut) + 3) & ~static_cast<uintptr_t>(3));
}
