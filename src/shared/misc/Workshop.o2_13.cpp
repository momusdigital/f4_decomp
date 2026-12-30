// Functions of shared/misc/Workshop in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"

// @f4 0x140202550  shared/misc/Workshop.cpp:2620
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS

class ActorValue {
public:
  char values[0x340];
  ActorValueInfo *powerGenerated;
  char otherValues[0x408 - 0x348];
  ActorValueInfo *inputCount;
};
class ActorValueReader {
public:
  virtual ~ActorValueReader();
  virtual float GetActorValue(const ActorValueInfo &) const = 0;
  virtual float GetPermanentActorValue(const ActorValueInfo &) const = 0;
  virtual float GetBaseActorValue(const ActorValueInfo &) const = 0;
};
struct PowerInputArray : BSTArrayHeapAllocator, BSTArrayBase {
  __forceinline PowerInputArray() throw() {}
  void *operator new(size_t bytes) throw() {
    return MemoryManager::Instance().Allocate(bytes, 0, false);
  }
  void *BSTArray_scalar_deleting_dtor_BSTTuple3(unsigned);
};
struct VisitPowerInputs {
  TESObjectREFR *&owner;
  PowerInputArray *&inputs;
  VisitPowerInputs(TESObjectREFR *&refr, PowerInputArray *&array)
      : owner(refr), inputs(array) {}
};
struct InputMap {
  void *storagePolicy;
  unsigned tableData[6];
  void *entries;
  bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectREFR_BSTArray_Workshop(void *, unsigned, TESObjectREFR *const &,
                     PowerInputArray *const &, struct IgnoreOldInputs &);
  void BSTScatterTableBase_Rehash_BSTTuple3();
};
struct IgnoreOldInputs {};
struct NetworkInputs {
  void *mapPolicy;
  InputMap inputs;
};
class WireSet;
struct ConnectionState {
  TESObjectREFR *&changedReference;
  const bool &interrupts;
  WireSet &disconnected;
};
struct PowerNode {
  unsigned formID;
};
struct CollectPowerNode {
  ConnectionState &state;
  void *generators;
  void *interrupted;
  NetworkInputs &network;
  unsigned operator()(const PowerNode &arNode) const;
};
extern TESForm *TESForm_GetFormByNumericID(unsigned);
extern ActorValue &BSTSingletonImplicit_ActorValue_QInstance();
extern bool PowerUtils_ItemInterruptsPower(TESObjectREFR &);
extern bool Workshop_lambda_58352a7c_operator_call(WireSet *, TESObjectREFR *);
extern unsigned AddUnique_TESObjectREFR_BSScrapArrayAllocator(void *, TESObjectREFR *const &);
extern bool BSTBTreePolicy_SetAtImpl_TESObjectREFR_BSTScrapSet(void *, TESObjectREFR *const &,
                          TESObjectREFR *const &);
extern void ExtraDataList_ForEachPowerLink_lambda_8ba356db(ExtraDataList *, const VisitPowerInputs &);
extern void BSCRC32_GenerateCRC_uint64(unsigned &, uint64_t, unsigned);
inline unsigned HashReference(TESObjectREFR *ref) {
  unsigned hash;
  BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<uint64_t>(ref), 0);
  return hash;
}
inline float GeneratedPower(TESObjectREFR &ref) {
  ActorValueInfo *info = BSTSingletonImplicit_ActorValue_QInstance().powerGenerated;
  ActorValueReader &values =
      reinterpret_cast<ActorValueReader &>(static_cast<ActorValueOwner &>(ref));
  return values.GetBaseActorValue(*info);
}
inline float RequiredInputs(TESObjectREFR &ref) {
  ActorValueInfo *info = BSTSingletonImplicit_ActorValue_QInstance().inputCount;
  return ref.GetActorValue(*info);
}

// <lambda_ad2bacf630a3b2a6c2dc56862e4d85e3>::operator()
// src: PC_PDB_2019 0x140202550
unsigned CollectPowerNode::operator()(const PowerNode &arNode) const {
  TESObjectREFR *prefr =
      static_cast<TESObjectREFR *>(TESForm_GetFormByNumericID(arNode.formID));
  TESObjectREFR *found = prefr;
  if (found) {
    if (GeneratedPower(*found) > 0) {
      ConnectionState &changes = state;
      TESObjectREFR *source = prefr;
      bool interrupts =
          changes.changedReference &&
                  changes.changedReference->iFormID == source->iFormID
              ? changes.interrupts
              : PowerUtils_ItemInterruptsPower(*source);
      if (!interrupts && !Workshop_lambda_58352a7c_operator_call(&changes.disconnected, source))
        AddUnique_TESObjectREFR_BSScrapArrayAllocator(generators, prefr);
      else
        BSTBTreePolicy_SetAtImpl_TESObjectREFR_BSTScrapSet(interrupted, prefr, prefr);
    }
    TESObjectREFR *nodeRef = prefr;
    if (nodeRef && static_cast<int>(RequiredInputs(*nodeRef))) {
      PowerInputArray *pinputsA = new PowerInputArray;
      if (pinputsA) {
        ExtraDataList *extra = prefr->spExtraList.pPtr;
        ExtraDataList_ForEachPowerLink_lambda_8ba356db(extra, VisitPowerInputs(prefr, pinputsA));
        if (pinputsA->size) {
          InputMap &map = network.inputs;
          unsigned hash = HashReference(prefr);
          IgnoreOldInputs handler;
          while (
              !map.BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectREFR_BSTArray_Workshop(map.entries, hash, prefr, pinputsA, handler))
            map.BSTScatterTableBase_Rehash_BSTTuple3();
        } else
          pinputsA->BSTArray_scalar_deleting_dtor_BSTTuple3(1);
      }
    }
  }
  return 1;
}
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
