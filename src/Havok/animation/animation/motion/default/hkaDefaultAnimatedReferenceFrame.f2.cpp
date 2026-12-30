// Functions of Havok/animation/animation/motion/default/hkaDefaultAnimatedReferenceFrame in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f9eb50  Havok/animation/animation/motion/default/hkaDefaultAnimatedReferenceFrame.cpp:242
// src: Havok 2014.1.0 SDK, Animation/Animation/Motion/hkaAnimatedReferenceFrame.h
class hkaAnimatedReferenceFrame : public hkReferencedObject
{
public:
	enum hkaReferenceFrameTypeEnum
	{
		REFERENCE_FRAME_UNKNOWN,
		REFERENCE_FRAME_DEFAULT,
		REFERENCE_FRAME_PARAMETRIC
	};

	hkaAnimatedReferenceFrame( hkaReferenceFrameTypeEnum frameType ) : m_frameType( frameType ) { }
	virtual void getReferenceFrame( float time, hkQsTransformf& motionOut ) const = 0;
	virtual void getDeltaReferenceFrame( float time, float nextTime, int loops, hkQsTransformf& output, float cropStartAmount, float cropEndAmount ) const = 0;
	virtual float getDuration() const = 0;

	hkEnum< hkaReferenceFrameTypeEnum, signed char > m_frameType;
};

// src: Havok 2014.1.0 SDK, Animation/Animation/Motion/Default/hkaDefaultAnimatedReferenceFrame.h
class hkaDefaultAnimatedReferenceFrame : public hkaAnimatedReferenceFrame
{
public:
	hkaDefaultAnimatedReferenceFrame( hkaReferenceFrameTypeEnum frameType );
	virtual void getReferenceFrame( float time, hkQsTransformf& motionOut ) const;
	virtual void getDeltaReferenceFrame( float time, float nextTime, int loops, hkQsTransformf& output, float cropStartAmount, float cropEndAmount ) const;
	virtual float getDuration() const;

	hkVector4f m_up;
	hkVector4f m_forward;
	float m_duration;
	hkArray< hkVector4f, hkContainerHeapAllocator > m_referenceFrameSamples;
};

// src: PC_PDB_2019 0x141f9eb50
void hkaDefaultAnimatedReferenceFrame::getDeltaReferenceFrame( float time, float nextTime, int loops, hkQsTransformf& output, float cropStartAmount, float cropEndAmount ) const
{
	hkSimdFloat32 timeSimd;
	hkSimdFloat32 nextTimeSimd;
	hkSimdFloat32 durationSimd;
	hkSimdFloat32 cropStartSimd;
	hkQsTransformf curMotion;
	hkQsTransformf futMotion;
	hkQsTransformf fullCycle;
	hkQsTransformf startMotion;

	float duration = m_duration - cropEndAmount;
	cropStartSimd.setFromFloat( cropStartAmount );
	durationSimd.setFromFloat( duration );
	if ( !( cropStartSimd < durationSimd ) )
	{
		output.setIdentity();
		return;
	}

	timeSimd.setFromFloat( time );
	timeSimd.setSelect( timeSimd.less( durationSimd ), timeSimd, durationSimd );
	timeSimd.setMax( cropStartSimd, timeSimd );

	nextTimeSimd.setFromFloat( nextTime );
	nextTimeSimd.setSelect( nextTimeSimd.less( durationSimd ), nextTimeSimd, durationSimd );
	nextTimeSimd.setMax( cropStartSimd, nextTimeSimd );

	getReferenceFrame( timeSimd.getReal(), curMotion );
	getReferenceFrame( nextTimeSimd.getReal(), futMotion );

	if ( loops != 0 )
	{
		getReferenceFrame( durationSimd.getReal(), fullCycle );
		if ( cropStartAmount != 0.0f )
		{
			getReferenceFrame( cropStartSimd.getReal(), startMotion );
			fullCycle.setMulInverseMul( startMotion, fullCycle );
		}

		hkUint32 absLoops = (hkUint32)hkMath::abs( loops ); // Q14: the unsigned loop count, kept for the bytes (the PDB lists no such local)
		hkBool32 sameRotation = fullCycle.m_rotation.m_vec.equals4( futMotion.m_rotation.m_vec ); // Q14: whether the future rotation already equals the full-cycle rotation, kept for the bytes (the PDB lists no such local)
		for ( hkUint32 i = 0; i < absLoops; ++i )
		{
			if ( loops < 0 )
			{
				hkQsTransformf temp;
				temp.setMulInverseMul( fullCycle, futMotion );
				futMotion = temp;
			}
			else
			{
				hkQsTransformf temp;
				temp.setMul( fullCycle, futMotion );
				futMotion = temp;
				if ( sameRotation )
				{
					futMotion.m_rotation = fullCycle.m_rotation;
				}
			}
		}
	}

	output.setMulInverseMul( curMotion, futMotion );
	output.m_scale = hkVector4f::getConstant< HK_QUADREAL_1 >();
}
