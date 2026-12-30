// src/f4staging/f4blk_140c70000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include <new>

// @f4 0x140c70010
namespace f4m_140c70010 {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
// Traversal/API precedent: submitted sub_6bafddc8f1d44a628ccb,
// sol-3/clm_cc464684ba994ff0ab28/candidate.cpp. Own target semantics below.
// Layouts: PC_PDB_2019 Mathisto edec9b8; lane2 600-active174 Library evidence.
class MagicItem; class Actor; class EffectItem; class TESBoundObject; class ActorValueInfo; class ActiveEffect;
class EffectSetting { public: const ActorValueInfo* GetResistanceVariable() const; };
class MagicTarget {
public:
    struct IPostCreationModification;
    // Minimal ABI view until the shared header supplies the virtual interface.
    // The native MagicTarget vtable slot8 resolves to CheckResistance, verified
    // locally and by PC_PDB_2019 function 0x140c6d370.
    float CheckResistance(const MagicItem* spell, EffectItem* effect, TESBoundObject* source) const {
        typedef float (*Check)(const MagicTarget*, const MagicItem*, EffectItem*, TESBoundObject*);
        return reinterpret_cast<Check>((*reinterpret_cast<void* const* const*>(this))[8])(this, spell, effect, source);
    }
};
class BSIntrusiveRefCounted { public: unsigned int uiRefCount; };
class ReferenceEffectController { public: virtual ~ReferenceEffectController(); };
template<int I,int A> class BSUntypedPointerHandle { public: unsigned int iBits; };
template<class T,class Handle> class BSPointerHandle : public Handle {};
class TESObjectREFR; class NiNode;
class ActiveEffectReferenceEffectController : public ReferenceEffectController {
public: ActiveEffect* pEffect; NiPoint3 WindPoint; BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > hTarget;
};
template<class T> class NiPointer { public: T* pObject; };
class ActiveEffect : public BSIntrusiveRefCounted {
public:
    virtual ~ActiveEffect();
    ActiveEffectReferenceEffectController HitEffectController;
    BSSoundHandle PersistentSound;
    BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > hCaster;
    NiPointer<NiNode> spSourceNode;
    MagicItem* pSpell;
    EffectItem* pEffect;
    MagicTarget* pTarget;
    TESBoundObject* pSource;
    EffectSetting* QEffectSetting() const;
    template<class Modification> void ResetMagnitude(float,Actor*,Modification*);
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class P=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {T* pPtr;public:T* get()const{return pPtr;}};
template<class T>class BSTArrayConstIterator {
 const T* item;
public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T* p):item(p){}
 const T& operator*()const{return *item;}bool operator!=(const T* end)const{return item!=end;}
 BSTArrayConstIterator& operator++(){++item;return *this;}
};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {
public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}
 const T* end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}
 template<class F>BSContainer::ForEachResult ForEach(const F&);
};
struct RecalculateResistanceEffectsVisitor {
    const ActorValueInfo* resistance;
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& entry) const {
        if (entry.get() && entry.get()->QEffectSetting() && entry.get()->QEffectSetting()->GetResistanceVariable() == resistance) {
            ActiveEffect* effect = entry.get();
            if (effect->pTarget) {
                float value = effect->pTarget->CheckResistance(effect->pSpell,effect->pEffect,effect->pSource);
                effect->ResetMagnitude<MagicTarget::IPostCreationModification>(value,0,0);
            }
        }
        return BSContainer::Continue;
    }
};
// src: PC_PDB_2019 0x140c70010
// src: reasoned name for resistance recalculation callback
template<>
template<>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect>,BSTArrayHeapAllocator>::ForEach<RecalculateResistanceEffectsVisitor>(const RecalculateResistanceEffectsVisitor& functor) {
 BSTArrayConstIterator<BSTSmartPointer<ActiveEffect> > current=begin();const BSTSmartPointer<ActiveEffect>* finish=end();
 BSContainer::ForEachResult result=BSContainer::Continue;
 for(;current!=finish;++current){result=functor(*current);if(result!=BSContainer::Continue)break;}
 return result;
}



static_assert(offsetof(ActiveEffect,pSpell)==72,"Spell layout");
static_assert(offsetof(ActiveEffect,pTarget)==88,"Target layout");
}   // namespace f4m_140c70010

// @f4 0x140c700c0
namespace f4m_140c700c0 {
class TESObjectREFR;

void FUN_140c70010(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c700c0();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c700c0()
{
    unk18++;
    FUN_140c70010(this);
    unk18--;
}
}   // namespace f4m_140c700c0

// @f4 0x140c700e0
namespace f4m_140c700e0 {
struct Object_140c700e0;

uint64_t FUN_140c4eb80(Object_140c700e0* object);
float FUN_140c4eb90(Object_140c700e0* object);

struct ItemList_140c700e0
{
    Object_140c700e0** data;    // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Object_140c700e0** begin() { return size == 0 ? 0 : data; }
    Object_140c700e0** end() { return size == 0 ? 0 : data + size; }

