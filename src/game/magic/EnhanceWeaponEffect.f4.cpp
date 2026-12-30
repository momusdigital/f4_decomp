// Functions of game/magic/EnhanceWeaponEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "Actor.h"
#include "BSTEventSink.h"
#include "types/EffectItem.h"
#include "types/ActiveEffect.h"

// @f4 0x140d23cd0  game/magic/EnhanceWeaponEffect.cpp:54
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
// src: PC_PDB_2019 0x140d23cd0
class MagicItem;class ActorValueInfo;struct ActorInventoryEvent;class DualValueModifierEffect:public ActiveEffect{public:void*f98;void*fA0;void*fA8;void*fB0;DualValueModifierEffect(Actor*,MagicItem*,EffectItem*);};class EnhanceWeaponEffect:public DualValueModifierEffect,public BSTEventSink<ActorInventoryEvent>{public:const ActorValueInfo*pSecondaryActorValue;EnhanceWeaponEffect(Actor*c,MagicItem*s,EffectItem*e):DualValueModifierEffect(c,s,e),pSecondaryActorValue(0){}virtual ~EnhanceWeaponEffect();static ActiveEffect*Instantiate(Actor*,MagicItem*,EffectItem*);};
ActiveEffect* EnhanceWeaponEffect::Instantiate(Actor*apCaster,MagicItem*apSpell,EffectItem*apEffect){Tag tag(0x5c);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);void*memory=MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(EnhanceWeaponEffect),0,false);return memory?new(memory)EnhanceWeaponEffect(apCaster,apSpell,apEffect):0;}
