// Functions of game/magic/ScriptEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "TESObjectREFR.h"
#include "MagicTarget.h"
#include "BSPointerHandle.h"
#include "types/EffectItem.h"

// @f4 0x140c7ec80  game/magic/ScriptEffect.cpp:70
namespace ns_ScriptEffect_Instantiate {
class Actor;
class MagicItem;
extern __declspec(thread) int etMemContextS;
struct Context { int previous;Context(int value):previous(etMemContextS){etMemContextS=value;}~Context(){etMemContextS=previous;} };

extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
extern void* ScriptEffect_vftable[];struct Base_ActiveEffect_ctor{void** vtable;char fields[0x90];Base_ActiveEffect_ctor(void*,void*,EffectItem*);};
struct Object:Base_ActiveEffect_ctor{void* item;void* extra;Object(void* a,void*b,EffectItem*c):Base_ActiveEffect_ctor(a,b,c){vtable=ScriptEffect_vftable;item=c->GetScript();extra=0;}static void* operator new(size_t n){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);return MemoryManager_Instance_cbuffer.MemoryManager_Allocate(n,0,false);}};
Object* ScriptEffect_Instantiate(Actor* apCaster,MagicItem* apSpell,EffectItem*apEffect){Context context(0x5c);return new Object(apCaster,apSpell,apEffect);}
}   // namespace ns_ScriptEffect_Instantiate

// @f4 0x140c7f760  game/magic/ScriptEffect.cpp:165
namespace ns_FindExplosionFunctor_operator_call {
// src: PC_PDB_2019 0x140c7f760

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}





template <int A, int B>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& rhs) : iHandle(rhs.iHandle) {}
    unsigned int iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class BGSExplosion;


class Explosion : public TESObjectREFR {
public:
    BGSExplosion* GetExplosionBase();
    // Handle of the reference that caused the explosion; the members before it are not modelled here.
    enum { kOwnerHandleOffset = 0x590 };
    unsigned int GetOwnerHandle() const { return *(const unsigned int*)((const char*)this + kOwnerHandleOffset); }
};

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspSmartPointerOut);
};

// unbound resolver for reference handles
__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const unsigned int* apHandle, NiPointer<TESObjectREFR>& aspOut);

inline NiPointer<TESObjectREFR> GetOwnerRef(unsigned int auiHandle)
{
    NiPointer<TESObjectREFR> sp;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&auiHandle, sp);
    return sp;
}

class FindExplosionFunctor {
public:
    BSContainer::ForEachResult operator()(BSPointerHandle<Explosion> ahExplosion);
    BGSExplosion* pExplosionBase;
    NiPointer<TESObjectREFR> spOwner;
    NiPointer<Explosion> spFoundExplosion;
};

BSContainer::ForEachResult FindExplosionFunctor::operator()(BSPointerHandle<Explosion> ahExplosion)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    NiPointer<Explosion> spexplosion;
    BSPointerHandleManagerInterface<Explosion, HandleManager>::GetSmartPointer(ahExplosion, spexplosion);
    if (spexplosion && spexplosion->GetExplosionBase() == pExplosionBase
        && GetOwnerRef(spexplosion->GetOwnerHandle()) == spOwner) {
        spFoundExplosion = spexplosion;
        eResult = BSContainer::kStop;
    }
    return eResult;
}
}   // namespace ns_FindExplosionFunctor_operator_call

