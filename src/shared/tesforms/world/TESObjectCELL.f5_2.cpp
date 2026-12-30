// Functions of shared/tesforms/world/TESObjectCELL in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#define NIREFOBJECT_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint2.h"
#include "NiObject.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <intrin.h>
#include <math.h>
#include "NiPointer.h"
#include "types/EXTERIOR_DATA.h"

// @f4 0x1403b7b30  shared/tesforms/world/TESObjectCELL.cpp:14771
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIREFOBJECT_SPECIAL_MEMBERS")
#define NIREFOBJECT_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, const void *__restrict apData, unsigned int aiByteCount, unsigned int aInitialValue);
void GenerateCRC(unsigned int &aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}


class NiBound {
public:
  NiPoint3 m_kCenter;
  union {
    float m_fRadius;
    int m_iRadiusAsInt;
  };
  NiBound(const NiBound &arBound) {
    m_kCenter.x = arBound.m_kCenter.x;
    m_kCenter.y = arBound.m_kCenter.y;
    m_kCenter.z = arBound.m_kCenter.z;
    m_fRadius = arBound.m_fRadius;
  }
};


class NiNode;
class NiAVObject : public NiRefObject {
public:
  char objectNET[0x18];
  NiNode *m_pkParent;
  char transforms[0x80];
  NiBound m_kWorldBound;
  char more[0x60];
};

template <class T> class NiTObjectArray {
public:
  void *vtbl;
  T *m_pBase;
  unsigned short m_usMaxSize;
  unsigned short m_usSize;
  unsigned short m_usESize;
  unsigned short m_usGrowBy;
  unsigned short GetSize() const { return m_usSize; }
  const T &GetAt(unsigned short usIndex) const { return m_pBase[usIndex]; }
};

