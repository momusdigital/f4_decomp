#include "f4_common.h"
#include "enums/_NVAPI_MODULE_ID.h"
#include "enums/_NvAPI_Status.h"

typedef int (*fn_api)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
typedef fn_api (*fn_getproc)(int);
typedef void (*fn_before)(int, void*);
typedef void (*fn_after)(int, void*, int);

extern fn_getproc g_nvapi_lpNvAPI_gpuQueryInterface;
extern fn_before g_nvapi_callStart;
extern fn_after g_nvapi_callReturn;
extern int g_module_numApiInUse[];
extern fn_api nvapi_vtbl_419;

extern "C" int ValidateModuleHandle(int);

int NvAPI_D3D11_CreateFastGeometryShader(uint64_t pDevice, uint64_t pShaderBytecode, uint64_t BytecodeLength, uint64_t pClassLinkage, uint64_t ppGeometryShader)
{
  fn_api cast;
  void* callStart;
  int retCode;
  int nvapiModuleId;

  nvapiModuleId = NVAPI_MODULE_GPU;
  g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] + 1;
  retCode = ValidateModuleHandle(nvapiModuleId);
  if (retCode != NVAPI_OK) {
    g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
    return retCode;
  }
  if ((nvapi_vtbl_419 == 0) && (g_nvapi_lpNvAPI_gpuQueryInterface != 0)) {
    nvapi_vtbl_419 = g_nvapi_lpNvAPI_gpuQueryInterface(0x525d43be);
  }
  if (nvapi_vtbl_419 == 0) {
    g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
    return NVAPI_NO_IMPLEMENTATION;
  }
  cast = nvapi_vtbl_419;
  callStart = 0;
  if (g_nvapi_callStart != 0) {
    g_nvapi_callStart(0x525d43be, &callStart);
  }
  retCode = cast(pDevice, pShaderBytecode, BytecodeLength, pClassLinkage, ppGeometryShader);
  if (g_nvapi_callReturn != 0) {
    g_nvapi_callReturn(0x525d43be, callStart, retCode);
  }
  g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
  return retCode;
}
