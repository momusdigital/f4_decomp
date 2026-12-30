// Functions of bsshader/ImageSpaceData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include "types/ImageSpaceBaseData.h"
#include "types/ImageSpaceData.h"
#include "types/ImageSpaceModData.h"

// @f4 0x14284cc30  bsshader/ImageSpaceData.cpp:208
// src: PC_PDB_2019 0x14284cc30






// src: PDB 1.10.155 (the overload and its parameters), with the body of the game's own copy 0x14000c460
inline float BSMAX(float fA, float fB)
{
	return fA > fB ? fA : fB;
}

void ImageSpaceData::NormalizeColors()
{
	if (kBaseData.fTintDataA[0] > 0.0f)
	{
		kBaseData.fTintDataA[1] *= 1.0f / kBaseData.fTintDataA[0];
		kBaseData.fTintDataA[2] *= 1.0f / kBaseData.fTintDataA[0];
		kBaseData.fTintDataA[3] *= 1.0f / kBaseData.fTintDataA[0];
		kBaseData.fTintDataA[0] = fHighestTintAmount;
	}

	if (kModData.fDataA[0] > 0.0f)
	{
		kModData.fDataA[1] *= 1.0f / kModData.fDataA[0];
		kModData.fDataA[2] *= 1.0f / kModData.fDataA[0];
		kModData.fDataA[3] *= 1.0f / kModData.fDataA[0];
		kModData.fDataA[0] = fHighestFadeAmount;
	}

	// Q14: the two BSMAX stores are written in both branches of this test, kept for the bytes (the PDB lists no such shaping;
	// written once after the test or once before it, the target DIFFERS)
	if (kModData.fDataA[13] == 0.0f)
	{
		kModData.fDataA[13] = kBaseData.fDOFDataA[0];
		kModData.fDataA[14] = kBaseData.fDOFDataA[1];
		kModData.fDataA[15] = kBaseData.fDOFDataA[2];
		kModData.fDataA[18] = kBaseData.fDOFDataA[3];
		kModData.fDataA[16] = BSMAX(kBaseData.fDOFDataA[4], kModData.fDataA[16]);
		kModData.fDataA[17] = BSMAX(kBaseData.fDOFDataA[5], kModData.fDataA[17]);
	}
	else
	{
		kModData.fDataA[16] = BSMAX(kBaseData.fDOFDataA[4], kModData.fDataA[16]);
		kModData.fDataA[17] = BSMAX(kBaseData.fDOFDataA[5], kModData.fDataA[17]);
	}
}

// @f4 0x14284d0d0  bsshader/ImageSpaceData.cpp:339
struct Src {
    uint8_t unk00[0x98];
    float unk98;
    float unk9c;
};

struct Dst {
    uint8_t unk00[0x40];
    float unk40;
    float unk44;
};

extern "C" void ImageSpaceData_ApplyModifierDataLimited(Src* self, Dst* aData)
{
    if (0.0f < aData->unk44) {
        float a = self->unk98;
        float b = aData->unk40;
        if (b <= a) {
            b = a;
        }
        float c = self->unk9c;
        self->unk98 = b;
        float d = aData->unk44;
        if (d <= c) {
            d = c;
        }
        self->unk9c = d;
    }
}