    int FUN_140c700e0(struct Query_140c700e0* query);
};

struct Query_140c700e0
{
    const uint64_t* key;        // 0x00
    float* out;                 // 0x08
};

// Finds the first object whose key matches and writes its value out; returns false when found.
int ItemList_140c700e0::FUN_140c700e0(Query_140c700e0* query)
{
    Object_140c700e0** it = begin();
    Object_140c700e0** last = end();
    int result = 1;
    for (; it != last; ++it)
    {
        if (*it)
        {
            uint64_t k = FUN_140c4eb80(*it);
            if (k == *query->key)
            {
                *query->out = FUN_140c4eb90(*it);
                result = 0;
                break;
            }
        }
    }
    return result;
}
}   // namespace f4m_140c700e0

// @f4 0x140c70170
namespace f4m_140c70170 {
class TESObjectREFR;

void FUN_140c700e0(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c70170();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c70170()
{
    unk18++;
    FUN_140c700e0(this);
    unk18--;
}
}   // namespace f4m_140c70170

// @f4 0x140c70190
namespace f4m_140c70190 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_140c6e5e0(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_140c70190(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_140c6e5e0(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140c70190

// @f4 0x140c70200
namespace f4m_140c70200 {
class TESObjectREFR;

void FUN_140c70190(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c70200();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c70200()
{
    unk18++;
    FUN_140c70190(this);
    unk18--;
}
}   // namespace f4m_140c70200

// @f4 0x140c70220
namespace f4m_140c70220 {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
class MagicItem;class Actor;struct EffectItem;
class ActiveEffect {
public:
 bool IsCaster(const Actor*)const;void Dispel(bool);
 MagicItem* Spell()const{return *reinterpret_cast<MagicItem*const*>(reinterpret_cast<const char*>(this)+72);}
 EffectItem* Effect()const{return *reinterpret_cast<EffectItem*const*>(reinterpret_cast<const char*>(this)+80);}
 bool TestFlag(unsigned int bit)const{unsigned int flags=*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this)+132);unsigned char shifted=static_cast<unsigned char>(flags>>bit);return (shifted&1)!=0;}
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class P=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {T* pPtr;public:T* get()const{return pPtr;}};
template<class T>class BSTArrayConstIterator {
 const T* item;
public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T* p):item(p){}
 const T& operator*()const{return *item;}bool operator!=(const T* end)const{return item!=end;}
 BSTArrayConstIterator& operator++(){++item;return *this;}
};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {
public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}
 const T* end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}
 template<class F>BSContainer::ForEachResult ForEach(const F&);
};
struct DispelMatchingEffectsVisitor {
 MagicItem* const& spell;Actor* const& caster;EffectItem* const& effectRecord;const bool& stopAfterOne;
 BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& entry)const {
  ActiveEffect* effect=entry.get();
  if(effect&&!effect->TestFlag(18)&&effect->Spell()==spell&&(!caster||effect->IsCaster(caster))&&effect->Effect()==effectRecord){
   effect->Dispel(true);
   if(stopAfterOne)return BSContainer::Stop;
  }
  return BSContainer::Continue;
 }
};
// src: PC_PDB_2019 0x140c70220
// src: reasoned name for matching-effect visitor captures
template<>
template<>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect>,BSTArrayHeapAllocator>::ForEach<DispelMatchingEffectsVisitor>(const DispelMatchingEffectsVisitor& functor) {
 BSTArrayConstIterator<BSTSmartPointer<ActiveEffect> > current=begin();const BSTSmartPointer<ActiveEffect>* finish=end();
 BSContainer::ForEachResult result=BSContainer::Continue;
 for(;current!=finish;++current){result=functor(*current);if(result!=BSContainer::Continue)break;}
 return result;
}
}   // namespace f4m_140c70220

// @f4 0x140c70300
namespace f4m_140c70300 {
class TESObjectREFR;

void FUN_140c70220(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c70300();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c70300()
{
    unk18++;
    FUN_140c70220(this);
    unk18--;
}
}   // namespace f4m_140c70300

// @f4 0x140c70320
namespace f4m_140c70320 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_140c6e9b0(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_140c70320(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_140c6e9b0(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140c70320

// @f4 0x140c70390
namespace f4m_140c70390 {
class TESObjectREFR;

void FUN_140c70320(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c70390();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c70390()
{
    unk18++;
    FUN_140c70320(this);
    unk18--;
}
}   // namespace f4m_140c70390

// @f4 0x140c703b0
namespace f4m_140c703b0 {
// BSTArray<BSTSmartPointer<ActiveEffect>,BSTArrayHeapAllocator>::ForEach<<lambda_777eb10d8304d61b253faf882e59cba2> >
// src: PC_PDB_2019 0x140c703b0
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class Actor;
class EffectItem
{
public:
    bool FUN_14006d2f0() const; // EffectItem::IsHostile
};

class ActiveEffect
{
public:
    bool IsCaster(const Actor* apActor) const;
    char pad[0x50];
    EffectItem* pEffect; // +0x50
};

template <class T> class BSTSmartPointer
{
public:
    T* pPtr;
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
};

struct Lambda_140c703b0
{
    bool* pbResult;
    Actor** ppCaster;
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& arEffect) const
    {
        *pbResult = arEffect && arEffect->pEffect->FUN_14006d2f0() && arEffect->IsCaster(*ppCaster);
        return (BSContainer::ForEachResult)(*pbResult == false);
    }
};

template <class T> class Array_140c703b0 : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T* begin() { return size == 0 ? NULL : (T*)data; }
    T* end() { return size == 0 ? NULL : (T*)data + size; }
    template <class F> BSContainer::ForEachResult ForEach(const F& functor)
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (T* it = begin(), *last = end(); it != last; ++it)
        {
            result = functor(*it);
            if (result != BSContainer::kContinue)
                break;
        }
        return result;
    }
};

template BSContainer::ForEachResult Array_140c703b0<BSTSmartPointer<ActiveEffect> >::ForEach<Lambda_140c703b0>(const Lambda_140c703b0&);
}   // namespace f4m_140c703b0

// @f4 0x140c70460
namespace f4m_140c70460 {
class TESObjectREFR;

void FUN_140c703b0(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c70460();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c70460()
{
    unk18++;
    FUN_140c703b0(this);
    unk18--;
}
}   // namespace f4m_140c70460

// @f4 0x140c70480
namespace f4m_140c70480 {
class Element
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038(float value, bool flag);
};

class ElementArray
{
public:
    uint32_t FUN_140c70480();

    Element** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::FUN_140c70480()
{
    Element** begin = count == 0 ? 0 : items;
    Element** end = count == 0 ? 0 : items + count;
    for (Element** element = begin; element != end; ++element)
    {
        Element* item = *element;
        if (item)
            item->unknown038(0.0f, true);
    }
    return 1;
}
}   // namespace f4m_140c70480

// @f4 0x140c704e0
namespace f4m_140c704e0 {
class ActiveEffect
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void Update(float afDelta, bool abFlag);
};

template <class T>
struct BSTSmartPointer
{
    T* pObject;
    T* get() const { return pObject; }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};

template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase
{
    T* begin() { return size == 0 ? 0 : (T*)data; }
    T* end() { return size == 0 ? 0 : (T*)data + size; }
};

struct Lambda_140c704e0
{
    void operator()(const BSTSmartPointer<ActiveEffect>& spEffect) const
    {
        if (spEffect)
            spEffect->Update(0.0f, true);
    }
};

class ActiveEffectList
{
public:
    BSTArray<BSTSmartPointer<ActiveEffect> > DataA;
    unsigned char ucIterating;
};
// src: PC_PDB_2019 0x140c704e0
void FUN_140c704e0(ActiveEffectList* list, const Lambda_140c704e0& arFunctor)
{
    ++list->ucIterating;
    BSTSmartPointer<ActiveEffect>* it = list->DataA.begin();
    BSTSmartPointer<ActiveEffect>* last = list->DataA.end();
    for (; it != last; ++it)
        arFunctor(*it);
    --list->ucIterating;
}
}   // namespace f4m_140c704e0

// @f4 0x140c70550
namespace f4m_140c70550 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_140c6edf0(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_140c70550(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_140c6edf0(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140c70550

// @f4 0x140c705c0
namespace f4m_140c705c0 {
class TESObjectREFR;

void FUN_140c70550(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c705c0();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c705c0()
{
    unk18++;
    FUN_140c70550(this);
    unk18--;
}
}   // namespace f4m_140c705c0

// @f4 0x140c706b0
namespace f4m_140c706b0 {
struct Item_140c706b0;
struct Visitor_140c706b0;

uint32_t FUN_140c6e170(Visitor_140c706b0* visitor, Item_140c706b0* item);

struct Array_140c706b0 : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t FUN_140c706b0(Visitor_140c706b0* visitor);
};

// Visits each item until one returns something other than 1, and returns that; 1 when all were visited.
uint32_t Array_140c706b0::FUN_140c706b0(Visitor_140c706b0* visitor)
{
    Item_140c706b0** it = size == 0 ? NULL : static_cast<Item_140c706b0**>(data);
    Item_140c706b0** end = size == 0 ? NULL : static_cast<Item_140c706b0**>(data) + size;
    uint32_t result = 1;
    for (; it != end; ++it)
    {
        result = FUN_140c6e170(visitor, *it);
        if (result != 1)
        {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140c706b0

// @f4 0x140c70720
namespace f4m_140c70720 {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
class Actor;class EffectSetting;
class ActiveEffect {
public:
 bool IsCaster(const Actor*)const;void Dispel(bool);EffectSetting* QEffectSetting()const;
 bool TestFlag(unsigned int bit)const{unsigned int flags=*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this)+132);unsigned char shifted=static_cast<unsigned char>(flags>>bit);return (shifted&1)!=0;}
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class P=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {T* pPtr;public:T* get()const{return pPtr;}};
template<class T>class BSTArrayConstIterator {
 const T* item;
public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T* p):item(p){}
 const T& operator*()const{return *item;}bool operator!=(const T* end)const{return item!=end;}
 BSTArrayConstIterator& operator++(){++item;return *this;}
};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {
public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}
 const T* end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}
 template<class F>BSContainer::ForEachResult ForEach(const F&);
};
struct DispelSettingVisitor;
class MagicTarget {
 friend struct DispelSettingVisitor;
 void QueueRemoveEffect(ActiveEffect&);
};
struct DispelSettingVisitor {
 Actor* const& caster;EffectSetting* const& setting;MagicTarget* target;
 BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& entry)const {
  ActiveEffect* effect=entry.get();
  bool casterMatches=!caster||effect->IsCaster(caster);
  if(effect&&!effect->TestFlag(18)&&effect->QEffectSetting()==setting&&casterMatches){
   effect->Dispel(true);target->QueueRemoveEffect(*effect);
  }
  return BSContainer::Continue;
 }
};// src: PC_PDB_2019 0x140c70720
// src: reasoned name for matching-effect visitor captures
template<>
template<>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect>,BSTArrayHeapAllocator>::ForEach<DispelSettingVisitor>(const DispelSettingVisitor& functor) {
 BSTArrayConstIterator<BSTSmartPointer<ActiveEffect> > current=begin();const BSTSmartPointer<ActiveEffect>* finish=end();
 BSContainer::ForEachResult result=BSContainer::Continue;
 for(;current!=finish;++current){result=functor(*current);if(result!=BSContainer::Continue)break;}
 return result;
}
}   // namespace f4m_140c70720

// @f4 0x140c707f0
namespace f4m_140c707f0 {
class TESObjectREFR;

void FUN_140c70720(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c707f0();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c707f0()
{
    unk18++;
    FUN_140c70720(this);
    unk18--;
}
}   // namespace f4m_140c707f0

// @f4 0x140c70810
namespace f4m_140c70810 {
class MagicItem;
class TESBoundObject;

class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    uint64_t unknown08, unknown10, unknown18, unknown20, unknown28;
    uint64_t unknown30, unknown38, unknown40;
    MagicItem* pSpell;
    void* pEffect;
    void* pTarget;
    TESBoundObject* pSource;
};

enum ForEachResult { kStop, kContinue };

struct FindEnchantmentEffectFunctor
{
    bool& found;
    MagicItem* const& spell;
    TESBoundObject* const& source;

    ForEachResult operator()(ActiveEffect* const& apEffect) const
    {
        found = apEffect && apEffect->pSpell == spell && apEffect->pSource == source;
        return found ? kStop : kContinue;
    }
};

class ActiveEffectList : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(ActiveEffect** apEntry) : entry(apEntry) {}
        ActiveEffect*& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        ActiveEffect** entry;
    };

    iterator begin() const
    {
        return iterator(!size ? nullptr : static_cast<ActiveEffect**>(data));
    }

    iterator end() const
    {
        return iterator(!size ? nullptr : static_cast<ActiveEffect**>(data) + size);
    }

    ForEachResult FUN_140c70810(const FindEnchantmentEffectFunctor& functor) const;
};

// src: PC_PDB_2019 0x140c70810 (BSTArray<BSTSmartPointer<ActiveEffect>>::ForEach<lambda>; placeholder name)
ForEachResult ActiveEffectList::FUN_140c70810(const FindEnchantmentEffectFunctor& functor) const
{
    ForEachResult result = kContinue;
    for (iterator it = begin(), last = end(); it != last; ++it) {
        result = functor(*it);
        if (result != kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_140c70810

// @f4 0x140c70890
namespace f4m_140c70890 {
class TESObjectREFR;

void FUN_140c70810(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c70890();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c70890()
{
    unk18++;
    FUN_140c70810(this);
    unk18--;
}
}   // namespace f4m_140c70890

// @f4 0x140c708b0
namespace f4m_140c708b0 {
// addr: 0x140c708b0
// src: reasoned; PC_PDB_2019 0x140c708b0

struct ActiveEffect_140c708b0 {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual bool v08();
    uint8_t pad[0x7c];
    uint32_t flags;
};

struct Lambda_140c708b0 {
    bool* pResult;
};

struct Array_140c708b0 {
    ActiveEffect_140c708b0** data;
    uint32_t cap;
    uint32_t pad;
    uint32_t size;
};

int FUN_140c708b0(Array_140c708b0* arr, const Lambda_140c708b0* fn)
{
    ActiveEffect_140c708b0** it = arr->size == 0 ? 0 : arr->data;
    ActiveEffect_140c708b0** e = arr->size == 0 ? 0 : arr->data + arr->size;
    int r = 1;
    for (; it != e; ++it) {
        ActiveEffect_140c708b0* fx = *it;
        *fn->pResult = fx && ((uint8_t)~(uint8_t)(fx->flags >> 15) & 1 ? fx->v08() : false);
        r = *fn->pResult == false;
        if (r != 1) break;
    }
    return r;
}
}   // namespace f4m_140c708b0

// @f4 0x140c70960
namespace f4m_140c70960 {
class TESObjectREFR;

void FUN_140c708b0(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c70960();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c70960()
{
    unk18++;
    FUN_140c708b0(this);
    unk18--;
}
}   // namespace f4m_140c70960

// @f4 0x140c70980
namespace f4m_140c70980 {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
class Actor;class EffectSetting;
class MagicItem;struct EffectItem;class MagicTarget;class TESBoundObject;class ReferenceEffect;
class ActiveEffect {
public:
 unsigned char priorEffectState[72];MagicItem* pSpell;EffectItem* pEffect;MagicTarget* pTarget;TESBoundObject* pSource;BSSimpleList<ReferenceEffect*>* pHitEffects;MagicItem* pDisplacementSpell;
 float fElapsedSeconds,fDuration,fMagnitude;unsigned int uiFlags;
 void Dispel(bool);EffectSetting* QEffectSetting()const;
 bool TestFlag(unsigned int bit)const{unsigned char shifted=static_cast<unsigned char>(uiFlags>>bit);return (shifted&1)!=0;}
};struct BSTSmartPointerIntrusiveRefCount;
template<class T,class P=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {T* pPtr;public:T* get()const{return pPtr;}};
template<class T>class BSTArrayConstIterator {
 const T* item;
public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T* p):item(p){}
 const T& operator*()const{return *item;}bool operator!=(const T* end)const{return item!=end;}
 BSTArrayConstIterator& operator++(){++item;return *this;}
};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {
public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}
 const T* end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}
 template<class F>BSContainer::ForEachResult ForEach(const F&);
};
struct DispelOtherSpellSettingVisitor;
class MagicTarget {
 friend struct DispelOtherSpellSettingVisitor;
 void QueueRemoveEffect(ActiveEffect&);
};
struct DispelOtherSpellSettingVisitor {
 EffectSetting* const& setting;MagicItem* const& excludedSpell;MagicTarget* target;
 BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& entry)const {
  ActiveEffect* effect=entry.get();
  if(effect&&!effect->TestFlag(18)&&effect->QEffectSetting()==setting&&effect->pSpell!=excludedSpell){
   effect->Dispel(true);target->QueueRemoveEffect(*effect);
  }
  return BSContainer::Continue;
 }
};
// src: PC_PDB_2019 0x140c70980
// src: reasoned names for captures selecting matching effects from a different spell
 template<>template<>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect>,BSTArrayHeapAllocator>::ForEach<DispelOtherSpellSettingVisitor>(const DispelOtherSpellSettingVisitor& functor) {
 BSTArrayConstIterator<BSTSmartPointer<ActiveEffect> > current=begin();const BSTSmartPointer<ActiveEffect>* finish=end();
 BSContainer::ForEachResult result=BSContainer::Continue;
 for(;current!=finish;++current){result=functor(*current);if(result!=BSContainer::Continue)break;}
 return result;
}
}   // namespace f4m_140c70980

// @f4 0x140c70a20
namespace f4m_140c70a20 {
class TESObjectREFR;

void FUN_140c70980(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c70a20();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c70a20()
{
    unk18++;
    FUN_140c70980(this);
    unk18--;
}
}   // namespace f4m_140c70a20

// @f4 0x140c70a40
namespace f4m_140c70a40 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class ActiveEffect
{
public:
    void** vtable;
    char pad0[0x40];
    void* unk48;
    char pad1[0x20];
    void* unk70;
};

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* ptr;

    operator T*() const { return ptr; }
};

class BSTSmartPointerIntrusiveRefCount
{
};

typedef void (*ActiveEffectVFunc)(ActiveEffect*, float, bool);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* ptr) : current(ptr) {}
        T& operator*() const { return *current; }
        iterator& operator++()
        {
            ++current;
            return *this;
        }
        bool operator!=(const iterator& other) const { return current != other.current; }

        T* current;
    };

    iterator begin() { return iterator(size == 0 ? 0 : (T*)data); }
    iterator end() { return iterator(size == 0 ? 0 : (T*)data + size); }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor);
};

struct ApplyActiveEffectFunctor_140c70a40
{
    void** match;
    void** value;