// @f4 0x140c7f980  game/magic/ScriptEffect.cpp:209
namespace ns_ScriptedRefEffect_CheckTarget {
extern const unsigned BSUntypedPointerHandle_21_5_hNull;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  struct Methods {
    void *precedingMethods[125];
    MagicTarget *(*GetMagicTarget)(TESObjectREFR *);
  };
  MagicTarget *GetMagicTarget() {
    return (*reinterpret_cast<Methods **>(this))->GetMagicTarget(this);
  }
};
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  explicit NiPointer(T *object) : m_pObject(object) {
    if (object)
      object->IncRefCount();
  }
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(BSUntypedPointerHandle_21_5_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefrHandles;

class Actor;
class Explosion;
class BGSExplosion;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>
    ExplosionHandle;
class Actor : public TESObjectREFR {
public:
  ActorHandle GetActorHandle() throw();
};
namespace BSContainer {
enum ForEachResult { Stop, Continue };
}
class FindExplosionFunctor {
public:
  BGSExplosion *pExplosionBase;
  NiPointer<TESObjectREFR> spOwner;
  NiPointer<Explosion> spFoundExplosion;
  FindExplosionFunctor(BGSExplosion *base, Actor *owner)
      : pExplosionBase(base), spOwner(owner) {}
  BSContainer::ForEachResult operator()(ExplosionHandle) throw();
};
struct IteratorBase {
  ~IteratorBase() {}
};
template <class T> struct ArrayIterator : IteratorBase {
  T *current;
  explicit ArrayIterator(T *p) : current(p) {}
  T &operator*() const { return *current; }
  bool operator!=(const ArrayIterator &rhs) const {
    return current != rhs.current;
  }
  ArrayIterator &operator++() {
    ++current;
    return *this;
  }
};
template <class T> struct ExplosionArray : BSTArrayHeapAllocator, BSTArrayBase {
  ArrayIterator<T> begin() {
    T *p = 0;
    if (size)
      p = static_cast<T *>(data);
    return ArrayIterator<T>(p);
  }
  ArrayIterator<T> end() {
    return ArrayIterator<T>(!size ? 0 : static_cast<T *>(data) + size);
  }
};
class Explosion : public TESObjectREFR {
public:
  char explosionState[0x590 - 0x30];
  ObjectHandle hOwner;
  ObjectHandle hExplodedRef;
  BGSExplosion *GetExplosionBase() throw();
  NiPointer<TESObjectREFR> GetOwner() const {
    NiPointer<TESObjectREFR> owner;
    const ObjectHandle ownerHandle = hOwner;
    RefrHandles::GetSmartPointer(ownerHandle, owner);
    return owner;
  }
  ObjectHandle hCreatedRef;
  class Manager {
  public:
    unsigned managerState;
    BSSpinLock ExplosionLock;
    ExplosionArray<ExplosionHandle> Explosions;
    __forceinline void ForEachExplosion(FindExplosionFunctor &visitor) {
      BSAutoLock<BSSpinLock> guard(ExplosionLock);
      for (auto &explosion : Explosions)
        if (visitor(explosion) != BSContainer::Continue)
          break;
    }
  };
};
// @f4-second-body 0x140c7f760
BSContainer::ForEachResult
FindExplosionFunctor::operator()(ExplosionHandle ahExplosion) throw() {
  BSContainer::ForEachResult result = BSContainer::Continue;
  NiPointer<Explosion> spexplosion;
  BSPointerHandleManagerInterface<Explosion, HandleManager>::GetSmartPointer(
      ahExplosion, spexplosion);
  if (spexplosion &&
      spexplosion.m_pObject->GetExplosionBase() == pExplosionBase &&
      spexplosion.m_pObject->GetOwner().m_pObject == spOwner.m_pObject) {
    spFoundExplosion = spexplosion.m_pObject;
    result = BSContainer::Stop;
  }
  return result;
}
extern Explosion::Manager *BSTSingletonSDMBase_pinstanceS_Explosion;
class EffectSetting {
public:
  char formData[0x70];
  struct EffectSettingData {
    char effectData[0x78];
    BGSExplosion *pExplosion;
  } data;
};
namespace ActiveEffectFactory {
struct CheckTargetArgs {
  MagicTarget *pTarget;
  Actor *pCaster;
  float fMagnitude;
  EffectSetting *pEffect;
};
} // namespace ActiveEffectFactory
class ScriptedRefEffect {
public:
  static bool CheckTarget(ActiveEffectFactory::CheckTargetArgs &arArgs);
};
// src: PC_PDB_2019 0x140c7f980
bool ScriptedRefEffect::CheckTarget(
    ActiveEffectFactory::CheckTargetArgs &arArgs) {
  bool valid = false;
  if (arArgs.pEffect && arArgs.pEffect->data.pExplosion) {
    const ActorHandle hcaster =
        arArgs.pCaster ? ActorHandle(arArgs.pCaster->GetActorHandle())
                       : ActorHandle();
    NiPointer<Actor> caster;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
        hcaster, caster);
    FindExplosionFunctor findExplosion(arArgs.pEffect->data.pExplosion,
                                       caster.m_pObject);
    BSTSingletonSDMBase_pinstanceS_Explosion->ForEachExplosion(findExplosion);
    if (findExplosion.spFoundExplosion) {
      const ObjectHandle targetHandle =
          findExplosion.spFoundExplosion.m_pObject->hCreatedRef;
      NiPointer<TESObjectREFR> sptarget;
      RefrHandles::GetSmartPointer(targetHandle, sptarget);
      valid =
          sptarget && sptarget.m_pObject->GetMagicTarget() == arArgs.pTarget;
    }
  }
  return valid;
}
}   // namespace ns_ScriptedRefEffect_CheckTarget

// @f4 0x140c7fcf0  game/magic/ScriptEffect.cpp:198
namespace ns_ScriptedRefEffect_Instantiate {
class Actor;
class EffectItem;
class MagicItem;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

static inline void* HeapAllocate(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

void* GetLightBaseForm(const void* form);

class ActiveEffectBase_ActiveEffect_ctor {
public:
    ActiveEffectBase_ActiveEffect_ctor(void* caster, void* target, void* effect) throw();
    virtual void Unk00();
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
};

class ScriptEffect : public ActiveEffectBase_ActiveEffect_ctor {
public:
    ScriptEffect(void* caster, void* target, void* effect)
        : ActiveEffectBase_ActiveEffect_ctor(caster, target, effect), lightBase(GetLightBaseForm(effect)), pEffectLocals(0) {}
    virtual ~ScriptEffect() {}
    void* lightBase; // 98
    void* pEffectLocals;
};

class ScriptedRefEffect : public ScriptEffect {
public:
    static void* operator new(size_t size) { return HeapAllocate(size); }
    static void operator delete(void*) {}
    ScriptedRefEffect(void* caster, void* target, void* effect) : ScriptEffect(caster, target, effect) {}
    virtual ~ScriptedRefEffect() {}
};

ScriptedRefEffect* ScriptedRefEffect_Instantiate(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    ContextSave context(0x5c);
    ScriptedRefEffect* result = new ScriptedRefEffect(apCaster, apSpell, apEffect);
    context.Restore();
    return result;
}
}   // namespace ns_ScriptedRefEffect_Instantiate
