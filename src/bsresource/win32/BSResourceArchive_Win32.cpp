// Functions of bsresource/win32/BSResourceArchive_Win32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "enums/BSResource.h"

// @f4 0x141b8ce70  bsresource/win32/BSResourceArchive_Win32.cpp:39
uint32_t BSResource_Archive2_ReaderStream_CreatePlatformContext()
{
    return BSResource::EC_UNSUPPORTED;
}

// @f4 0x141b8ce80  bsresource/win32/BSResourceArchive_Win32.cpp:43
// src: REASONED clears the output field and returns the constant result.
uint32_t ClearQwordOutputAt0AndReturn8(const void*, const void*, const void*, uint64_t* arRead) {
    arRead[0] = 0;
    return BSResource::EC_UNSUPPORTED;
}

// @f4 0x141b8cea0  bsresource/win32/BSResourceArchive_Win32.cpp:48
struct Arg2;

struct Arg2
{
	unsigned __int64 u0;
};

unsigned int BSResource_Archive2_ReaderStream_PlatformSeek(void*, void*, Arg2* arPos)
{
	arPos->u0 = 0;
	return BSResource::EC_UNSUPPORTED;
}

// @f4 0x141b8cec0  bsresource/win32/BSResourceArchive_Win32.cpp:54
// Does nothing (an empty override or callback).
void BSResource_Archive2_ReaderStream_DestroyPlatformContext()
{
}