    BSContainer::ForEachResult operator()(BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& item) const
    {
        ActiveEffect* effect = item.ptr;
        if (effect)
        {
            if (effect->unk48 != *match)
                return BSContainer::kContinue;

            void* value = *this->value;
            effect->unk70 = value;
            ActiveEffectVFunc* vtable = *reinterpret_cast<ActiveEffectVFunc**>(effect);
            vtable[0x38 / 8](effect, 0.0f, true);
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140c70a40
template <>
template <>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach<ApplyActiveEffectFunctor_140c70a40>(const ApplyActiveEffectFunctor_140c70a40& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_140c70a40

// @f4 0x140c70ac0
namespace f4m_140c70ac0 {
class TESObjectREFR;

void FUN_140c70a40(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c70ac0();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c70ac0()
{
    unk18++;
    FUN_140c70a40(this);
    unk18--;
}
}   // namespace f4m_140c70ac0

// @f4 0x140c70ae0
namespace f4m_140c70ae0 {
struct Node_140c70ae0
{
    char pad00[0x84];
    uint32_t flags;             // 0x84
};

void FUN_140c4ede0(Node_140c70ae0* node, uint8_t flag);

struct NodeList_140c70ae0
{
    Node_140c70ae0** data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Node_140c70ae0** begin() { return size == 0 ? 0 : data; }
    Node_140c70ae0** end() { return size == 0 ? 0 : data + size; }
};

int FUN_140c70ae0(NodeList_140c70ae0* list, const char** mark)
{
    Node_140c70ae0** it = list->begin();
    Node_140c70ae0** last = list->end();
    for (; it != last; ++it)
    {
        Node_140c70ae0* node = *it;
        if (node)
        {
            if (**mark)
                node->flags |= 0x80000000;
            FUN_140c4ede0(node, 1);
        }
    }
    return 1;
}
}   // namespace f4m_140c70ae0

// @f4 0x140c70b50
namespace f4m_140c70b50 {
class TESObjectREFR;

void FUN_140c70ae0(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c70b50();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c70b50()
{
    unk18++;
    FUN_140c70ae0(this);
    unk18--;
}
}   // namespace f4m_140c70b50

// @f4 0x140c70b70
namespace f4m_140c70b70 {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
class Actor;
namespace EffectArchetypes {enum ArchetypeID:int;}
class EffectSetting {
public:struct EffectSettingData {unsigned char otherData[96];EffectArchetypes::ArchetypeID eArchetype;};
 unsigned char settingState[112];EffectSettingData data;
};
class ActiveEffect {
public:
 bool IsCaster(const Actor*)const;void Dispel(bool);EffectSetting* QEffectSetting()const;
 bool TestFlag(unsigned int bit)const{unsigned int flags=*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this)+132);unsigned char shifted=static_cast<unsigned char>(flags>>bit);return (shifted&1)!=0;}
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class P=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {T* pPtr;public:T* get()const{return pPtr;}};
template<class T>class BSTArrayConstIterator {
 const T* item;
public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T* p):item(p){}
 const T& operator*()const{return *item;}bool operator!=(const T* end)const{return item!=end;}
 BSTArrayConstIterator& operator++(){++item;return *this;}
};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {
public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}
 const T* end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}
 template<class F>BSContainer::ForEachResult ForEach(const F&);
};
struct DispelArchetypeVisitor;
class MagicTarget {
 friend struct DispelArchetypeVisitor;
 void QueueRemoveEffect(ActiveEffect&);
};
struct DispelArchetypeVisitor {
 Actor* const& caster;const EffectArchetypes::ArchetypeID& archetype;MagicTarget* target;
 BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& entry)const {
  ActiveEffect* effect=entry.get();
  bool casterMatches=!caster||effect->IsCaster(caster);
  if(effect&&!effect->TestFlag(18)&&effect->QEffectSetting()->data.eArchetype==archetype&&casterMatches){
   effect->Dispel(true);target->QueueRemoveEffect(*effect);
  }
  return BSContainer::Continue;
 }
};// src: PC_PDB_2019 0x140c70b70
// src: reasoned name for matching-effect visitor captures
template<>
template<>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect>,BSTArrayHeapAllocator>::ForEach<DispelArchetypeVisitor>(const DispelArchetypeVisitor& functor) {
 BSTArrayConstIterator<BSTSmartPointer<ActiveEffect> > current=begin();const BSTSmartPointer<ActiveEffect>* finish=end();
 BSContainer::ForEachResult result=BSContainer::Continue;
 for(;current!=finish;++current){result=functor(*current);if(result!=BSContainer::Continue)break;}
 return result;
}
}   // namespace f4m_140c70b70

// @f4 0x140c70c40
namespace f4m_140c70c40 {
class TESObjectREFR;

void FUN_140c70b70(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c70c40();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c70c40()
{
    unk18++;
    FUN_140c70b70(this);
    unk18--;
}
}   // namespace f4m_140c70c40

// @f4 0x140c70c60
namespace f4m_140c70c60 {
// addr: 0x140c70c60
// src: Fallout4 PC_PDB_2019 0x140c70c60 BSTArray ForEach over ActiveEffect smart pointers

struct ActiveEffect_140c70c60 {
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual bool V09();