class NiNode : public NiAVObject {
public:
  NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

class BSMultiBoundShape : public NiObject {
public:
  enum BSMBCullResult {};
  enum BSMBIntersectResult {};
  ~BSMultiBoundShape() {}
  BSMBCullResult kCullResult;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
  NiPoint3A &operator=(const NiPoint3 &arPoint) {
    x = arPoint.x;
    y = arPoint.y;
    z = arPoint.z;
    return *this;
  }
};

class BSMultiBoundAABB : public BSMultiBoundShape {
public:
  BSMultiBoundAABB();
  ~BSMultiBoundAABB() {}
  virtual void SetCenter(const NiPoint3 &arCenter);
  virtual BSMBIntersectResult CheckBound(const NiBound &aTargetBound) const;
  NiPoint3A Center;
  NiPoint3A HalfExtents;
};

class TESBoundObject : public TESForm {
public:
  bool TestFormFlag4() const { return ((iFormFlags >> 4) & 1) != 0; }
};

class TESObjectREFR : public TESForm {
public:
  virtual void unresolved_vfunc_74();
  virtual void unresolved_vfunc_75();
  virtual void unresolved_vfunc_76();
  virtual void unresolved_vfunc_77();
  virtual void unresolved_vfunc_78();
  virtual void unresolved_vfunc_79();
  virtual void unresolved_vfunc_80();
  virtual void unresolved_vfunc_81();
  virtual void unresolved_vfunc_82();
  virtual void unresolved_vfunc_83();
  virtual void unresolved_vfunc_84();
  virtual void unresolved_vfunc_85();
  virtual void unresolved_vfunc_86();
  virtual void unresolved_vfunc_87();
  virtual void unresolved_vfunc_88();
  virtual void unresolved_vfunc_89();
  virtual void unresolved_vfunc_90();
  virtual void unresolved_vfunc_91();
  virtual void unresolved_vfunc_92();
  virtual void unresolved_vfunc_93();
  virtual void unresolved_vfunc_94();
  virtual void unresolved_vfunc_95();
  virtual void unresolved_vfunc_96();
  virtual void unresolved_vfunc_97();
  virtual void unresolved_vfunc_98();
  virtual void unresolved_vfunc_99();
  virtual void unresolved_vfunc_100();
  virtual void unresolved_vfunc_101();
  virtual void unresolved_vfunc_102();
  virtual void unresolved_vfunc_103();
  virtual void unresolved_vfunc_104();
  virtual void unresolved_vfunc_105();
  virtual void unresolved_vfunc_106();
  virtual void unresolved_vfunc_107();
  virtual void unresolved_vfunc_108();
  virtual void unresolved_vfunc_109();
  virtual void unresolved_vfunc_110();
  virtual void unresolved_vfunc_111();
  virtual void unresolved_vfunc_112();
  virtual void unresolved_vfunc_113();
  virtual void unresolved_vfunc_114();
  virtual void unresolved_vfunc_115();
  virtual void unresolved_vfunc_116();
  virtual void unresolved_vfunc_117();
  virtual void unresolved_vfunc_118();
  virtual void unresolved_vfunc_119();
  virtual void unresolved_vfunc_120();
  virtual void unresolved_vfunc_121();
  virtual void unresolved_vfunc_122();
  virtual void unresolved_vfunc_123();
  virtual void unresolved_vfunc_124();
  virtual void unresolved_vfunc_125();
  virtual void unresolved_vfunc_126();
  virtual void unresolved_vfunc_127();
  virtual void unresolved_vfunc_128();
  virtual void unresolved_vfunc_129();
  virtual void unresolved_vfunc_130();
  virtual void unresolved_vfunc_131();
  virtual void unresolved_vfunc_132();
  virtual void unresolved_vfunc_133();
  virtual void unresolved_vfunc_134();
  virtual void unresolved_vfunc_135();
  virtual void unresolved_vfunc_136();
  virtual void unresolved_vfunc_137();
  virtual void unresolved_vfunc_138();
  virtual void unresolved_vfunc_139();
  virtual NiAVObject *Get3D() const;
  char refData[0xc0];
  TESBoundObject *pObjectReference;
};

template <class K, class V> class BSTScrapHashMap {
public:
  struct Entry {
    K key;
    V value;
    Entry *pNext;
  };
  unsigned __int64 uiPad;
  unsigned int uiSize;
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned int uiLastFree;
  Entry *pSentinel;
  void *pThreadScrapHeap;
  Entry *pEntries;

  const Entry *Find(unsigned int auiHash, const K &arKey) const {
    const Entry *presult = 0;
    const Entry *ptable = pEntries;
    if (ptable) {
      const Entry *pentry = &ptable[auiHash & (uiCapacity - 1)];
      if (pentry && pentry->pNext) {
        do {
          if (pentry->key == arKey) {
            presult = pentry;
            break;
          }
          pentry = pentry->pNext;
        } while (pentry && pentry != pSentinel);
      }
    }
    return presult;
  }
  bool GetAt(const K &arKey, V &arValueOut) const {
    unsigned int uihash;
    BSCRC32::GenerateCRC(uihash, reinterpret_cast<unsigned __int64>(arKey), 0);
    const Entry *pentry = Find(uihash, arKey);
    bool bfound = pentry != 0;
    if (bfound)
      arValueOut = pentry->value;
    return bfound;
  }
};


struct LOADED_CELL_DATA {
  char cellData[0x1c0];
  NiPointer<NiNode> spCell3D;
};

class TESObjectLAND {
public:
  NiPoint2 GetMinMaxLandHeight();
};

extern Setting uDefaultCombinedObjectLevelsXY;
extern Setting uDefaultCombinedObjectLevelsZ;
extern Setting fSmallObjectSize;

class ExtraDataList;
class TESObjectCELL : public TESForm {
public:
  char fullNameAndLocks[0x20];
  unsigned short sCellFlags;
  unsigned short sCellGameFlags;
  unsigned char cCellState;
  bool bAutoWaterLoaded;
  bool bCellDetached;
  ExtraDataList* spExtraList;
  EXTERIOR_DATA *pCellDataExterior;
  char cellData[0x78];
  LOADED_CELL_DATA *pLoadedData;

  bool IsInterior() const { return (sCellFlags & 1) != 0; }
  int GetDataX() const { return (!IsInterior() && pCellDataExterior) ? pCellDataExterior->iCellX : 0; }
  int GetDataY() const { return (!IsInterior() && pCellDataExterior) ? pCellDataExterior->iCellY : 0; }
  NiNode *GetNode(unsigned short ausIndex) const {
    if (pLoadedData && pLoadedData->spCell3D && ausIndex < pLoadedData->spCell3D->m_kChildren.GetSize())
      return static_cast<NiNode *>(static_cast<NiAVObject *>(pLoadedData->spCell3D->m_kChildren.GetAt(ausIndex)));
    return 0;
  }
  unsigned int GetCombinedObjectLevelsXY() const {
    unsigned int uilevels = 0;
    if (!IsInterior()) {
      uilevels = uDefaultCombinedObjectLevelsXY.uValue.u;
      if (uilevels > 5)
        uilevels = 5;
      else if (uilevels < 1)
        uilevels = 1;
    }
    return uilevels;
  }
  unsigned int GetCombinedObjectLevelsZ() const {
    unsigned int uilevels = 0;
    if (!IsInterior()) {
      uilevels = uDefaultCombinedObjectLevelsZ.uValue.u;
      if (uilevels > 5)
        uilevels = 5;
      else if (uilevels < 1)
        uilevels = 1;
    }
    return uilevels;
  }

