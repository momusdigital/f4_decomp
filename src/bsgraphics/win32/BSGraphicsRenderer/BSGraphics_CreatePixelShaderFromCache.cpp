#include <stddef.h>
#include "types/ID3D11Device.h"
#include "types/ScrapHeap.h"
typedef void *HANDLE;
typedef unsigned long DWORD;
struct FILETIME {
  DWORD dwLowDateTime, dwHighDateTime;
};
struct BY_HANDLE_FILE_INFORMATION {
  DWORD dwFileAttributes;
  FILETIME ftCreationTime, ftLastAccessTime, ftLastWriteTime;
  DWORD dwVolumeSerialNumber, nFileSizeHigh, nFileSizeLow, nNumberOfLinks,
      nFileIndexHigh, nFileIndexLow;
};
extern "C" {
__declspec(dllimport) HANDLE CreateFileA(const char *, DWORD, DWORD, void *,
                                         DWORD, DWORD, HANDLE);
__declspec(dllimport) int CloseHandle(HANDLE);
__declspec(dllimport) int
GetFileInformationByHandle(HANDLE, BY_HANDLE_FILE_INFORMATION *);
__declspec(dllimport) long CompareFileTime(const FILETIME *, const FILETIME *);
__declspec(dllimport) int ReadFile(HANDLE, void *, DWORD, DWORD *, void *);
}
#define INVALID_HANDLE_VALUE ((HANDLE) - 1)
enum {
  MAX_PATH = 260,
  GENERIC_READ = 0x80000000,
  OPEN_EXISTING = 3,
  FILE_ATTRIBUTE_NORMAL = 128
};
struct ID3D11PixelShader;
#include "MemoryManager.h"

extern bool BSGraphics_bShaderCache_uValue_str;
extern ID3D11Device *BSGraphics_pDevice;
extern int FormatTextBuffer(char *, size_t, const char *, ...);
extern MemoryManager &MemoryManager_Instance();
namespace BSGraphics {
struct ConstantGroup {
  void *buffer;
  float *data;
  bool dataIsCPUWorkBuffer;
};
class PixelShader {
public:
  unsigned id;
  ID3D11PixelShader *shader;
  ConstantGroup constantBuffers[3];
  signed char constantTable[32];
};
PixelShader *CreatePixelShader();

// src: PC_PDB_2019 0x141d1b160
PixelShader *CreatePixelShaderFromCache(const char *apFilename,
                                        const char *apShadername,
                                        unsigned auiID) {
  PixelShader *result = 0;
  if (BSGraphics_bShaderCache_uValue_str) {
    char pcachefilename[MAX_PATH], pshaderfilename[MAX_PATH];
    FormatTextBuffer(pcachefilename, sizeof(pcachefilename),
                     "Data/ShaderCache/%s%X.psc", apShadername, auiID);
    FormatTextBuffer(pshaderfilename, sizeof(pshaderfilename),
                     "Data/Shaders/%s", apFilename);
    HANDLE cache = CreateFileA(pcachefilename, GENERIC_READ, 0, 0,
                               OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (cache != INVALID_HANDLE_VALUE) {
      HANDLE source = CreateFileA(pshaderfilename, GENERIC_READ, 0, 0,
                                  OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
      if (source != INVALID_HANDLE_VALUE) {
        BY_HANDLE_FILE_INFORMATION cacheInfo, sourceInfo;
        GetFileInformationByHandle(cache, &cacheInfo);
        GetFileInformationByHandle(source, &sourceInfo);
        if (CompareFileTime(&sourceInfo.ftLastWriteTime,
                            &cacheInfo.ftLastWriteTime) == 1) {
          CloseHandle(cache);
          cache = INVALID_HANDLE_VALUE;
        }
        CloseHandle(source);
      }
      if (cache != INVALID_HANDLE_VALUE) {
        result = CreatePixelShader();
        DWORD uibytesRead, uisize;
        if (ReadFile(cache, result, sizeof(*result), &uibytesRead, 0) &&
            uibytesRead == sizeof(*result) &&
            ReadFile(cache, &uisize, sizeof(uisize), &uibytesRead, 0) &&
            uibytesRead == sizeof(uisize)) {
          void *bytecode =
              MemoryManager_Instance().GetThreadScrapHeap()->Allocate(uisize, 8);
          if (ReadFile(cache, bytecode, uisize, &uibytesRead, 0) &&
              uibytesRead == uisize)
            BSGraphics_pDevice->CreatePixelShader(bytecode, uisize, 0,
                                             &result->shader);
          else
            result = 0;
          MemoryManager_Instance().GetThreadScrapHeap()->Deallocate(bytecode);
        } else
          result = 0;
        CloseHandle(cache);
      }
    }
  }
  return result;
}
} // namespace BSGraphics