    char pad08[0x7C];
    unsigned int uiFlags;
};

struct EffectPtr_140c70c60 {
    ActiveEffect_140c70c60* pEffect;
};

struct EffectFunctor_140c70c60 {
    bool* pbResult;
};

struct EffectArray_140c70c60 {
    EffectPtr_140c70c60* pData;
    unsigned int uiCapacity;
    unsigned int uiPad;
    unsigned int uiSize;
};

int FUN_140c70c60(EffectArray_140c70c60* self, const EffectFunctor_140c70c60& arFunctor) {
    EffectPtr_140c70c60* pIter = self->uiSize == 0 ? 0 : self->pData;
    EffectPtr_140c70c60* pEnd = self->uiSize == 0 ? 0 : self->pData + self->uiSize;
    int iResult = 1;
    for (; pIter != pEnd; ++pIter) {
        ActiveEffect_140c70c60* pEffect = pIter->pEffect;
        *arFunctor.pbResult = pEffect && ((unsigned char)~(pEffect->uiFlags >> 15) & 1) && pEffect->V09();
        iResult = *arFunctor.pbResult ? 0 : 1;
        if (iResult != 1)
            break;
    }
    return iResult;
}
}   // namespace f4m_140c70c60

// @f4 0x140c70d10
namespace f4m_140c70d10 {
class TESObjectREFR;

void FUN_140c70c60(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c70d10();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c70d10()
{
    unk18++;
    FUN_140c70c60(this);
    unk18--;
}
}   // namespace f4m_140c70d10

// @f4 0x140c70d30
namespace f4m_140c70d30 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    void* data;
    uint8_t pad8[0x8];
    uint32_t count;
};

struct Object2
{
    void* ptr;
};

struct Object3
{
    Object6* m0;
    Object4* m8;
    Object5* m10;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    uint8_t flag;
};

struct Object6
{
    void* m0;
};

struct Object7
{
    uint8_t pad0[0x48];
    void* m48;
    void* m50;
    uint8_t pad58[0x2c];
    uint32_t m84;
};

extern "C" bool FUN_14006d310(void* obj);

int FUN_140c70d30(Object* arr, Object3* functor)
{
    
    Object2* it;
    Object2* end;
    Object* array = arr;
    if (!(((uint32_t)(arr->count)) != 0)) {
        it = nullptr;
    } else {
        it = (Object2*)array->data;
    }
    if (!(((uint32_t)(arr->count)) != 0)) {
        end = nullptr;
    }
    else
    {
        end = (Object2*)((uint8_t*)array->data + (uint64_t)((uint32_t)(arr->count)) * 8);
    }
    int result = 1;
    if (it != end)
    {
        do
        {
            Object7* effect = (Object7*)it->ptr;
            if (effect != nullptr)
            {
                if (effect->m48 == functor->m0->m0)
                {
                    uint8_t bit = (uint8_t)(effect->m84 >> 15);
                    bit = ~bit;
                    if ((bit & 1) != 0)
                    {
                        void* hoist0 = effect->m50;
                        if (!FUN_14006d310(hoist0))
                        {
                            if (it->ptr != functor->m8->m0)
                            {
                                functor->m10->flag = 0;
                            }
                        }
                    }
                }
            }
            result = functor->m10->flag != 0;
            if (result != 1)
                break;
            it = (Object2*)((uint8_t*)it + 8);
        } while (it != end);
    }
    return result;
}
}   // namespace f4m_140c70d30

// @f4 0x140c70df0
namespace f4m_140c70df0 {
class TESObjectREFR;

void FUN_140c70d30(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c70df0();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c70df0()
{
    unk18++;
    FUN_140c70d30(this);
    unk18--;
}
}   // namespace f4m_140c70df0

// @f4 0x140c70e10
namespace f4m_140c70e10 {
// src: PDB 1.10.155
struct MagicItem;

// src: PDB 1.10.155
struct ActiveEffect {
    void* pad[9];
    MagicItem* pSpell;

