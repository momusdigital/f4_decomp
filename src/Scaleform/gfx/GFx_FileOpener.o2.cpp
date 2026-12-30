// Functions of Scaleform/gfx/GFx_FileOpener in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1422f0310  Scaleform/gfx/GFx_FileOpener.cpp:45
typedef uint64_t (*Callback1R)(uint64_t);
typedef uint64_t (*Callback4R)(uint64_t, uint64_t, uint64_t, uint64_t);
extern void Scaleform_Log_LogError(uint64_t, uint64_t, uint64_t);
extern void Scaleform_RefCountImpl_Release(uint64_t);

int64_t * Scaleform_GFx_FileOpener_OpenFileEx(int64_t *self,uint64_t pfilename,int64_t plog,uint32_t flags, uint32_t modes)
{
  int value1;
  int64_t *value2;

  value2 = (int64_t *)((Callback4R)(*(uint64_t *)(*self + 8)))((uint64_t)(self), (uint64_t)(pfilename), (uint64_t)(flags), (uint64_t)(modes));
  if (value2 != (int64_t *)0x0) {
    value1 = (int32_t)(((Callback1R)(*(uint64_t *)(*value2 + 0x40)))((uint64_t)(value2)));
    if (value1 == 0) {
      return value2;
    }
  }
  if (plog != 0) {
    Scaleform_Log_LogError((uint64_t)(plog), (uint64_t)("Loader failed to open \'%s\'"), (uint64_t)(pfilename));
  }
  if (value2 != (int64_t *)0x0) {
    Scaleform_RefCountImpl_Release((uint64_t)(value2));
  }
  return (int64_t *)0x0;
}
