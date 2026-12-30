// Functions of bsplatform/BSPlatformDefs in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <new>
#include "BSTArray.h"
#include <cstdint>
#include <float.h>
#include <stdint.h>

// @f4 0x14256bd10  bsplatform/BSPlatformDefs.cpp:35
// Returns the fixed value 0x9205e; what the value means is not known yet.
int BSPlatform_Steam_QCcPackAppId()
{
    return 0x9205e;
}

// @f4 0x14256bd20  bsplatform/BSPlatformDefs.cpp:43
extern void* szXboxProductIdW;

void* BSPlatform_Xbox_QProductIdW()
{
    return szXboxProductIdW;
}

// @f4 0x14256bd30  bsplatform/BSPlatformDefs.cpp:51
// src: reasoned name

extern unsigned char str_CREATIONCLUB[];

void* BSPlatform_PS4_QCreationClubStoreCategory()
{
    return str_CREATIONCLUB;
}