    MagicItem* GetSpell() const { return pSpell; }
};

// src: PDB 1.10.155
struct DispelEffectFunctor {
    bool remove;
};

// src: BSTArray.h (shared allocator and count types)
struct EffectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool FUN_140c6ed20(MagicItem* item);
void FUN_140c4ede0(ActiveEffect* effect, bool remove);

// src: PC_PDB_2019 0x140c70e10
int FUN_140c70e10(EffectArray* array, DispelEffectFunctor& functor)
{
    EffectArray* self = array;
    uint32_t count = self->base.size;
    ActiveEffect** first = !count ? 0 : (ActiveEffect**)self->allocator.data;
    ActiveEffect** last = !array->base.size ? 0 : (ActiveEffect**)self->allocator.data + count;

    for (ActiveEffect** it = first; it != last; ++it) {
        ActiveEffect* effect = *it;
        MagicItem* spell = effect ? effect->GetSpell() : 0;
        if (spell && FUN_140c6ed20(spell))
            FUN_140c4ede0(*it, functor.remove);
    }
    return 1;
}
}   // namespace f4m_140c70e10

// @f4 0x140c70e90
namespace f4m_140c70e90 {
class TESObjectREFR;

void FUN_140c70e10(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c70e90();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c70e90()
{
    unk18++;
    FUN_140c70e10(this);
    unk18--;
}
}   // namespace f4m_140c70e90

// @f4 0x140c70eb0
namespace f4m_140c70eb0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140c70eb0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// ActiveEffectReferenceEffectController: the hit effects of an active effect.  src: PC_PDB_2019 (32 bytes)
struct Unknown140c70eb0Controller {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
};

// A magic effect active on a target.  src: PC_PDB_2019 (class ActiveEffect: BSIntrusiveRefCounted at 0x08, uiFlags at 0x84)
class ActiveEffect {
public:
    virtual ~ActiveEffect();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    bool IsDone() const { return ((uiFlags >> 18) & 1) != 0; }

