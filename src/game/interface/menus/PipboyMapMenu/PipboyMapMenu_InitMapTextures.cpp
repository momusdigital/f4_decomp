#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSScaleformExternalTexture.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <new>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "types/Main.h"

class NiTexture : public NiRefObject {
public:
  BSFixedString m_kName;
};

class ScopedTexture : public NiPointer<NiTexture> {
public:
  ScopedTexture() { m_pObject = 0; }
  ScopedTexture(const ScopedTexture &aOther) {
    m_pObject = aOther.m_pObject;
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~ScopedTexture() {
    NiTexture *pTexture = m_pObject;
    if (pTexture)
      pTexture->DecRefCount();
  }
};

class BSShaderManager {
public:
  static void GetTexture(const char *apFilename, bool abCheckHardDrive, NiPointer<NiTexture> &aspTexture, bool abCubeMap,
                         bool abSRGB, bool abAllowDegrade);
};

extern const char str_empty[];

template<class T, int MaxLen> class DynamicMemoryManagementPol {};

template<class T, int MaxLen, template<class, int> class Policy> class BSStringT;
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
// Set receives the destination first, followed by the source and its limit.
extern bool BSStringT_char_1_DynamicMemoryManagementPol_Set(BSString *, const char *, size_t);
template<class T, int MaxLen, template<class, int> class Policy>
class BSStringT : public Policy<T, MaxLen> {
public:
  unsigned GetLength() const { return sLen == 65535 ? static_cast<unsigned>(strlen(pString)) : sLen; }
  const T *c_str() const { return pString ? pString : str_empty; }
  T *pString;
  unsigned short sLen, sMaxLen;
  explicit BSStringT(const T *str) : pString(0), sLen(0), sMaxLen(0) {
    BSStringT_char_1_DynamicMemoryManagementPol_Set(this, str, 0);
  }
  ~BSStringT() {
    if (pString)
      MemoryManager::Instance().Deallocate(pString, false);
  }
};

// The allocation call passes the policy object first and writes through the third argument.
// @f4-second-body 0x140043110
unsigned __int64 DynamicMemoryManagementPol_char_1_Allocate(DynamicMemoryManagementPol<char, -1> *self, unsigned __int64 uiSize, char *&arpArray) {
  const size_t limit = static_cast<size_t>(-1);
  const size_t size = limit < uiSize ? limit : uiSize;
  arpArray = static_cast<char *>(MemoryManager::Instance().Allocate(size, 0, false));
  return arpArray ? size : 0;
}

// The destination string precedes the source and length limit.
// @f4-second-body 0x140044040
bool BSStringT_char_1_DynamicMemoryManagementPol_Set(BSString *self, const char *apString, unsigned __int64 auiMaxLen) {
  size_t length = apString ? strlen(apString) : 0;
  if (!auiMaxLen)
    auiMaxLen = length + 1;
  else
    ++auiMaxLen;
  char *old = self->pString;
  if (auiMaxLen > self->sMaxLen) {
    size_t capacity = DynamicMemoryManagementPol_char_1_Allocate(self, auiMaxLen, self->pString);
    self->sMaxLen = static_cast<unsigned short>(capacity <= 65535 ? capacity : 65535);
    if (self->sMaxLen < auiMaxLen)
      auiMaxLen = self->sMaxLen;
  }
  if (auiMaxLen <= length)
    length = auiMaxLen - 1;
  if (self->pString) {
    if (apString) {
      if (self->sMaxLen >= 1) {
        size_t copied = self->sMaxLen < length ? self->sMaxLen : length;
        if (apString + length > self->pString && self->pString + copied > apString)
          memmove_s(self->pString, copied, apString, length);
        else
          memcpy_s(self->pString, copied, apString, length);
        self->pString[length] = 0;
        self->sLen = static_cast<unsigned short>(length <= 65535 ? length : 65535);
      } else {
        self->sLen = 0;
      }
    } else if (auiMaxLen) {
      *self->pString = 0;
      self->sLen = 0;
    } else {
      self->pString = 0;
      self->sLen = self->sMaxLen = 0;
    }
    if (old != self->pString && old)
      MemoryManager::Instance().Deallocate(old, false);
  }
  return length != 0;
}

// The destination string precedes the format and argument list.
// @f4-second-body 0x14006e520
int BSStringT_char_1_DynamicMemoryManagementPol_VSPrintF(BSString *self, const char *apFormat, va_list aList) {
  char buffer[4096];
  // The length guard truncates the format itself before formatting.
  if (strlen(apFormat) > sizeof(buffer))
    const_cast<char *>(apFormat)[sizeof(buffer) - 1] = 0;
  int length = vsprintf_s(buffer, sizeof(buffer), apFormat, aList);
  BSStringT_char_1_DynamicMemoryManagementPol_Set(self, buffer, 0);
  return length;
}

// The string object precedes the variable argument list.
// @f4-second-body 0x14006e490
int BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(BSString *self, const char *apFormat, ...) {
  va_list args;
  va_start(args, apFormat);
  int length = BSStringT_char_1_DynamicMemoryManagementPol_VSPrintF(self, apFormat, args);
  va_end(args);
  return length;
}


class PipboyMapData {
public:
  const char *GetWorldMapTextureName() const;
};
struct PipboyData {
  char pad[0x7f0];
  PipboyMapData mapData;
};

extern PipboyData *BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
extern BSScaleformExternalTexture *nsPipboy_LocalMap_LocalMapTexture;
extern unsigned uiLocalMapRenderDelay_uValue_str;
extern Main *appMain;
extern __declspec(thread) unsigned etMemContextS;
extern unsigned S30_PipboyMapMenu;
extern BSFixedString worldMapTextureID;
extern void atexit_PipboyMapMenu_InitMapTextures_worldMapTextureID();

struct MemoryContextScope {
  unsigned previous;
  MemoryContextScope() : previous(etMemContextS) { etMemContextS = 0x60; }
  ~MemoryContextScope() { etMemContextS = previous; }
};

class PipboyMapMenu {
public:
  char base[0x18];
  BSScaleformExternalTexture MapTexture;
  char pad30[0x5d - 0x30];
  bool bLocalMapRenderRequested;

