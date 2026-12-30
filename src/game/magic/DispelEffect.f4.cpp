// Functions of game/magic/DispelEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "shared/BSTArrayIteratorBase.h"
#include "types/EffectItem.h"

// @f4 0x140c5c180  game/magic/DispelEffect.cpp:82
class ActiveEffect;
struct EffectSlot {
  ActiveEffect *operator->() const { return ptr; }
  ActiveEffect *ptr;
  operator ActiveEffect *() const { return ptr; }
};

struct EffectIterator : BSTArrayIteratorBase {
  EffectSlot *current;
  EffectIterator(EffectSlot *p) : current(p) {}
  EffectIterator(const EffectIterator &rhs) : current(rhs.current) {}
  EffectIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const EffectIterator &rhs) const {
    return current != rhs.current;
  }
  EffectSlot &operator*() const { return *current; }
};
struct EffectArray : BSTArrayHeapAllocator, BSTArrayBase {
  EffectIterator begin() const {
    EffectSlot *p;
    if (!size)
      p = 0;
    else
      p = static_cast<EffectSlot *>(data);
    return EffectIterator(p);
  }
  EffectIterator end() const {
    EffectSlot *p;
    if (!size)
      p = 0;
    else
      p = static_cast<EffectSlot *>(data) + size;
    return EffectIterator(p);
  }
};
struct ActiveEffectList {
  EffectArray DataA;
  unsigned char ucIterating;
};
class ActiveEffect;
class Actor;
class MagicItem;
extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void * aHandle, void * spSmartPointerOut);
extern float MagicItem_GetCost(MagicItem const *self, class Actor * apActor);
extern float ActiveEffect_GetMagnitude(ActiveEffect const *self);
extern void ActiveEffect_Dispel(ActiveEffect *self, bool abForceNow);

class MagicTarget {
public:
    virtual ~MagicTarget();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual ActiveEffectList *GetActiveEffectList();
};
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
    void Release() {
        if (!(_InterlockedDecrement(&m_uiRefCount) & 0x3ff)) DeleteThis();
    }
};
class Actor {
public:
    char form[0x20];
    NiRefObject handleRef;
};
struct ActorOwner {
    Actor *ptr;
    ActorOwner() : ptr(0) {}
    ~ActorOwner() { if (ptr) ptr->handleRef.Release(); }
};
class MagicItem;
struct MagicItemMethods {
    void *formMethods[103];
    int (*GetSpellType)(MagicItem *);
};
class MagicItem {
public:
    MagicItemMethods *vtable;
    int GetSpellType() { return vtable->GetSpellType(this); }
};
struct EffectSetting {
    char effectData[0xf4];
    unsigned delivery;
};
class ActiveEffect {
public:
    virtual ~ActiveEffect();
    long refCount;
    char controller[0x2c];
    unsigned hCaster;
    char sourceNode[12];
    MagicItem *pSpell;
    EffectItem *pEffect;
    MagicTarget *pTarget;
};
struct EffectOwner {
    ActiveEffect *ptr;
    explicit EffectOwner(ActiveEffect *p) : ptr(p) { _InterlockedIncrement(&ptr->refCount); }
    ~EffectOwner() { if (!_InterlockedDecrement(&ptr->refCount)) delete ptr; }
};
class DispelEffect : public ActiveEffect {
public:
    void Start();
};
extern float fMagicDispelMagnitudeMult_uValue_str;

// src: PC_PDB_2019 0x140c5c180
void DispelEffect::Start()
{
    Actor *caster = 0;
    if (pEffect->pEffectSetting && pEffect->pEffectSetting->delivery == 0) {
        unsigned handle = hCaster;
        ActorOwner spcasterActor;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&handle, &spcasterActor);
        caster = spcasterActor.ptr;
    }
    EffectOwner keepAlive(this);
    ActiveEffectList *list = pTarget->GetActiveEffectList();
    if (list) {
        ++list->ucIterating;
        for (EffectSlot &entry : list->DataA) {
            if (entry && entry != this) {
                MagicItem *item = entry->pSpell;
                if (item->GetSpellType() == 0 || item->GetSpellType() == 13) {
                    float scale = fMagicDispelMagnitudeMult_uValue_str;
                    float cost = MagicItem_GetCost(item, caster);
                    if (!(cost > ActiveEffect_GetMagnitude(this) * scale))
                        ActiveEffect_Dispel(entry, false);
                }
            }
        }
        --list->ucIterating;
    }
}