    uint32_t uiRefCount;
    Unknown140c70eb0Controller HitEffectController;
    void* PersistentSound;
    uint32_t hCaster;
    void* spSourceNode;
    void* pSpell;
    void* pEffect;
    void* pTarget;
    void* pSource;
    void* pHitEffects;
    void* pDisplacementSpell;
    float fElapsedSeconds;
    float fDuration;
    float fMagnitude;
    uint32_t uiFlags;
};

// BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>.  src: PC_PDB_2019 0x140c70eb0
class Unknown140c70eb0EffectPtr {
public:
    Unknown140c70eb0EffectPtr(const Unknown140c70eb0EffectPtr& aRhs) : pObject(aRhs.pObject)
    {
        if (aRhs.pObject) {
            aRhs.pObject->IncRefCount();
        }
    }

    ActiveEffect* operator->() const { return pObject; }

    ActiveEffect* pObject;
};

// A position in the array.
class Unknown140c70eb0Iterator {
public:
    explicit Unknown140c70eb0Iterator(Unknown140c70eb0EffectPtr* item) : item(item) {}
    Unknown140c70eb0EffectPtr*& Get() { return item; }
    Unknown140c70eb0EffectPtr& operator*() const { return *item; }
    Unknown140c70eb0Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140c70eb0Iterator& other) const { return item != other.item; }

