// Functions of Havok/animation/animation/animation/interleaved/hkaInterleavedUncompressedAnimation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141fa1190  Havok/animation/animation/animation/interleaved/hkaInterleavedUncompressedAnimation.cpp:45
// src: PC_PDB_2019 0x141fa1190
// Havok/Animation/Animation/Animation/Interleaved/hkaInterleavedUncompressedAnimation.cpp

class hkaAnimation
{
public:
	virtual ~hkaAnimation();
protected:
	hkaAnimation(const hkaAnimation& that);
private:
	char m_pad[48];
};

class hkaInterleavedUncompressedAnimation : public hkaAnimation
{
public:
	hkaInterleavedUncompressedAnimation(const hkaInterleavedUncompressedAnimation& that);
private:
	hkArray<hkQsTransformf, hkContainerHeapAllocator> m_transforms;
	hkArray<float, hkContainerHeapAllocator> m_floats;
};

hkaInterleavedUncompressedAnimation::hkaInterleavedUncompressedAnimation(const hkaInterleavedUncompressedAnimation& that)
	: hkaAnimation(that)
{
	m_transforms = that.m_transforms;
	m_floats = that.m_floats;
}
