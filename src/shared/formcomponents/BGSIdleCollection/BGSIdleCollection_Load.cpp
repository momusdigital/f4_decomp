#include "f4_common.h"
void *operator new[](size_t);
void operator delete[](void *);

enum IdleChunk {
  IDLA = 'ALDI',
  IDLB = 'BLDI',
  IDLC = 'CLDI',
  IDLF = 'FLDI',
  IDLN = 'NLDI',
  IDLT = 'TLDI'
};
class TESIdleForm;
class TESFile {
public:
  char fileState[0x2b8];
  unsigned iChunkSize;
};
extern int TESFile_GetTESChunk(TESFile *self);
extern bool TESFile_GetChunkData_uint(TESFile *self, void *apData, unsigned auiMaxSize);
extern void LoadBGSIdleCollectionHelper_LoadIdleArray(TESFile *apFile, unsigned char count,
                          TESIdleForm **&array);
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(etMemContextS) {
    etMemContextS = category;
  }
  ~MemoryContext() { etMemContextS = previous; }
};
class BGSIdleCollection {
  void *vtable;
  unsigned char cIdleFlags, cIdleCount;
  TESIdleForm **pIdleArray;
  float fTimerCheckForIdle;

public:
  void Load(TESFile *apFile);
  static bool IsIdleChunk(int chunk) {
    switch (chunk) {
    case IDLA:
    case IDLB:
    case IDLC:
    case IDLF:
    case IDLN:
    case IDLT:
      return true;
    default:
      return false;
    }
  }
};

// src: PC_PDB_2019 0x140140330
void BGSIdleCollection::Load(TESFile *apFile) {
  int chunk = TESFile_GetTESChunk(apFile);
  if (IsIdleChunk(chunk)) {
    switch (chunk) {
    case IDLF:
      TESFile_GetChunkData_uint(apFile, &cIdleFlags, sizeof(cIdleFlags));
      break;
    case IDLC: {
      MemoryContext context(0x62);
      if (apFile->iChunkSize == 1) {
        TESFile_GetChunkData_uint(apFile, &cIdleCount, sizeof(cIdleCount));
      } else {
        unsigned icount = 0;
        TESFile_GetChunkData_uint(apFile, &icount, sizeof(icount));
        cIdleCount = static_cast<unsigned char>(icount);
      }
      if (cIdleCount) {
        if (pIdleArray)
          delete[] pIdleArray;
        pIdleArray = new TESIdleForm *[cIdleCount];
        memset(pIdleArray, 0, cIdleCount * sizeof(*pIdleArray));
      }
      break;
    }
    case IDLA:
      LoadBGSIdleCollectionHelper_LoadIdleArray(apFile, cIdleCount, pIdleArray);
      break;
    case IDLT:
      TESFile_GetChunkData_uint(apFile, &fTimerCheckForIdle, sizeof(fTimerCheckForIdle));
      break;
    }
  }
}