    Unknown140c70eb0EffectPtr* item;
};

// BSContainer::ForEachResult
enum Unknown140c70eb0Result {
    kStop = 0,
    kContinue = 1
};

// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>.
// src: PC_PDB_2019 0x140c70eb0
class Unknown140c70eb0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown140c70eb0Iterator begin()
    {
        Unknown140c70eb0EffectPtr* first = nullptr;
        if (size) {
            first = static_cast<Unknown140c70eb0EffectPtr*>(data);
        }
        return Unknown140c70eb0Iterator(first);
    }
    Unknown140c70eb0Iterator end()
    {
        Unknown140c70eb0EffectPtr* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown140c70eb0EffectPtr*>(data) + size;
        }
        return Unknown140c70eb0Iterator(last);
    }

    void Add(const Unknown140c70eb0EffectPtr& item)
    {
        Unknown140c70eb0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown140c70eb0EffectPtr));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (static_cast<Unknown140c70eb0EffectPtr*>(data) + index) Unknown140c70eb0EffectPtr(item);
        }
    }

    Unknown140c70eb0Result FUN_140c70eb0(class Unknown140c70eb0DoneEffectGatherFunctor& functor);
};

// Gathers the effects that are done.  src: PC_PDB_2019 (StartSpellHelpers::DoneEffectGatherFunctor, 24 bytes)
class Unknown140c70eb0DoneEffectGatherFunctor {
public:
    Unknown140c70eb0Array Effects;
};

