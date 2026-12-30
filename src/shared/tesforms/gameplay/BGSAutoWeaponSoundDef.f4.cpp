// Functions of shared/tesforms/gameplay/BGSAutoWeaponSoundDef in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "CHUNK_ID.h"
#include <new>

// @f4 0x1402cb540  shared/tesforms/gameplay/BGSAutoWeaponSoundDef.cpp:72
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

extern const char str_sound[];
class TESFile {
public:
  CHUNK_ID GetTESChunk();
  bool NextChunk();
  bool GetChunkData(void *, unsigned);
};
namespace BSResource {
const char *PrepareName(char *, unsigned, const char *, const char *);
struct FileID {
  unsigned uiFile, uiExt;
  unsigned __int64 GetFileID() const {
    return uiFile | (static_cast<unsigned __int64>(uiExt) << 32);
  }
  void SetFileID(unsigned __int64 file) {
    uiFile = unsigned(file);
    uiExt = unsigned(file >> 32);
  }
};
struct ID : FileID {
  unsigned uiDir;
  ID() { uiFile = uiExt = uiDir = 0; }
  explicit ID(const char *);
  ID &operator=(const ID &other) {
    uiDir = other.uiDir;
    SetFileID(other.GetFileID());
    return *this;
  }
};
struct PreparedName {
  char buffer[260];
  const char *name;
  PreparedName(const char *raw)
      : name(PrepareName(buffer, sizeof(buffer), raw, str_sound)) {}
};
} // namespace BSResource
template <class T>
class RateArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  void Reserve(unsigned count) {
    SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this),
                 capacity, count, sizeof(T));
  }
  void Append(const T &value) {
    unsigned index =
        AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this),
                         capacity, sizeof(T));
    if (index != ~0u)
      new (static_cast<T *>(data) + index) T(value);
  }
};
class BGSSoundDescriptorForm;
class BGSSoundCategory;
class BGSSoundDescriptor {
public:
  virtual void Load(TESFile *);
  BGSSoundCategory* pCategory;
  unsigned uiAlternateID;
};
class BGSAutoWeaponSoundDef : public BGSSoundDescriptor {
public:
  struct RateOfFireData {
    unsigned uiRateOfFire;
    BSResource::ID File;
    RateOfFireData() : uiRateOfFire(0) {}
  };
  BGSSoundDescriptorForm *pBaseDescriptor;
  RateArray<RateOfFireData> RateDataA;
  virtual void Load(TESFile *);
};
// src: PC_PDB_2019 0x1402cb540
void BGSAutoWeaponSoundDef::Load(TESFile *apFile) {
  CHUNK_ID chunk;
  while ((chunk = apFile->GetTESChunk()) != 0) {
    switch (chunk) {
    case 'CMTI': {
      unsigned uicount = 0;
      apFile->GetChunkData(&uicount, sizeof(uicount));
      if (RateDataA.capacity < uicount)
        RateDataA.Reserve(uicount);
      break;
    }
    case 'MANB': {
      unsigned uitemp = 0;
      apFile->GetChunkData(&uitemp, sizeof(uitemp));
      pBaseDescriptor = reinterpret_cast<BGSSoundDescriptorForm *>(
          static_cast<size_t>(uitemp));
      break;
    }
    case 'MANG':
    case 'MANS':
      BGSSoundDescriptor::Load(apFile);
      break;
    case 'SMTI': {
      apFile->NextChunk();
      RateOfFireData newData;
      unsigned itemChunk;
      while ((itemChunk = apFile->GetTESChunk()) != 'EMTI') {
        switch (itemChunk) {
        case 'VTNI':
          apFile->GetChunkData(&newData.uiRateOfFire, 4);
          break;
        case 'MANF': {
          char messageA[260];
          apFile->GetChunkData(messageA, sizeof(messageA));
          newData.File =
              BSResource::ID(BSResource::PreparedName(messageA).name);
          break;
        }
        }
        if (!apFile->NextChunk())
          break;
      }
      if (newData.uiRateOfFire > 0 &&
          (newData.File.GetFileID() || newData.File.uiDir))
        RateDataA.Append(newData);
      break;
    }
    }
    if (!apFile->NextChunk())
      break;
  }
}
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
