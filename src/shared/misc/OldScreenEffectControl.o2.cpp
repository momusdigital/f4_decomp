// Functions of shared/misc/OldScreenEffectControl in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1401e24d0  shared/misc/OldScreenEffectControl.cpp:44
struct OldScreenEffectControl;

#pragma pack(push, 1)
struct OldScreenEffectControl
{
	unsigned __int64 UVOffset;
	unsigned int fBurstAmount;
	unsigned int fBrightness;
	unsigned int fVScanState;
	unsigned int fVScanRate;
	unsigned int fPulseIntensity;
	unsigned int fPulseRate;
	unsigned int fFlickerMinDelay;
	unsigned int fFlickerMaxDelay;
	unsigned int fFlickerMinDuration;
	unsigned int fFlickerMaxDuration;
	unsigned int fFlickerFrequency;
	unsigned int fFlickerBrightness;
	unsigned int fVScanDelayMin;
	unsigned int fVScanDelayMax;
	unsigned char bDoScanlines;
	char pad41[0x3];
	unsigned __int64 u44;
	unsigned int fShudderState;
	unsigned int fVScanDelay;
	unsigned __int64 u54;
	unsigned __int64 u5c;
	unsigned __int64 u64;
	unsigned char bFlickering;
};
#pragma pack(pop)

extern unsigned __int64 NiPoint2_ZERO;

OldScreenEffectControl* OldScreenEffectControl_ctor(OldScreenEffectControl* apThis)
{
	unsigned __int64 v0 = NiPoint2_ZERO;
	apThis->fBrightness = 0x3f800000;
	apThis->fVScanState = 0xbf800000;
	apThis->UVOffset = v0;
	apThis->fVScanRate = 0x40000000;
	apThis->fBurstAmount = 0;
	apThis->u44 = 0;
	apThis->u5c = 0;
	apThis->u64 = 0;
	apThis->bFlickering = 0;
	apThis->fPulseIntensity = 0x3f000000;
	apThis->fPulseRate = 0x3f000000;
	apThis->fFlickerMinDelay = 0x40a00000;
	apThis->fFlickerMaxDelay = 0x41700000;
	apThis->fFlickerMinDuration = 0x3dcccccd;
	apThis->fFlickerMaxDuration = 0x3f19999a;
	apThis->fFlickerFrequency = 0x41b00000;
	apThis->fFlickerBrightness = 0xbdcccccd;
	apThis->fVScanDelayMin = 0x3f800000;
	apThis->fVScanDelayMax = 0x40a00000;
	apThis->bDoScanlines = 1;
	apThis->fShudderState = 0xbf800000;
	apThis->fVScanDelay = 0x3f800000;
	apThis->u54 = 0x40a00000;
	return apThis;
}
