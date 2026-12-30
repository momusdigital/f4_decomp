// Functions of shared/misc/BGSGrassManager in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <new>
#include "NiPointer.h"
#include "types/BSInstanceTriShape.h"

// @f4 0x140190b70  shared/misc/BGSGrassManager.cpp:741
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSGrassManager_AddCellGrassFromBuffer {
#define BSTARRAY_SPECIAL_MEMBERS

extern bool BSMultiStreamInstanceTriShape_bQueuedGroupAttach;
extern void BSFixedString_ctor(BSFixedString *);
extern void BSFixedString_dtor(BSFixedString *);
extern BSFixedString &BSFixedString_operator_assign(BSFixedString *, const BSFixedString &);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  void reserve(unsigned requested) {
    unsigned current = capacity;
    if (requested > current)
      SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), current,
                   requested, sizeof(T));
  }
  void push_back(const T &item) {
    unsigned current = capacity;
    unsigned index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this),
                                      current, sizeof(T));
    if (index != ~0u)
      new (static_cast<T *>(data) + index) T(item);
  }
  void append(T item) {
    unsigned current = capacity;
    unsigned index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this),
                                      current, sizeof(T));
    new (static_cast<T *>(data) + index) T(item);
  }
};
class GrassModelKeyString : public BSFixedString {
public:
  GrassModelKeyString() { BSFixedString_ctor(this); }
  ~GrassModelKeyString() { BSFixedString_dtor(this); }
};
struct CellGrassData {
  uint64_t uiGrassTypeKey;
  GrassModelKeyString GrassModelKey;
  NiPointer<BSInstanceTriShape> pTriShape;
  BSTArray<unsigned> HandleA;
  CellGrassData() {}
};
class ExtraDataList;
class TESObjectCELL {
public:
  char cellData[0x48];
  ExtraDataList *spExtraList;
  bool LoadGrassData();
  void GetDataXandY(int &, int &) const;
  CellGrassData *GetGrassData(BSInstanceTriShape *);
};
class ExtraDataList {
public:
  bool GetGIDBuffer(unsigned char *&, unsigned &);
  BSTArray<CellGrassData *> *GetGrassHandleArray(bool);
  void FreeGIDBuffer();
};
class GrassParam {
public:
  const char *pcGeomFilename;
  unsigned iGrassID;
  float fPositionRange, fHeightRange, fColorRange, fWaveOffsetRange,
      fWavePeriod;
  bool bVertexLighting, bUniformScaing, bFitToSlope, bWind;
  GrassParam();
};
class BSMultiStreamInstanceTriShape : public BSInstanceTriShape {
public:
  struct GroupHeader {
    char bounds[0x1c];
    unsigned uiNumInstances, uiInstanceSize;
  };
  void AddGroupQueued(const GroupHeader &, unsigned short *,
                      BSTArray<unsigned> &);
  unsigned AddGroup(const GroupHeader &, unsigned short *);
};
class BGSGrassManager {
public:
  bool AddCellGrassFromBuffer(TESObjectCELL &arCell);

private:
  BSInstanceTriShape *LoadGrassType(GrassParam *, int, int, uint64_t &,
                                    BSFixedString &);
};

class GrassBuffer {
public:
  unsigned char *cursor;
  unsigned char *end;
  void Read(void *output, unsigned size) {
    if (cursor < end) {
      unsigned count =
          cursor + size <= end ? size : static_cast<unsigned>(end - cursor);
      memcpy_s(output, size, cursor, count);
      cursor += count;
    }
  }
};

// src: PC_PDB_2019 0x140190b70
bool BGSGrassManager::AddCellGrassFromBuffer(TESObjectCELL &arCell) {
  unsigned char *pbuffer = 0;
  unsigned uibuffersize = 0;
  if (!arCell.LoadGrassData() ||
      !arCell.spExtraList->GetGIDBuffer(pbuffer, uibuffersize))
    return false;
  int icellx = 0, icelly = 0;
  arCell.GetDataXandY(icellx, icelly);
  int grassX = icellx / 12, grassY = icelly / 12;
  BSTArray<CellGrassData *> *records =
      arCell.spExtraList->GetGrassHandleArray(true);
  GrassBuffer buffer = {pbuffer, pbuffer + uibuffersize};
  unsigned uinumdata = 0;
  buffer.Read(&uinumdata, 4);
  records->reserve(records->size + uinumdata);
  for (unsigned i = 0; i < uinumdata; ++i) {
    char modelfilename[260];
    unsigned uimodelfilenamelen = 0;
    buffer.Read(&uimodelfilenamelen, 4);
    buffer.Read(modelfilename, uimodelfilenamelen);
    GrassParam gp;
    gp.pcGeomFilename = modelfilename;
    buffer.Read(&gp.fWavePeriod, 4);
    buffer.Read(&gp.iGrassID, 4);
    buffer.Read(&gp.bFitToSlope, 1);
    buffer.Read(&gp.bUniformScaing, 1);
    buffer.Read(&gp.bVertexLighting, 1);
    unsigned uinumgroups = 0;
    buffer.Read(&uinumgroups, 4);
    GrassModelKeyString grassName;
    uint64_t uitypekey;
    BSInstanceTriShape *shape =
        LoadGrassType(&gp, grassX, grassY, uitypekey, grassName);
    if (shape) {
      CellGrassData *record = arCell.GetGrassData(shape);
      if (!record) {
        record = new (MemoryManager::Instance().Allocate(
            sizeof(CellGrassData), 0, false)) CellGrassData;
        record->pTriShape = shape;
        record->uiGrassTypeKey = uitypekey;
        BSFixedString_operator_assign(&record->GrassModelKey, grassName);
        records->push_back(record);
      }
      for (unsigned group = 0; group < uinumgroups; ++group) {
        BSMultiStreamInstanceTriShape::GroupHeader gh;
        buffer.Read(&gh, sizeof(gh));
        unsigned short *instances =
            reinterpret_cast<unsigned short *>(buffer.cursor);
        buffer.cursor +=
            gh.uiNumInstances * gh.uiInstanceSize * sizeof(unsigned short);
        BSMultiStreamInstanceTriShape *multi =
            static_cast<BSMultiStreamInstanceTriShape *>(shape);
        if (BSMultiStreamInstanceTriShape_bQueuedGroupAttach)
          multi->AddGroupQueued(gh, instances, record->HandleA);
        else
          record->HandleA.append(multi->AddGroup(gh, instances));
      }
    } else
      i = uinumdata;
  }
  arCell.spExtraList->FreeGIDBuffer();
  return true;
}
}   // namespace ns_BGSGrassManager_AddCellGrassFromBuffer
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