// BSTArray<BSTSmartPointer<ActiveEffect>>::ForEach<StartSpellHelpers::DoneEffectGatherFunctor>  src: PC_PDB_2019 0x140c70eb0
// Adds every effect that is done to the functor's array.
Unknown140c70eb0Result Unknown140c70eb0Array::FUN_140c70eb0(Unknown140c70eb0DoneEffectGatherFunctor& functor)
{
    for (auto& effect : *this) {
        if (effect.pObject && effect->IsDone()) {
            Unknown140c70eb0Functor allocatorFunctor;
            allocatorFunctor.vtable = DAT_142c4a948;
            allocatorFunctor.allocator = &functor.Effects;
            uint32_t index = functor.Effects.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(allocatorFunctor), functor.Effects.capacity, sizeof(Unknown140c70eb0EffectPtr));
            allocatorFunctor.vtable = DAT_142c496c8;
            if (index != (uint32_t)-1) {
                new (static_cast<Unknown140c70eb0EffectPtr*>(functor.Effects.data) + index) Unknown140c70eb0EffectPtr(effect);
            }
        }
    }
    return kContinue;
}
}   // namespace f4m_140c70eb0

// @f4 0x140c70f90
namespace f4m_140c70f90 {
class TESObjectREFR;

void FUN_140c70eb0(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c70f90();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c70f90()
{
    unk18++;
    FUN_140c70eb0(this);
    unk18--;
}
}   // namespace f4m_140c70f90

// @f4 0x140c70fb0
namespace f4m_140c70fb0 {
// src: PC_PDB_2019 0x140c70fb0

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    volatile long lRefCount;           // +0x08
    char pad0c[0x8c - 0x0c];
    unsigned short usUniqueID;         // +0x8c
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->lRefCount); }
    template <class T>
    static void Release(T* apObject)
    {
        if (!_InterlockedDecrement(&apObject->lRefCount))
            delete apObject;
    }
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.pObject;
        T* pOld = pObject;
        if (pNew != pOld) {
            if (pNew)
                RefCountPolicy::Acquire(pNew);
            pObject = pNew;
            if (pOld)
                RefCountPolicy::Release(pOld);
        }
        return *this;
    }
    T* get() const { return pObject; }
    T* operator->() const { return pObject; }
    operator bool() const { return pObject != 0; }

    T* pObject;
};

class FindActiveEffectByIDFunctor
{
public:
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& arspEffect)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        if (arspEffect && arspEffect->usUniqueID == usID) {
            spFoundEffect = arspEffect;
            eResult = BSContainer::kStop;
        }
        return eResult;
    }

    unsigned short usID;                           // +0x00
    BSTSmartPointer<ActiveEffect> spFoundEffect;   // +0x08
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    BSTArrayIterator& operator++() { ++pCurrent; return *this; }
    T& operator*() const { return *pCurrent; }
    T* pCurrent;
};

template <class F, class I>
struct CallFunctorT
{
    __forceinline CallFunctorT(F& arFunctor, I& arIter) : rFunctor(arFunctor), rIter(arIter) {}
    __forceinline BSContainer::ForEachResult operator()() const { return rFunctor(*rIter); }
    F& rFunctor;
    I& rIter;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(!size ? 0 : static_cast<T*>(A::data)); }
    iterator end() { return iterator(!size ? 0 : static_cast<T*>(A::data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);

};

template <class T, class A>
template <class F>
BSContainer::ForEachResult BSTArray<T, A>::ForEach(F& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (iterator kIter = begin(), kEnd = end(); kIter != kEnd; ++kIter)
    {
        CallFunctorT<F, iterator> kCall(functor, kIter);
        eResult = kCall();
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect>, BSTArrayHeapAllocator>::ForEach<FindActiveEffectByIDFunctor>(FindActiveEffectByIDFunctor&);
}   // namespace f4m_140c70fb0
