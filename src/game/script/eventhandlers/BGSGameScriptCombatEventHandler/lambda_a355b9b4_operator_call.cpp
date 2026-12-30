#include "f4_common.h"
#include "BSTArray.h"
#include "BSScript_IVirtualMachine.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "types/ScrapHeap.h"

class BGSProjectile;
typedef BSScript::IVirtualMachine VirtualMachine;
typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> RegisteredObject;

struct FilterVisit {
  bool &passed;
  const TESObjectREFR *&cause;
  const TESForm *&source;
  const BGSProjectile *&projectile;
  bool &powerHit, &sneakHit, &bashHit, &blockHit;
  const BSScript::IObjectHandlePolicy &policy;
  FilterVisit(bool &ok, const TESObjectREFR *&c, const TESForm *&s,
              const BGSProjectile *&p, bool &power, bool &sneak, bool &bash,
              bool &block, const BSScript::IObjectHandlePolicy &h)
      : passed(ok), cause(c), source(s), projectile(p), powerHit(power),
        sneakHit(sneak), bashHit(bash), blockHit(block), policy(h) {}
};
struct FilterArray : BSTArrayHeapAllocator, BSTArrayBase {};
extern void BSTArray_ConditionalRemove_lambda_d99059b8(FilterArray *, const FilterVisit &, bool);
struct HitFilterSet {
  long references;
  FilterArray filters;
  bool CheckFilterAndRemove(const TESObjectREFR *cause, const TESForm *source,
                            const BGSProjectile *projectile, bool powerHit,
                            bool sneakHit, bool bashHit, bool blockHit,
                            const BSScript::IObjectHandlePolicy &policy) {
    bool passed = false;

    BSTArray_ConditionalRemove_lambda_d99059b8(&filters,
                  FilterVisit(passed, cause, source, projectile, powerHit,
                              sneakHit, bashHit, blockHit, policy),
                  true);
    return passed;
  }
};
namespace BSScript {
class IStackCallbackFunctor : public BSIntrusiveRefCounted {
public:
  virtual ~IStackCallbackFunctor();
};
}
template<> class BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> {
public:
  BSScript::IStackCallbackFunctor *ptr;
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    BSScript::IStackCallbackFunctor *held = ptr;
    if (held && !_InterlockedDecrement(reinterpret_cast<long *>(&held->uiRefCount)))
      delete held;
  }
};
typedef BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> CompletionPtr;

struct HitArguments {
  const TESObjectREFR *target;
  VirtualMachine *vm;
  const TESObjectREFR *const *cause;
  const TESForm *const *source;
  const BGSProjectile *const *projectile;
  const bool *powerHit;
  const bool *sneakHit;
  const bool *bashHit;
  const bool *blockHit;
  const BSFixedString *material;
  void CopyHitData(const HitArguments &values) {
    source = values.source;
    projectile = values.projectile;
    powerHit = values.powerHit;
    sneakHit = values.sneakHit;
    bashHit = values.bashHit;
    blockHit = values.blockHit;
    material = values.material;
  }
  HitArguments() {}
  HitArguments(const TESObjectREFR &t, VirtualMachine &v,
               const TESObjectREFR *const &c, const TESForm *const &s,
               const BGSProjectile *const &p, const bool &power,
               const bool &sneak, const bool &bash, const bool &block,
               const BSFixedString &m)
      : target(&t), vm(&v), cause(&c), source(&s), projectile(&p),
        powerHit(&power), sneakHit(&sneak), bashHit(&bash), blockHit(&block),
        material(&m) {}
};

struct HitCallable;
struct CallableMethods {
  void *operations[4];
  void (*destroy)(HitCallable *, bool);
};
extern CallableMethods std_Func_impl_vftable_lambda_c09462a9;

template <class T> class BSTThreadScrapSTLAllocator {
public:
  BSTThreadScrapSTLAllocator() {}
  template<class U>
  BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
};
struct HitCallable {
  CallableMethods *methods;
  HitArguments args;
  typedef BSTThreadScrapSTLAllocator<HitCallable> Allocator;
  Allocator allocator;
  HitCallable(const HitArguments &values, const Allocator &a)
      : args(), allocator(a) {
    // Q14: Install the callback table before copying the captured references.
    CallableMethods *&dispatch = methods;
    dispatch = &std_Func_impl_vftable_lambda_c09462a9;
    args.target = values.target;
    args.vm = values.vm;
    args.cause = values.cause;
    args.CopyHitData(values);
  }
  // Allocation can return null. Only a successful allocation constructs the callback.
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().GetThreadScrapHeap()->Allocate(size, 8);
  }
};

typedef bool HitEventSignature(BSScrapArray<BSScript::Variable> &);
template<> class BSTThreadScrapFunction<HitEventSignature> {
public:
  void *inlineStorage[3];
  HitCallable *impl;
  typedef BSTThreadScrapSTLAllocator<void> Alloc;
  void Construct(const HitArguments &args, Alloc alloc) {
    HitCallable *p = new HitCallable(args, alloc);
    impl = p;
  }
  void Reset(const HitArguments &args, Alloc alloc) { Construct(args, alloc); }
  BSTThreadScrapFunction(const HitArguments &args) { Reset(args, Alloc()); }
  ~BSTThreadScrapFunction() {
    if (impl)
      impl->methods->destroy(impl, static_cast<void *>(impl) != inlineStorage);
  }
};
typedef BSTThreadScrapFunction<HitEventSignature> EventArguments;
extern BSFixedString sOnHitEventC;

// The visitor captures its arguments by reference and takes three parameters.
struct HitRegistrationVisitor {
  const TESObjectREFR *const &cause;
  const TESForm *const &source;
  const BGSProjectile *const &projectile;
  const bool &powerHit, &sneakHit, &bashHit, &blockHit;
  VirtualMachine &vm;
  const TESObjectREFR &target;
  const BSFixedString &material;
  unsigned operator()(const RegisteredObject &, HitFilterSet *const &,
                      bool &) const;
};

// src: PC_PDB_2019 0x1412eea80
unsigned HitRegistrationVisitor::operator()(
    const RegisteredObject &apRegisteredObj, HitFilterSet *const &apFilterSet,
    bool &arbRemove) const {
  arbRemove = true;
  HitFilterSet *set = apFilterSet;
  if (set) {
    if (set->CheckFilterAndRemove(cause, source, projectile, powerHit, sneakHit,
                                  bashHit, blockHit,
                                  vm.GetObjectHandlePolicy())) {
      HitArguments args(target, vm, cause, source, projectile, powerHit,
                        sneakHit, bashHit, blockHit, material);
      EventArguments pack(args);
      CompletionPtr completion;
      vm.DispatchMethodCall(apRegisteredObj, sOnHitEventC, pack, completion);
    }
    arbRemove = apFilterSet->filters.size == 0;
  }
  return 1;
}