  void InitMapTextures();
};

// src: PC_PDB_2019 0x140b878f0
void PipboyMapMenu::InitMapTextures() {
  MemoryContextScope scope;
  if (!MapTexture.QGamebryoTexture()) {
    BSString strworldMapTexture(BSTSingletonSDMBase_pinstanceS_PipboyDataManager->mapData.GetWorldMapTextureName());
    ScopedTexture sptempTexPtr;
    if (!(S30_PipboyMapMenu & 1)) {
      S30_PipboyMapMenu |= 1;
      new (&worldMapTextureID) BSFixedString("WorldMap");
      atexit(atexit_PipboyMapMenu_InitMapTextures_worldMapTextureID);
    }
    if (strworldMapTexture.GetLength() == 0)
      BSStringT_char_1_DynamicMemoryManagementPol_Set(&strworldMapTexture, "Textures\\Interface\\Pip-Boy\\WorldMap_d.dds", 0);
    else
      BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(&strworldMapTexture, "Textures\\%s", strworldMapTexture.c_str());
    BSShaderManager::GetTexture(strworldMapTexture.c_str(), true, sptempTexPtr, false, false, false);
    sptempTexPtr.m_pObject->m_kName = worldMapTextureID;
    MapTexture.SetTexture(ScopedTexture(sptempTexPtr).m_pObject);
  }
  if (!nsPipboy_LocalMap_LocalMapTexture || !nsPipboy_LocalMap_LocalMapTexture->QGamebryoTexture()) {
    if (!bLocalMapRenderRequested) {
      appMain->RequestDeferredLocalMapRender(uiLocalMapRenderDelay_uValue_str);
      bLocalMapRenderRequested = true;
    }
  }
}
