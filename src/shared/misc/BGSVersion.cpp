// Functions of shared/misc/BGSVersion in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Actor.h"
#include <emmintrin.h>

// @f4 0x1401bd4a0  shared/misc/BGSVersion.cpp:38
// src: the BuildMachine string literal returned by this getter.
const char* GetBuildMachine()
{
    return "\"RKVBGSBUILD08\"";
}

// @f4 0x1401bd4b0  shared/misc/BGSVersion.cpp:43
// src: the BuildConfiguration string literal returned by this getter.
const char* GetBuildConfiguration()
{
    return "\"Release Final\"";
}

// @f4 0x1401bd4c0  shared/misc/BGSVersion.cpp:47
// src: the BuildVersion string literal returned by this getter.
const char* GetBuildVersion()
{
    return "1.10.163.0";
}

// @f4 0x1401bd4d0  shared/misc/BGSVersion.cpp:52
const char* BGSVersion_GetTargetFileName()
{
    return "Target File Unknown";
}
