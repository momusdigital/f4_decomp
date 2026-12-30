// Functions of shared/havok/HeightFieldCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "TESObjectREFR.h"
#include "havok_base.h"
#include "types/BSTObjectArenaScrapAlloc.h"

// @f4 0x1400654f0
template <class T> class BSTScrapSet { public: struct Entry {}; };
template <class K, class V, class E, class A, int N, int M>
class BSTBTreePolicy {
public:
    ~BSTBTreePolicy();
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};
class hkpHeightFieldCasterShape : public hkReferencedObject {};
class HeightFieldCaster {
public:
    ~HeightFieldCaster();
    BSTBTreePolicy<TESObjectREFR*, TESObjectREFR*, BSTScrapSet<TESObjectREFR*>::Entry, BSTObjectArenaScrapAlloc, 128, 0> m_refs;   // 00
    hkRefPtr<hkpHeightFieldCasterShape> m_shape;   // 38
};

// src: PC_PDB_2019 0x1400654f0
HeightFieldCaster::~HeightFieldCaster() {
}
