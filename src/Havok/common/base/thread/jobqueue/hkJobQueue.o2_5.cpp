// Functions of Havok/common/base/thread/jobqueue/hkJobQueue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x142bfcb10
extern "C" __declspec(dllimport) int __stdcall TlsFree(unsigned long);
extern unsigned long hkThreadNumber;

void atexit_hkThreadNumber()
{
    TlsFree(hkThreadNumber);
}
