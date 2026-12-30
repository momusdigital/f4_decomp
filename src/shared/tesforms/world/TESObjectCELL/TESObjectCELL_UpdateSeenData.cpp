#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "types/INTERIOR_DATA.h"

class SeenData;
class ExtraDataList {
public:
  float GetNorthRotation();
  SeenData* GetSeenData() const;
  void SetSeenData(SeenData* apData);
};

extern __declspec(thread) unsigned etMemContextS;
extern float TESObjectCELL_fSeenDataUpdateRadius_uValue_str;

class SeenData {
public:
  char bits[0x28];
  SeenData();
  bool UpdateSeenData(const NiPoint3& aCoord, const NiPoint3& aSeenStart);
  // Allocation can return null. Only construct a section on success.
  void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};

class IntSeenData : public SeenData {};

struct CellExteriorData {
  char grid[0x1c];
  float worldX, worldY;
};

class TESObjectCELL : public TESForm {
public:
  char fullName[0x10];
  BSSpinLock GrassCreateLock, GrassTaskLock;
  unsigned short sCellFlags, sCellGameFlags;
  unsigned char cCellState;
  bool bAutoWaterLoaded, bCellDetached;
  BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
  void *pCellData;
  IntSeenData* GetIntSeenSection(char acSectionX, char acSectionY, bool abCreate);
  void UpdateSeenData(const NiPoint3 &aCoord);
};
static inline float sectionStart(int section) {
  return static_cast<float>(section * 4096 + 2048);
}
static inline char sectionIndex(float value) {
  return static_cast<char>((static_cast<int>(value) - 2048) >> 12);
}
template <unsigned N>
static inline void updateSections(IntSeenData *(&pdata)[N],
                                  const NiPoint3 (&pstart)[N],
                                  const NiPoint3 &coord) {
  for (int i = 0; i < static_cast<int>(N) && pdata[i]; ++i)
    pdata[i]->UpdateSeenData(coord, pstart[i]);
}
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
  ~MemoryContext() { etMemContextS = previous; }
};

// src: PC_PDB_2019 0x1403c13f0
void TESObjectCELL::UpdateSeenData(const NiPoint3 &aCoord) {
  MemoryContext context(103);
  if (sCellFlags & 1) {
    NiPoint3 shiftcoord = aCoord;
    float rotation = spExtraList.pPtr->GetNorthRotation();
    if (rotation != 0.0f) {
      IntSeenData *pdata[9];
      memset(pdata, 0, sizeof(pdata));
      NiPoint3 pstart[9];
      memset(pstart, 0, sizeof(pstart));
      char x = sectionIndex(shiftcoord.x), y = sectionIndex(shiftcoord.y);
      int index = 0;
      for (char dx = -1; dx <= 1; ++dx) {
        for (char dy = -1; dy <= 1; ++dy) {
          pdata[index] = GetIntSeenSection(x + dx, y + dy, true);
          pstart[index] = NiPoint3(sectionStart(x + dx), sectionStart(y + dy),
                                   shiftcoord.z);
          ++index;
        }
      }
      updateSections(pdata, pstart, shiftcoord);
    } else {
      IntSeenData *pdata[4];
      memset(pdata, 0, sizeof(pdata));
      NiPoint3 pstart[4] = {NiPoint3(0, 0, 0), NiPoint3(0, 0, 0),
                            NiPoint3(0, 0, 0), NiPoint3(0, 0, 0)};
      char x = sectionIndex(shiftcoord.x), y = sectionIndex(shiftcoord.y);
      pdata[0] = GetIntSeenSection(x, y, true);
      NiPoint3 start(sectionStart(x), sectionStart(y), shiftcoord.z);
      NiPoint3 end(sectionStart(x + 4096), sectionStart(y + 4096), shiftcoord.z);
      pstart[0] = start;
      char dx = 0, dy = 0;
      if (shiftcoord.x - TESObjectCELL_fSeenDataUpdateRadius_uValue_str <= start.x)
        dx = -1;
      else if (shiftcoord.x + TESObjectCELL_fSeenDataUpdateRadius_uValue_str >= end.x)
        dx = 1;
      if (shiftcoord.y - TESObjectCELL_fSeenDataUpdateRadius_uValue_str <= start.y)
        dy = -1;
      else if (shiftcoord.y + TESObjectCELL_fSeenDataUpdateRadius_uValue_str >= end.y)
        dy = 1;
      int index = 1;
      if (dx) {
        pstart[index] = NiPoint3(sectionStart(x + dx), start.y, shiftcoord.z);
        pdata[index++] = GetIntSeenSection(x + dx, y, true);
      }
      if (dy) {
        pstart[index] = NiPoint3(start.x, sectionStart(y + dy), shiftcoord.z);
        pdata[index++] = GetIntSeenSection(x, y + dy, true);
      }
      if (dx && dy) {
        pstart[index] =
            NiPoint3(sectionStart(x + dx), sectionStart(y + dy), shiftcoord.z);
        pdata[index] = GetIntSeenSection(x + dx, y + dy, true);
      }
      updateSections(pdata, pstart, shiftcoord);
    }
  } else {
    SeenData *pdata = spExtraList.pPtr->GetSeenData();
    if (!pdata) {
      pdata = new SeenData;
      spExtraList.pPtr->SetSeenData(pdata);
      AddChange(0x80000000);
    }
    NiPoint3 cellstart;
    if (!(sCellFlags & 1) && pCellData) {
      CellExteriorData* exterior = static_cast<CellExteriorData*>(pCellData);
      cellstart.x = exterior->worldX;
      cellstart.y = exterior->worldY;
    } else {
      cellstart.x = 0;
      cellstart.y = 0;
    }
    cellstart.z = aCoord.z;
    if (pdata->UpdateSeenData(aCoord, cellstart)) {
      spExtraList.pPtr->SetSeenData(0);
      sCellGameFlags &= ~1u;
      RemoveChange(0x80000000);
      sCellGameFlags |= 1;
      AddChange(2);
    }
  }
}
