// Functions of Havok/common/visualize/hkProcessRegisterUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "hkPlanarPrelude.h"
#include "hkMultiMap.h"

// @f4 0x141a77360  Havok/common/visualize/hkProcessRegisterUtil.cpp:17
extern void hkDebugDisplayProcess_registerProcess(void);
extern void hkInspectProcess_registerProcess(void);
extern void hkMemorySnapshotProcess_registerProcess(void);
extern void hkRemoteObjectProcess_registerProcess(void);
extern void hkStatisticsProcess_registerProcess(void);

void hkProcessRegisterUtil_registerAllCommonProcesses(void)
{
  hkDebugDisplayProcess_registerProcess();
  hkStatisticsProcess_registerProcess();
  hkInspectProcess_registerProcess();
  hkRemoteObjectProcess_registerProcess();
  hkMemorySnapshotProcess_registerProcess();
  return;
}
