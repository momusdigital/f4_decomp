// Functions of bssystemutilities/win32/BSGameDataSystemUtility_Win32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14292cb10  bssystemutilities/win32/BSGameDataSystemUtility_Win32.cpp:61
typedef void *HANDLE;
struct FILETIME {
  unsigned long low, high;
};
struct WIN32_FIND_DATAA {
  unsigned long dwFileAttributes;
  FILETIME ftCreationTime, ftLastAccessTime, ftLastWriteTime;
  unsigned long nFileSizeHigh, nFileSizeLow, dwReserved0, dwReserved1;
  char cFileName[260], cAlternateFileName[14];
};
extern "C" __declspec(dllimport) HANDLE __stdcall FindFirstFileA(const char *, WIN32_FIND_DATAA *);
extern "C" __declspec(dllimport) int __stdcall FindClose(HANDLE);

int BSsprintf(char *apDest, unsigned __int64 auiSize, const char *apFormat, ...);

class BSFixedString {
public:
  BSFixedString(const char *);
  ~BSFixedString();
  bool operator==(const BSFixedString &rhs) const { return data == rhs.data; }
  void *data;
};

extern unsigned int BSTArray_BSFixedString_BSTArrayHeapAllocator_Add_BGSPluginsFile(void *self, const BSFixedString &aValue);

struct FixedStringArray : BSTArrayHeapAllocator, BSTArrayBase {
  struct iterator {
    BSFixedString *current;
    iterator(BSFixedString *p) : current(p) {}
    BSFixedString &operator*() const { return *current; }
    iterator &operator++() {
      ++current;
      return *this;
    }
    bool operator!=(const iterator &other) const { return current != other.current; }
  };
  iterator begin() { return !size ? 0 : static_cast<BSFixedString *>(data); }
  iterator end() { return !size ? 0 : static_cast<BSFixedString *>(data) + size; }
  unsigned int Find(const BSFixedString &aValue) const {
    unsigned int index = ~0u;
    for (unsigned int i = 0; i < size && index == ~0u; ++i)
      if (static_cast<BSFixedString *>(data)[i] == aValue)
        index = i;
    return index;
  }
  unsigned int Add(const BSFixedString &aValue) { return BSTArray_BSFixedString_BSTArrayHeapAllocator_Add_BGSPluginsFile(this, aValue); }
  void AddUnique(const BSFixedString &aValue) {
    if (Find(aValue) == ~0u)
      Add(aValue);
  }
};

class BSGameDataSystemUtility {
public:
  virtual ~BSGameDataSystemUtility();
  static const char *GetDLCMasterFile(unsigned int aIndex);
};

class BSWin32GameDataSystemUtility : public BSGameDataSystemUtility {
public:
  virtual void EnumerateDLCPackages(bool aWarnAboutNewDLC);
  char pad08[0x6c8 - 8];
  FixedStringArray DLCPackages;
};

struct EnumerateDLCClosure {
  char *psearchPathA;
  WIN32_FIND_DATAA *findFileData;
  char *pdlcFilename;
  BSWin32GameDataSystemUtility *self;
};
extern int BSGameDataSystemUtility_Win32_lambda_c2bc3470_operator_call(EnumerateDLCClosure *, BSFixedString *);

// src: PC_PDB_2019 0x14292cb10
void BSWin32GameDataSystemUtility::EnumerateDLCPackages(bool aWarnAboutNewDLC) {
  WIN32_FIND_DATAA findFileData;
  char psearchPathA[260];
  char pdlcFilename[260];
  for (unsigned int i = 0; i < 7; ++i) {
    BSsprintf(psearchPathA, 260, "Data\\%s", GetDLCMasterFile(i));
    HANDLE hFind = FindFirstFileA(psearchPathA, &findFileData);
    if (hFind != (HANDLE)-1) {
      BSsprintf(pdlcFilename, 260, "Data\\%s", findFileData.cFileName);
      DLCPackages.AddUnique(BSFixedString(pdlcFilename));
    }
    FindClose(hFind);
  }
  EnumerateDLCClosure closure = {psearchPathA, &findFileData, pdlcFilename, this};
  for (FixedStringArray::iterator it = DLCPackages.begin(), end = DLCPackages.end(); it != end; ++it)
    if (BSGameDataSystemUtility_Win32_lambda_c2bc3470_operator_call(&closure, &*it) != 1)
      break;
}