  TESObjectLAND *GetLand();
  NiNode *CombinedObjectNode() const;
  unsigned int CalcCollectedObjectKeyForRef(const TESObjectREFR &arRef,
                                            const BSTScrapHashMap<NiNode *, TESObjectREFR *> &arNodeToPortalGraphRefMap);
};

// src: PC_PDB_2019 0x1403b7b30
unsigned int TESObjectCELL::CalcCollectedObjectKeyForRef(
    const TESObjectREFR &arRef, const BSTScrapHashMap<NiNode *, TESObjectREFR *> &arNodeToPortalGraphRefMap) {
  unsigned int uikey = 0;
  if (!IsInterior()) {
    NiPoint2 klandminmax = GetLand()->GetMinMaxLandHeight();
    NiPoint3 pos(static_cast<float>(GetDataX() << 12), static_cast<float>(GetDataY() << 12), klandminmax.x);
    const NiBound &kworldbound = arRef.Get3D()->m_kWorldBound;
    NiBound kbound(kworldbound);
    kbound.m_iRadiusAsInt = kworldbound.m_iRadiusAsInt;
    kbound.m_kCenter.x -= pos.x;
    kbound.m_kCenter.y -= pos.y;
    unsigned int ktempquad[5];
    memset(static_cast<void *>(ktempquad), 0, sizeof(ktempquad));
    kbound.m_kCenter.z -= pos.z;
    unsigned int uilevelsxy = GetCombinedObjectLevelsXY();
    float fsizexy = 1.0f / uilevelsxy;
    unsigned int uilevelsz = GetCombinedObjectLevelsZ();
    float fsizez = 1.0f / uilevelsz;
    BSMultiBoundAABB kaabb;
    kaabb.HalfExtents = NiPoint3(fsizexy * 2048.0f, fsizexy * 2048.0f, fsizez * 2048.0f);
    for (unsigned int i = 0; i < uilevelsxy; ++i) {
      for (unsigned int j = 0; j < uilevelsxy; ++j) {
        for (unsigned int k = 0; k < uilevelsz; ++k) {
          NiPoint3 center((fsizexy * 2.0f * i + fsizexy) * 2048.0f, (fsizexy * 2.0f * j + fsizexy) * 2048.0f,
                          (fsizez * 2.0f * k + fsizez) * 2048.0f);
          kaabb.SetCenter(center);
          if (kaabb.CheckBound(kbound))
            ktempquad[k] |= 1 << (i * (uilevelsxy + 1) + j);
        }
      }
    }
    BSCRC32::GenerateCRC(uikey, ktempquad, sizeof(ktempquad), 0);
    uikey >>= 2;
    NiNode *pparent = arRef.Get3D()->m_pkParent;
    if (pparent == GetNode(9) || fSmallObjectSize.uValue.f > arRef.Get3D()->m_kWorldBound.m_fRadius)
      uikey |= 0x40000000;
  } else {
    uikey = 0xffffffff;
    NiNode *pparent = arRef.Get3D()->m_pkParent;
    if (pparent) {
      if (pparent == GetNode(3) || pparent == CombinedObjectNode()) {
        uikey = 0;
      } else {
        TESObjectREFR *pref;
        if (arNodeToPortalGraphRefMap.GetAt(pparent, pref) && pref)
          uikey = pref->iFormID;
      }
    }
    bool bnoparent = uikey == 0xffffffff;
    if (bnoparent || !uikey) {
      NiPoint3 pos = arRef.Get3D()->m_kWorldBound.m_kCenter;
      pos.x = static_cast<float>(static_cast<int>(floorf(pos.x)) & 0xfffffe00);
      pos.y = static_cast<float>(static_cast<int>(floorf(pos.y)) & 0xfffffe00);
      pos.z = static_cast<float>(static_cast<int>(floorf(pos.z)) & 0xfffffe00);
      BSCRC32::GenerateCRC(uikey, &pos, sizeof(pos), 0);
      uikey >>= 2;
      if (bnoparent)
        uikey |= 0x40000000;
    }
  }
  if (arRef.pObjectReference->TestFormFlag4())
    uikey |= 0x80000000;
  return uikey;
}
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIREFOBJECT_SPECIAL_MEMBERS")
