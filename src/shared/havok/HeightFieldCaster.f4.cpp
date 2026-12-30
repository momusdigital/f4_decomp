// Functions of shared/havok/HeightFieldCaster in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3A.h"
#include "TESObjectREFR.h"
#include "havok_base.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "types/bhkWorld.h"
#include "types/hknpBSMaterialProperties.h"

// @f4 0x140062bb0  shared/havok/HeightFieldCaster.cpp:273
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace ns_MakeNewHF {
#define NIPOINT3A_SPECIAL_MEMBERS

class TESObjectLAND {
public:
  struct LoadedData {
    char quadrants[0x6568];
    float minHeight;
  };
  char landRecord[64];
  LoadedData *loadedData;
  bool GetLandHeight(const NiPoint3 &, float &);
};
class TESObjectCELL {
public:
  // The world query calls the non-const overload on the cell.
  bhkWorld *GetHavokWorld();
  TESObjectLAND *GetLand();
  void GetWorldXandY(float &, float &) const;
};
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  T *m_pObject;
};
extern void BSCRC32_GenerateCRC_uint64(unsigned &, unsigned __int64, unsigned);
struct DisabledEntry;
struct DisabledTable {
  unsigned traits, capacity, freeCount, lastFree;
  DisabledEntry *sentinel;
  void *allocator;
  DisabledEntry *entries;
};
static inline unsigned Hash(TESObjectREFR *ref) {
  unsigned crc;
  BSCRC32_GenerateCRC_uint64(crc, reinterpret_cast<unsigned __int64>(ref), 0);
  return crc;
}
extern bool BSTScatterTableKernel_SetAt_TESObjectREFR_NiPointer(DisabledTable *self, DisabledEntry *apTable,
                          unsigned auiHashValue, TESObjectREFR *const &aKey,
                          const NiPointer<TESObjectREFR> &aValue,
                          NoOpPreviousValueFunctor &arPreviousValueHandler);
// Rehash takes the same kernel on insertion failure.
extern void BSTScatterTableBase_Rehash_TESObjectREFR_NiPointer(DisabledTable *);
// The caster transfers one reference. The table takes its own reference on
// insertion.
struct PickedReference {
  TESObjectREFR *ref;
  ~PickedReference() {
    if (ref)
      ref->BSHandleRefObject::DecRefCount();
  }
};
extern void BSTBTreePolicy_dtor_TESObjectREFR_BSTScrapSet(void *);
class HeightFieldCaster {
  char pickedReferences[32];
  TESObjectCELL *cell, *skyCell;
  hknpBSMaterialProperties *materialProperties;
  hkReferencedObject *shape;

public:
  float castHeight, radius, scaledDistance;
  HeightFieldCaster(TESObjectCELL *, hknpBSMaterialProperties *, float, float,
                    float);
  bool operator()(NiPoint3A &, NiPointer<TESObjectREFR> &, unsigned short &,
                  bool &);
  ~HeightFieldCaster() {
    if (shape)
      shape->removeReference();
    shape = 0;
    BSTBTreePolicy_dtor_TESObjectREFR_BSTScrapSet(pickedReferences);
  }
};

template <class K, class V, template <class, class> class Policy>
class BSTHashMap {
  void *allocator;
  DisabledTable kernel;

public:
  void SetAt(K key, const V &value) {
    DisabledTable &table = kernel;
    const unsigned hash = Hash(key);
    NoOpPreviousValueFunctor previous;
    while (!BSTScatterTableKernel_SetAt_TESObjectREFR_NiPointer(&table, table.entries, hash, key, value, previous))
      BSTScatterTableBase_Rehash_TESObjectREFR_NiPointer(&table);
  }
};
extern float NiPoint3_ZERO_z, fsphereRadC, fstepC;
typedef BSTHashMap<TESObjectREFR *, NiPointer<TESObjectREFR>,
                   BSTDefaultScatterTable>
    DisabledRefs;
// src: PC_PDB_2019 0x140062bb0
bool MakeNewHF(TESObjectCELL &arCell, float *apBuffer,
               unsigned short *apShapeTagBuffer,
               hknpBSMaterialProperties *apMaterialProperties,
               DisabledRefs &arDisableM) {
  bhkWorld *world = arCell.GetHavokWorld();
  TESObjectLAND *land = arCell.GetLand();
  bool allStrayed = true;
  if (!world || !land)
    return false;
  float baseHeight = land->loadedData ? land->loadedData->minHeight : 0.0f;
  __declspec(align(16)) NiPoint3A cellPos;
  arCell.GetWorldXandY(cellPos.x, cellPos.y);
  cellPos.z = 0.0f;
  __declspec(align(16)) NiPoint3A rcOffsets;
  rcOffsets.z = NiPoint3_ZERO_z;
  HeightFieldCaster caster(&arCell, apMaterialProperties, fsphereRadC,
                           2048.0f, 128.0f);
  unsigned index = 0;
  for (unsigned quadrant = 0; quadrant < 4; ++quadrant) {
    const float gridSpacing = _mm_cvtss_f32(_mm_load_ss(&fstepC));
    rcOffsets.y = (((quadrant >> 1) & 1) * 32) * gridSpacing;
    const float startX = ((quadrant & 1) * 32) * gridSpacing;
    for (size_t row = 0; row < 33; ++row) {
      rcOffsets.x = startX;
      for (size_t col = 0; col < 33; ++col) {
        __declspec(align(16)) NiPoint3A pos =
            _mm_add_ps(_mm_load_ps(&rcOffsets.x), _mm_load_ps(&cellPos.x));
        NiPointer<TESObjectREFR> spref;
        unsigned short materialData = 0xffff;
        float flandHeight;
        land->GetLandHeight(pos, flandHeight);
        pos.z = flandHeight + caster.castHeight;
        bool castSucceded = true;
        const bool hit = caster(pos, spref, materialData, castSucceded);
        const PickedReference pickedRef = {spref.m_pObject};
        if (hit) {
          if (pickedRef.ref)
            arDisableM.SetAt(pickedRef.ref, spref);
          if (flandHeight - pos.z >= 0.01f)
            pos.z = flandHeight;
        } else {
          pos.z = flandHeight;
        }
        allStrayed = allStrayed && castSucceded;
        apShapeTagBuffer[index] = materialData;
        rcOffsets.x += fstepC;
        apBuffer[index] = pos.z - baseHeight;
        ++index;
      }
      rcOffsets.y += fstepC;
    }
  }
  return allStrayed;
}
}   // namespace ns_MakeNewHF
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
