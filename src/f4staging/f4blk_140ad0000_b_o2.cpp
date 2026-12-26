// src/f4staging/f4blk_140ad0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <type_traits>
#include <stdlib.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "TESForm.h"
#include "BSSpinLock.h"

// @f4 0x140adb050
namespace f4m_140adb050 {
// The engine types this unit reads. The shared headers do not carry them yet.
struct TESObjectREFR;

struct CachedRef
{
    TESObjectREFR* m_ref;   // 0x00
};

struct Actor
{
    uint8_t  m_gap00[0x2D0];   // 0x0000
    uint32_t m_flags;          // 0x2D0

    bool GetCanDoFavor(bool a_wantToDoFavor) const;
};

extern bool FUN_140adaee0(const void* a_calc);
extern Actor* FUN_140154ea0(TESObjectREFR* a_ref);

struct SubjectCache;   // the memoised subject reference, computed out of line

extern CachedRef* FUN_140adeaf0(SubjectCache* a_cache);

// The storage the external first calculation reads.
struct FirstCalc
{
    const void* m_state;   // 0x00
};

// True when the external test passes; computed at most once.
struct FirstCache
{
    bool      m_value;      // 0x00
    bool      m_valid;      // 0x01
    uint8_t   m_gap02[6];   // 0x02
    FirstCalc m_calc;       // 0x08

    __forceinline bool& operator()()
    {
        if (!m_valid)
        {
            m_value = FUN_140adaee0(&m_calc);
            if (!m_valid)
                m_valid = true;
        }
        return m_value;
    }
};

// The target actor, resolved at most once.
struct TargetActorCache
{
    Actor*        m_actor;      // 0x00
    bool          m_valid;      // 0x08
    uint8_t       m_gap09[7];   // 0x09
    SubjectCache* m_subject;    // 0x10

    __forceinline Actor*& operator()()
    {
        if (!m_valid)
        {
            m_actor = FUN_140154ea0(FUN_140adeaf0(m_subject)->m_ref);
            if (!m_valid)
                m_valid = true;
        }
        return m_actor;
    }
};

// True when the target carries the flag tested by bit 26; computed at most once.
struct TargetFlagCache
{
    bool              m_value;    // 0x00
    bool              m_valid;    // 0x01
    uint8_t           m_gap02[6]; // 0x02
    TargetActorCache* m_target;   // 0x08

    __forceinline bool& operator()()
    {
        if (!m_valid)
        {
            m_value = ((*m_target)()->m_flags >> 26) & 1;
            if (!m_valid)
                m_valid = true;
        }
        return m_value;
    }
};

// True when the player may do a favour for the target; computed at most once.
struct TargetFavorCache
{
    bool              m_value;    // 0x00
    bool              m_valid;    // 0x01
    uint8_t           m_gap02[6]; // 0x02
    TargetActorCache* m_target;   // 0x08

    __forceinline bool& operator()()
    {
        if (!m_valid)
        {
            m_value = (*m_target)()->GetCanDoFavor(true);
            if (!m_valid)
                m_valid = true;
        }
        return m_value;
    }
};

// What the callback captured: the three memoised tests.
struct TargetTests
{
    FirstCache*       m_first;   // 0x00
    TargetFlagCache*  m_flag;    // 0x08
    TargetFavorCache* m_favor;   // 0x10
};

// src: PC_PDB_2019 0x140adb050
bool FUN_140adb050(TargetTests* a_self)
{
    return (*a_self->m_first)() || (*a_self->m_flag)() || (*a_self->m_favor)();
}
}   // namespace f4m_140adb050

// @f4 0x140adb180
namespace f4m_140adb180 {
// The lazily resolved first value.  src: reasoned name
struct LazyFirst
{
    uint8_t m_bValue;       // 0x00
    uint8_t m_bValid;       // 0x01
    uint8_t m_auUnk002[6];  // 0x02
    uint8_t m_kData[0x20];  // 0x08
};

// The inner record behind the second value.  src: reasoned name
struct InnerRecord
{
    void* m_pValue;         // 0x00
    uint8_t m_bValid;       // 0x08
    uint8_t m_auUnk009[7];  // 0x09
    void* m_pHandle;        // 0x10
};

// The lazily resolved second value.  src: reasoned name
struct LazySecond
{
    uint8_t m_bValue;       // 0x00
    uint8_t m_bValid;       // 0x01
    uint8_t m_auUnk002[6];  // 0x02
    InnerRecord* m_pInner;  // 0x08
};

// The object with the flags at 0x130.  src: reasoned name
struct FlaggedObject
{
    uint8_t m_auUnk000[0x130];
    uint32_t m_uiFlags;     // 0x130
};

// The owning object.  src: reasoned name
struct OwnerObject
{
    LazyFirst* m_pFirst;    // 0x00
    LazySecond* m_pSecond;  // 0x08
};

// Resolves the first lazy value.  src: reasoned name
extern "C" uint8_t FUN_140adb050(void* pData);

// Resolves the inner handle.  src: reasoned name
extern "C" void** FUN_140adeaf0(void* pHandle);

// Resolves the flagged object.  src: reasoned name
extern "C" FlaggedObject* FUN_140154ea0(void* pValue);

// Tests both lazily resolved values.  src: reasoned name
bool FUN_140adb180(OwnerObject* pOwner)
{
    LazyFirst* pFirst = pOwner->m_pFirst;
    if (!pFirst->m_bValid)
    {
        pFirst->m_bValue = FUN_140adb050(pFirst->m_kData);
        if (!pFirst->m_bValid)
            pFirst->m_bValid = 1;
    }
    if (!pFirst->m_bValue)
        goto fail;

    LazySecond* pSecond = pOwner->m_pSecond;
    if (!pSecond->m_bValid)
    {
        InnerRecord* pInner = pSecond->m_pInner;
        if (!pInner->m_bValid)
        {
            pInner->m_pValue = FUN_140154ea0(*FUN_140adeaf0(pInner->m_pHandle));
            if (!pInner->m_bValid)
                pInner->m_bValid = 1;
        }

        FlaggedObject* pValue = (FlaggedObject*)pInner->m_pValue;
        pSecond->m_bValue = (pValue->m_uiFlags & 0x1E0000) == 0xE0000;
        if (!pSecond->m_bValid)
            pSecond->m_bValid = 1;
    }
    if (!pSecond->m_bValue)
        goto fail;
    return true;
fail:
    return false;
}
}   // namespace f4m_140adb180

// @f4 0x140adb250
namespace f4m_140adb250 {
struct EventData_140aded30
{
    uint8_t pad0[4];
    uint8_t valid;
};

struct BSTOptional_EventData_140aded30
{
    EventData_140aded30 data;
};

struct TargetNode_140adb250
{
    uint8_t pad0[0x1a];
    uint8_t kind;
};

struct TargetCache_140adb250
{
    bool value;
    uint8_t initialized;
    uint8_t pad02[6];
    void* source;
};

struct LambdaContext_140adb250
{
    void* sink;
    void* calculation;
    TargetCache_140adb250* cache;
};

extern "C" BSTOptional_EventData_140aded30* FUN_140aded30(void* sink);
extern "C" void* FUN_140adeaf0(void* calculation);
extern "C" bool FUN_140adb180(void* source);

// src: PC_PDB_2019 0x140adb250
bool lambda_0decbe5db9670466415220d42eed41b6_operator(LambdaContext_140adb250* self)
{
    if (FUN_140aded30(self->sink)->data.valid == 0)
        goto fail;

    if (*(void**)FUN_140adeaf0(self->calculation) == nullptr)
        goto fail;

    TargetNode_140adb250* node = (TargetNode_140adb250*)*(void**)FUN_140adeaf0(self->calculation);
    TargetNode_140adb250* matched = node->kind == 0x41 ? node : nullptr;
    if (matched == nullptr)
        goto fail;

    TargetCache_140adb250* cache = self->cache;
    if (cache->initialized == 0)
    {
        bool result = FUN_140adb180(&cache->source);
        cache->value = result;
        if (cache->initialized == 0)
            cache->initialized = 1;
    }

    if (cache->value == 0)
        goto fail;

    return true;

fail:
    return false;
}
}   // namespace f4m_140adb250

// @f4 0x140adb300
namespace f4m_140adb300 {
struct UnkFlagResult
{
    uint32_t unk00;
    bool set;
};

struct UnkHandle
{
    void* ptr;
};

UnkFlagResult* FUN_140ade770(void* object);
UnkHandle* FUN_140ade990(void* object);
UnkFlagResult* FUN_140ade860(void* object);
UnkHandle* FUN_140ade540(void* object);
UnkHandle* FUN_140adeaf0(void* object);
bool FUN_140adb250(void* data);

// Lazily evaluated condition: computed on first query, then cached.
struct UnkConditionA
{
    bool value;
    bool evaluated;
    void* flagSource;
    void* handleSource;

    bool Evaluate() const
    {
        if (FUN_140ade770(flagSource)->set && FUN_140ade990(handleSource)->ptr != 0)
            return true;
        return false;
    }

    bool Get()
    {
        if (!evaluated)
        {
            value = Evaluate();
            if (!evaluated)
                evaluated = true;
        }
        return value;
    }
};

struct UnkConditionB
{
    bool value;
    bool evaluated;
    void* flagSource;
    void* handleSource;

    bool Evaluate() const
    {
        if (FUN_140ade860(flagSource)->set && FUN_140ade540(handleSource)->ptr != 0)
            return true;
        return false;
    }

    bool Get()
    {
        if (!evaluated)
        {
            value = Evaluate();
            if (!evaluated)
                evaluated = true;
        }
        return value;
    }
};

struct UnkConditionC
{
    bool value;
    bool evaluated;
    uint64_t data;

    bool Get()
    {
        if (!evaluated)
        {
            value = FUN_140adb250(&data);
            if (!evaluated)
                evaluated = true;
        }
        return value;
    }
};

struct UnkConditionSet
{
    UnkConditionA* first;
    UnkConditionB* second;
    UnkConditionC* third;
    void* handleSourceA;
    void* handleSourceB;
};

uint32_t FUN_140adb300(UnkConditionSet* set)
{
    uint32_t result = 3;
    if (set->first->Get())
        return 0;
    if (set->second->Get())
    {
        if (!set->third->Get() || FUN_140ade540(set->handleSourceA)->ptr != FUN_140adeaf0(set->handleSourceB)->ptr)
            return 1;
    }
    if (set->third->Get())
        result = 2;
    return result;
}
}   // namespace f4m_140adb300

// @f4 0x140adb480
namespace f4m_140adb480 {
struct Source_140adb480;
int FUN_140adb300(Source_140adb480* source);

struct Cache_140adb480 {
    int value;                  // 0x00
    bool valid;                 // 0x04
    Source_140adb480* source;   // 0x08
};

struct Limit_140adb480 {
    char pad[0xa0];
    int limit;                  // 0xa0
};

struct Check_140adb480 {
    Cache_140adb480* cache;     // 0x00
    Limit_140adb480* limit;     // 0x08
};

bool FUN_140adb480(Check_140adb480* self)
{
    Cache_140adb480* cache = self->cache;
    if (!cache->valid) {
        cache->value = FUN_140adb300(cache->source);
        if (!cache->valid)
            cache->valid = true;
    }
    return cache->value <= self->limit->limit;
}
}   // namespace f4m_140adb480

// @f4 0x140adb4f0
namespace f4m_140adb4f0 {
// src: PDB 1.10.155 0x140adb4f0 (function name and captures; class, struct, member, method and layout of the
// stand-in types; untouched ranges are gaps named by their offset)

class Actor;
class TESObjectREFR;

struct PlayerActivatePickRefEvent;
struct PlayerAutoAimActorEvent;
struct VATSCommandTargetEvent;

// src: PDB 1.10.155 (enumeration EnemyHealthTargetType)
enum EnemyHealthTargetType
{
    VATS = 0,
    AUTO_AIM = 1,
    ACTIVATE = 2,
    NO_TARGET = 3
};

// src: PDB 1.10.155 (class template, member)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

// BSUntypedPointerHandle<21,5>::hNull (src: PDB 1.10.155), the null handle: one instance of a class-template static the
// shared map does not name, read through its placeholder
extern const BSUntypedPointerHandle<21, 5> DAT_1438cce04;

// src: PDB 1.10.155 (class template instance, base, the constructors and the assignments)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
    BSPointerHandle(const Handle& arHandle) : Handle(arHandle) {}
    BSPointerHandle(unsigned int auiBits) { this->iBits = auiBits; }

    const BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        this->iBits = arHandle.iBits;
        return *this;
    }

    const BSPointerHandle& operator=(const Handle& arHandle)
    {
        this->iBits = arHandle.iBits;
        return *this;
    }

    const BSPointerHandle& operator=(unsigned int auiBits)
    {
        this->iBits = auiBits;
        return *this;
    }
};

// src: PDB 1.10.155 (class template, the buffer, the flag and the accessors)
template <class T>
class BSTOptional
{
public:
    bool QHasValue() const { return hasValue; }
    T& QValue() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    const T& QValue() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }

    void SetValue(const T& arValue)
    {
        if (hasValue)
        {
            QValue() = arValue;
        }
        else
        {
            new (&AlignedBuffer) T(arValue);
            hasValue = true;
        }
    }

    typename std::aligned_storage<sizeof(T), __alignof(T)>::type AlignedBuffer;   // 00
    bool hasValue;
};

template <class TEvent>
class BSTValueEventSink;

// src: PDB 1.10.155 (class template instance, the nested class BSTEventValueData: its members and QValue)
template <>
class BSTValueEventSink<VATSCommandTargetEvent>
{
public:
    class BSTEventValueData
    {
    public:
        const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& QValue() const { return OptionalValue.QValue(); }

        BSTOptional<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > OptionalValue;   // 00
        bool EventReceived;                                                                           // 08
    };
};

// src: PDB 1.10.155 (class template instance, the nested class BSTEventValueData: its members and QValue)
template <>
class BSTValueEventSink<PlayerAutoAimActorEvent>
{
public:
    class BSTEventValueData
    {
    public:
        const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& QValue() const { return OptionalValue.QValue(); }

        BSTOptional<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > > OptionalValue;   // 00
        bool EventReceived;                                                                    // 08
    };
};

// src: PDB 1.10.155 (class template instance, the nested class BSTEventValueData: its members and QValue)
template <>
class BSTValueEventSink<PlayerActivatePickRefEvent>
{
public:
    class BSTEventValueData
    {
    public:
        const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& QValue() const { return OptionalValue.QValue(); }

        BSTOptional<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > OptionalValue;   // 00
        bool EventReceived;                                                                           // 08
    };
};

template <class TFunctor>
class BSTCachedCalculation;

class lambda_019abd0bc022d0a18453230dafb8e532;
class lambda_26f1cecd7c21a5c3f02e9f1fe3c5ce76;
class lambda_3d5bff639011fd1b561cacfefb8f98cd;
class lambda_0decbe5db9670466415220d42eed41b6;
class lambda_773cb59d12b1684b87f2ff5af1ca4804;
class lambda_ba98617837fa1a780a8bad2ae1e3d4b8;
class lambda_ab606b13b4bfb5741054d8316ffc9709;
class lambda_b43d918144cfba4af110d37f6d4c807e;
class lambda_c5b5acc74751226b440a3634d1a93d8b;
class HUDTargetHealthModel;

// The lambda of another function in this unit, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda returning the next target type: its captures and its call operator)
class lambda_80ecd6738a783c80c41aaeeb489e71f4
{
public:
    EnemyHealthTargetType operator()() const;

    BSTCachedCalculation<lambda_26f1cecd7c21a5c3f02e9f1fe3c5ce76>& hasVatsTarget;
    BSTCachedCalculation<lambda_3d5bff639011fd1b561cacfefb8f98cd>& hasAutoAimTarget;
    BSTCachedCalculation<lambda_0decbe5db9670466415220d42eed41b6>& hasActivateTarget;
    BSTCachedCalculation<lambda_773cb59d12b1684b87f2ff5af1ca4804>& spAutoAimTarget;
    BSTCachedCalculation<lambda_ba98617837fa1a780a8bad2ae1e3d4b8>& spActivateTarget;
};

// lambda_80ecd6738a783c80c41aaeeb489e71f4::operator() (src: PDB 1.10.155): the shared map has no name at this address.
EnemyHealthTargetType FUN_140adb300(const lambda_80ecd6738a783c80c41aaeeb489e71f4& arFunctor);

// The lambda of this function's cached calculation, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the functor of the next-possible-type calculation: its capture and its call operator)
class lambda_019abd0bc022d0a18453230dafb8e532
{
public:
    EnemyHealthTargetType operator()() const { return FUN_140adb300(nextTargetTypeCandidate); }

    lambda_80ecd6738a783c80c41aaeeb489e71f4& nextTargetTypeCandidate;
};

// src: PDB 1.10.155 (class template instance, base, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_019abd0bc022d0a18453230dafb8e532> : protected BSTOptional<EnemyHealthTargetType>
{
public:
    EnemyHealthTargetType& operator()()
    {
        if (!this->QHasValue()) this->SetValue(Functor());
        return this->QValue();
    }

    lambda_019abd0bc022d0a18453230dafb8e532 Functor;   // 08
};

// src: PDB 1.10.155 (the vats event functor lambda: its capture and its call operator)
class lambda_ab606b13b4bfb5741054d8316ffc9709
{
public:
    BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData operator()() const;

    HUDTargetHealthModel* __this;
};

// src: PDB 1.10.155 (class template instance, base, the functor member)
template <>
class BSTCachedCalculation<lambda_ab606b13b4bfb5741054d8316ffc9709>
    : protected BSTOptional<BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData>
{
public:
    // BSTCachedCalculation<lambda_ab606b13b4bfb5741054d8316ffc9709>::operator() (src: PDB 1.10.155): the shared map's
    // only name at this address is a placeholder.
    BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData& FUN_140ade770();

    lambda_ab606b13b4bfb5741054d8316ffc9709 Functor;   // 10
};

// The lambda of the vats-target calculation, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the functor of the vats-target calculation: its capture and its call operator)
class lambda_4df57953af3ca9ca31134a26b37202ea
{
public:
    const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > operator()() const { return copyVatsEvent.FUN_140ade770().QValue(); }

    BSTCachedCalculation<lambda_ab606b13b4bfb5741054d8316ffc9709>& copyVatsEvent;
};

// src: PDB 1.10.155 (class template instance, base, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_4df57953af3ca9ca31134a26b37202ea>
    : protected BSTOptional<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& operator()()
    {
        if (!this->QHasValue()) this->SetValue(Functor());
        return this->QValue();
    }

    lambda_4df57953af3ca9ca31134a26b37202ea Functor;   // 08
};

// src: PDB 1.10.155 (the auto-aim event functor lambda: its capture and its call operator)
class lambda_b43d918144cfba4af110d37f6d4c807e
{
public:
    BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData operator()() const;

    HUDTargetHealthModel* __this;
};

// src: PDB 1.10.155 (class template instance, base, the functor member)
template <>
class BSTCachedCalculation<lambda_b43d918144cfba4af110d37f6d4c807e>
    : protected BSTOptional<BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData>
{
public:
    // BSTCachedCalculation<lambda_b43d918144cfba4af110d37f6d4c807e>::operator() (src: PDB 1.10.155): the shared map's
    // only name at this address is a placeholder.
    BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData& FUN_140ade860();

    lambda_b43d918144cfba4af110d37f6d4c807e Functor;   // 10
};

// The lambda of the auto-aim-target calculation, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the functor of the auto-aim-target calculation: its capture and its call operator)
class lambda_b540a6ac14bfc19a20875d5f4f9a8dbf
{
public:
    const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > operator()() const { return copyAutoAimEvent.FUN_140ade860().QValue(); }

    BSTCachedCalculation<lambda_b43d918144cfba4af110d37f6d4c807e>& copyAutoAimEvent;
};

// src: PDB 1.10.155 (class template instance, base, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_b540a6ac14bfc19a20875d5f4f9a8dbf> : protected BSTOptional<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > >
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& operator()()
    {
        if (!this->QHasValue()) this->SetValue(Functor());
        return this->QValue();
    }

    lambda_b540a6ac14bfc19a20875d5f4f9a8dbf Functor;   // 08
};

// src: PDB 1.10.155 (the activate event functor lambda: its capture and its call operator)
class lambda_c5b5acc74751226b440a3634d1a93d8b
{
public:
    BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData operator()() const;

    HUDTargetHealthModel* __this;
};

// src: PDB 1.10.155 (class template instance, base, the functor member)
template <>
class BSTCachedCalculation<lambda_c5b5acc74751226b440a3634d1a93d8b>
    : protected BSTOptional<BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData>
{
public:
    // BSTCachedCalculation<lambda_c5b5acc74751226b440a3634d1a93d8b>::operator() (src: PDB 1.10.155): the shared map's
    // only name at this address is a placeholder.
    BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData& FUN_140aded30();

    lambda_c5b5acc74751226b440a3634d1a93d8b Functor;   // 10
};

// The lambda of the activate-target calculation, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the functor of the activate-target calculation: its capture and its call operator)
class lambda_689881a7ac8b4fc8f5f93f5b993a3b5b
{
public:
    const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > operator()() const { return copyActivateEvent.FUN_140aded30().QValue(); }

    BSTCachedCalculation<lambda_c5b5acc74751226b440a3634d1a93d8b>& copyActivateEvent;
};

// src: PDB 1.10.155 (class template instance, base, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_689881a7ac8b4fc8f5f93f5b993a3b5b>
    : protected BSTOptional<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& operator()()
    {
        if (!this->QHasValue()) this->SetValue(Functor());
        return this->QValue();
    }

    lambda_689881a7ac8b4fc8f5f93f5b993a3b5b Functor;   // 08
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda inside HUDTargetHealthModel::UpdateHUDModel: its captures in their order and its call operator)
class lambda_bf636fe8b821fab1baf9a941dda72909
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > operator()() const;

    BSTCachedCalculation<lambda_019abd0bc022d0a18453230dafb8e532>& nextPossibleType;
    BSTCachedCalculation<lambda_4df57953af3ca9ca31134a26b37202ea>& hVatsTarget;
    BSTCachedCalculation<lambda_b540a6ac14bfc19a20875d5f4f9a8dbf>& hAutoAimTarget;
    BSTCachedCalculation<lambda_689881a7ac8b4fc8f5f93f5b993a3b5b>& hActivateTarget;
};

// src: PDB 1.10.155 0x140adb4f0 (the lambda's call operator)
BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > lambda_bf636fe8b821fab1baf9a941dda72909::operator()() const
{
    // Q14: the handle the lambda returns, kept for the bytes (the PDB lists no such local)
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget = DAT_1438cce04;
    switch (nextPossibleType())
    {
    case VATS:
        hTarget = hVatsTarget();
        break;

    case AUTO_AIM:
        hTarget = hAutoAimTarget();
        break;

    case ACTIVATE:
        hTarget = hActivateTarget();
        break;
    }
    return hTarget;
}
}   // namespace f4m_140adb4f0

// @f4 0x140adb5c0
namespace f4m_140adb5c0 {
template <class T>
class BSTOptional
{
public:
	T& Value() { return *reinterpret_cast<T*>(&AlignedBuffer); }
	const T& Value() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }

	int HasEqualValue(const T& arValue) const
	{
		if (hasValue && Value() == arValue)
			return 1;
		return 0;
	}

	bool SetValueIfDifferent(const T& arValue)
	{
		uint8_t bSame = HasEqualValue(arValue);
		bool bDifferent = bSame == 0;
		if (bDifferent)
		{
			if (hasValue)
			{
				Value() = arValue;
			}
			else
			{
				T* pValue = &Value();
				*pValue = arValue;
				hasValue = true;
			}
		}
		return bDifferent;
	}

	typename std::aligned_storage<sizeof(T), std::alignment_of<T>::value>::type AlignedBuffer;
	bool hasValue;
};

// Target identity reported by the health meter.
struct TargetValue
{
	TargetValue() {}

	bool operator==(const TargetValue& arOther) const { return uiValue == arOther.uiValue; }

	uint32_t uiValue;
};

struct HUDTargetHealthModel
{
	const void* const* vtable;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	uint64_t unk20;
	uint64_t unk28;
	uint64_t unk30;
	uint64_t unk38;
	uint64_t unk40;
	uint64_t unk48;
	uint64_t unk50;
	uint64_t unk58;
	uint64_t unk60;
	uint64_t unk68;
	uint64_t unk70;
	uint64_t unk78;
	uint64_t unk80;
	uint64_t unk88;
	uint64_t unk90;
	BSTOptional<TargetValue> kTarget;  // 98
};

struct CachedVisibility
{
	const bool& FUN_140adf210();
};

struct TargetValueGetter
{
	TargetValue FUN_140adb4f0() const;
};

struct UpdateTargetClosure
{
	CachedVisibility* pVisible;
	HUDTargetHealthModel* pModel;
	const TargetValueGetter* pGetTarget;

	bool FUN_140adb5c0() const;
};

// Refreshes the cached target when the meter is visible; true if it changed.
bool UpdateTargetClosure::FUN_140adb5c0() const
{
	return pVisible->FUN_140adf210() && pModel->kTarget.SetValueIfDifferent(pGetTarget->FUN_140adb4f0());
}
}   // namespace f4m_140adb5c0

// @f4 0x140adb660
namespace f4m_140adb660 {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
};

struct Arg1
{
	unsigned __int64 u0;
};

void FUN_14000ab60(unsigned __int64);

Arg1* FUN_140adb660(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apThis->u0;
	apArg1->u0 = 0;
	FUN_14000ab60(v0 + 0x98);
	return apArg1;
}
}   // namespace f4m_140adb660

// @f4 0x140adb6a0
namespace f4m_140adb6a0 {
class ChainKey;
class ChainLink;
class ChainTarget;

ChainLink* FUN_140adec60(ChainKey* key);    // finds the link for the key
void* FUN_140154ea0(ChainTarget* target);  // works on the link's target

// src: reasoned name. Holds a chain key.
struct ChainHolder {
    ChainKey* key;  // 00
};

// src: reasoned name. A link whose first field is its target.
class ChainLink {
public:
    ChainTarget* target;  // 00
};

// src: reasoned name (one instance of a forwarding template). Looks up the held key's link and forwards its target.
void* FUN_140adb6a0(const ChainHolder* holder)
{
    return FUN_140154ea0(FUN_140adec60(holder->key)->target);
}
}   // namespace f4m_140adb6a0

// @f4 0x140adb6d0
namespace f4m_140adb6d0 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

CachedObject** FUN_140adec60(CacheSource* source);  // finds the slot for the source
CachedObject* FUN_140154ea0(CachedObject* object);  // resolves what the slot holds

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140154ea0(*FUN_140adec60(cache->source)));
    }
    return cache->value;
}

class LazyGlobalSource;
extern LazyGlobalSource* DAT_145aa4388;  // the second argument

bool FUN_140dff960(CachedObject* object, LazyGlobalSource* owner);  // the test

// src: reasoned name (one instance of a functor template). Tests the lazily cached object with the global owner
// (read before the cache is filled).
bool FUN_140adb6d0(HeldLazyCache** holder)
{
    HeldLazyCache* cache = *holder;
    LazyGlobalSource* owner = DAT_145aa4388;
    return FUN_140dff960(GetCached(cache), owner);
}
}   // namespace f4m_140adb6d0

// @f4 0x140adb740
namespace f4m_140adb740 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

CachedObject** FUN_140adec60(CacheSource* source);  // finds the slot for the source
CachedObject* FUN_140154ea0(CachedObject* object);  // resolves what the slot holds

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140154ea0(*FUN_140adec60(cache->source)));
    }
    return cache->value;
}

class LazyGlobalSource;
extern LazyGlobalSource* DAT_145aa4388;  // the second argument

bool FUN_140d91080(CachedObject* object, LazyGlobalSource* owner);  // the test

// src: reasoned name (one instance of a functor template). Tests the lazily cached object with the global owner
// (read before the cache is filled).
bool FUN_140adb740(HeldLazyCache** holder)
{
    HeldLazyCache* cache = *holder;
    LazyGlobalSource* owner = DAT_145aa4388;
    return FUN_140d91080(GetCached(cache), owner);
}
}   // namespace f4m_140adb740

// @f4 0x140adb7b0
namespace f4m_140adb7b0 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

CachedObject** FUN_140adec60(CacheSource* source);  // finds the slot for the source
CachedObject* FUN_140154ea0(CachedObject* object);  // resolves what the slot holds

class VirtualView_192 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6A();
    virtual void Unk6B();
    virtual void Unk6C();
    virtual void Unk6D();
    virtual void Unk6E();
    virtual void Unk6F();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual void Unk7A();
    virtual void Unk7B();
    virtual void Unk7C();
    virtual void Unk7D();
    virtual void Unk7E();
    virtual void Unk7F();
    virtual void Unk80();
    virtual void Unk81();
    virtual void Unk82();
    virtual void Unk83();
    virtual void Unk84();
    virtual void Unk85();
    virtual void Unk86();
    virtual void Unk87();
    virtual void Unk88();
    virtual void Unk89();
    virtual void Unk8A();
    virtual void Unk8B();
    virtual void Unk8C();
    virtual void Unk8D();
    virtual void Unk8E();
    virtual void Unk8F();
    virtual void Unk90();
    virtual void Unk91();
    virtual void Unk92();
    virtual void Unk93();
    virtual void Unk94();
    virtual void Unk95();
    virtual void Unk96();
    virtual void Unk97();
    virtual void Unk98();
    virtual void Unk99();
    virtual void Unk9A();
    virtual void Unk9B();
    virtual void Unk9C();
    virtual void Unk9D();
    virtual void Unk9E();
    virtual void Unk9F();
    virtual void UnkA0();
    virtual void UnkA1();
    virtual void UnkA2();
    virtual void UnkA3();
    virtual void UnkA4();
    virtual void UnkA5();
    virtual void UnkA6();
    virtual void UnkA7();
    virtual void UnkA8();
    virtual void UnkA9();
    virtual void UnkAA();
    virtual void UnkAB();
    virtual void UnkAC();
    virtual void UnkAD();
    virtual void UnkAE();
    virtual void UnkAF();
    virtual void UnkB0();
    virtual void UnkB1();
    virtual void UnkB2();
    virtual void UnkB3();
    virtual void UnkB4();
    virtual void UnkB5();
    virtual void UnkB6();
    virtual void UnkB7();
    virtual void UnkB8();
    virtual void UnkB9();
    virtual void UnkBA();
    virtual void UnkBB();
    virtual void UnkBC();
    virtual void UnkBD();
    virtual void UnkBE();
    virtual void UnkBF();
    virtual bool Call(bool flag);  // C0 (reasoned name)
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140154ea0(*FUN_140adec60(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a functor template over a lazily cached object).
bool FUN_140adb7b0(HeldLazyCache** holder)
{
    HeldLazyCache* cache = *holder;
    return reinterpret_cast<VirtualView_192*>(GetCached(cache))->Call(true);
}
}   // namespace f4m_140adb7b0

// @f4 0x140adb950
namespace f4m_140adb950 {
extern int32_t DAT_14377c550;  // the threshold

int32_t FUN_140adb820(void* part);  // computes the value

// src: reasoned name. A value computed once from the part at +8, and whether it has been.
struct LazyLevel {
    int32_t value;  // 00
    bool isSet;     // 04
    char unk05[3];
    char part[8];   // 08
};

// src: reasoned name. A functor holding the lazy value.
struct LazyLevelHolder {
    LazyLevel* lazy;  // 00
};

// src: reasoned name (one instance of a condition template). Computes the value the first time; whether its size is
// above the threshold.
bool FUN_140adb950(LazyLevelHolder* holder)
{
    LazyLevel* lazy = holder->lazy;
    if (!lazy->isSet) {
        lazy->value = FUN_140adb820(lazy->part);
        if (!lazy->isSet) {
            lazy->isSet = true;
        }
    }
    return abs(lazy->value) > DAT_14377c550;
}
}   // namespace f4m_140adb950

// @f4 0x140adb9b0
namespace f4m_140adb9b0 {
extern "C" void* FUN_14006b1f0(void* self);
extern "C" void* FUN_140adec60(void* self);
extern "C" void* FUN_140154ea0(void* self);
extern "C" void FUN_140df6140(void* a, void* b);

struct Cls_140adb9b0 {
    void* unk00;
    uint8_t unk08;
};

extern "C" void FUN_140adb9b0(Cls_140adb9b0* self)
{
    void* r = FUN_14006b1f0(self);
    Cls_140adb9b0* p = static_cast<Cls_140adb9b0*>(self->unk00);
    void* rdi = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0xd8);
    if (p->unk08 == 0) {
        void* q = FUN_140adec60(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x10));
        void* v = FUN_140154ea0(*reinterpret_cast<void**>(q));
        p->unk00 = v;
        if (p->unk08 == 0) {
            p->unk08 = 1;
        }
    }
    FUN_140df6140(p->unk00, rdi);
}
}   // namespace f4m_140adb9b0

// @f4 0x140adba70
namespace f4m_140adba70 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

CachedObject** FUN_140adec60(CacheSource* source);  // finds the slot for the source
CachedObject* FUN_140154ea0(CachedObject* object);  // resolves what the slot holds

class VirtualView_92 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual bool Call();  // 5C (reasoned name)
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140154ea0(*FUN_140adec60(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a functor template over a lazily cached object).
bool FUN_140adba70(HeldLazyCache** holder)
{
    HeldLazyCache* cache = *holder;
    return reinterpret_cast<VirtualView_92*>(GetCached(cache))->Call();
}
}   // namespace f4m_140adba70

// @f4 0x140adbae0
namespace f4m_140adbae0 {
// The cached id record held by the object.  src: reasoned name
struct CachedId {
    uint32_t id;      // 0x00
    uint8_t cached;   // 0x04
};

// The object compared against the cached id.  src: reasoned name
struct ComparedObject {
    unsigned char unknown00[0x98];  // 0x00
    uint32_t field98;               // 0x98
};

// The owning object.  src: reasoned name
struct OwnerObject {
    CachedId* cachedId;         // 0x00
    ComparedObject* compared;   // 0x08
    void* handle;               // 0x10
};

// The singleton the id comes from.  src: reasoned name
struct IdSource {
    unsigned char unknown00[0x14];  // 0x00
    uint32_t field14;               // 0x14
};

// A node of the chain the final predicate walks.  src: reasoned name
struct ChainNode {
    unsigned char unknown000[0xb0];  // 0x000
    ChainNode* parent;               // 0x0b0
    uint32_t flags;                  // 0x0b8
};

extern "C" IdSource* DAT_1458ceb30;
extern "C" ChainNode** FUN_140ade4d0(void* handle);
extern "C" bool FUN_1402c21f0(ChainNode* node);

// Checks that the cached id matches the compared object and that the chain node
// derived from the handle is flagged.  src: reasoned name
bool CheckCachedNode(OwnerObject* self)
{
    ComparedObject* compared = self->compared;
    CachedId* cached = self->cachedId;
    if (!cached->cached) {
        self->cachedId->id = DAT_1458ceb30->field14;
        cached->cached = 1;
    }
    if (cached->id != compared->field98)
        return false;
    if (*FUN_140ade4d0(self->handle) == 0)
        goto fail;
    {
        ChainNode* node = *FUN_140ade4d0(self->handle);
        bool ok;
        if (node->parent) {
            ok = FUN_1402c21f0(node->parent);
            goto done;
        }
        ok = (node->flags >> 5) & 1;
done:
        if (!ok)
            goto fail;
    }
    return true;
fail:
    return false;
}
}   // namespace f4m_140adbae0

// @f4 0x140adbc20
namespace f4m_140adbc20 {
// addr: 0x140adbc20
// src: PC_PDB_2019 0x140adbc20
// src: public symbol name, PC_PDB_2019 0x140adbc20
// <lambda_5dbb9043a061e768e2d1006b8cb894c0>::operator() in HUDTargetHealthModel.cpp

struct OwnerObject_140adbc20
{
    char pad00[8];
};

struct TargetState_140adbc20
{
    char pad00[0x9c];
    bool valid;
    char pad9d[3];
    int  mode;
};

struct LazyRef_140adbc20
{
    void* value;
    bool  set;
    void* getter;
};

struct LazyModeFlag_140adbc20
{
    bool                   value;
    bool                   set;
    TargetState_140adbc20* state;
};

struct LazyNodeFlag_140adbc20
{
    bool                  value;
    bool                  set;
    char                  pad02[6];
    OwnerObject_140adbc20 node;
};

struct LazyDataFlag_140adbc20
{
    bool value;
    bool set;
    char pad02[6];
    char data[8];
};

struct Lambda_140adbc20
{
    TargetState_140adbc20*  state;
    LazyRef_140adbc20*      ref;
    LazyModeFlag_140adbc20* modeFlag;
    void*                   getterA;
    void*                   getterB;
    LazyNodeFlag_140adbc20* nodeFlag;
    void*                   getterC;
    LazyDataFlag_140adbc20* dataFlag;
};

bool FUN_140adbae0(OwnerObject_140adbc20* a_node);
void** FUN_140adec60(void* a_getter);
void* FUN_140154ea0(void* a_ref);
bool* FUN_140ade070(void* a_getter);
bool* FUN_140adea80(void* a_getter);
bool* FUN_140adf060(void* a_getter);
bool FUN_140adb250(void* a_data);

bool FUN_140adbc20(Lambda_140adbc20* a_this)
{
    auto getRef = [](LazyRef_140adbc20* a_lazy) -> void* {
        if (!a_lazy->set) {
            void* v = FUN_140154ea0(*FUN_140adec60(a_lazy->getter));
            a_lazy->value = v;
            if (!a_lazy->set) {
                a_lazy->set = true;
            }
        }
        return a_lazy->value;
    };
    auto getModeFlag = [](LazyModeFlag_140adbc20* a_lazy) -> bool {
        if (!a_lazy->set) {
            bool& r = a_lazy->value;
            r = a_lazy->state->mode == 0;
            a_lazy->set = true;
        }
        return a_lazy->value;
    };
    auto getNodeFlag = [](LazyNodeFlag_140adbc20* a_lazy) -> bool {
        if (!a_lazy->set) {
            bool v = FUN_140adbae0(&a_lazy->node);
            a_lazy->value = v;
            if (!a_lazy->set) {
                a_lazy->set = true;
            }
        }
        return a_lazy->value;
    };
    auto getDataFlag = [](LazyDataFlag_140adbc20* a_lazy) -> bool {
        if (!a_lazy->set) {
            bool v = FUN_140adb250(a_lazy->data);
            a_lazy->value = v;
            if (!a_lazy->set) {
                a_lazy->set = true;
            }
        }
        return a_lazy->value;
    };

    return a_this->state->valid && a_this->state->mode != 3 && getRef(a_this->ref)
        && (getModeFlag(a_this->modeFlag)
            || (!*FUN_140ade070(a_this->getterA) && !*FUN_140adea80(a_this->getterB) && !getNodeFlag(a_this->nodeFlag) && *FUN_140adf060(a_this->getterC))
            || getDataFlag(a_this->dataFlag));
}
}   // namespace f4m_140adbc20

// @f4 0x140adbd50
namespace f4m_140adbd50 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

CachedObject** FUN_140adec60(CacheSource* source);  // finds the slot for the source
CachedObject* FUN_140154ea0(CachedObject* object);  // resolves what the slot holds

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140154ea0(*FUN_140adec60(cache->source)));
    }
    return cache->value;
}

// src: modding community (BSFixedString: one pooled string handle).
struct PooledNameResult {
    void* handle;  // 00
};

const char* FUN_14040b760(CachedObject* object);  // the object's name
void FUN_141b41d40(PooledNameResult* string, const char* text);  // BSFixedString's constructor from text

// src: reasoned name (one instance of a functor template). Makes a BSFixedString of the lazily cached object's
// name in the result and returns it.
PooledNameResult* FUN_140adbd50(HeldLazyCache** holder, PooledNameResult* result)
{
    HeldLazyCache* cache = *holder;
    FUN_141b41d40(result, FUN_14040b760(GetCached(cache)));
    return result;
}
}   // namespace f4m_140adbd50

// @f4 0x140adbdd0
namespace f4m_140adbdd0 {
// src: PDB 1.10.155 0x140adbdd0 (function name and captures; class, struct, member, method and layout of the
// stand-in types; untouched ranges are gaps named by their offset)

class Actor;
class HandleManager;
class TESObjectREFR;
struct HUDEnemyHealthDisplayEvent;

// src: PDB 1.10.155 (enumeration EnemyHealthTargetType)
enum EnemyHealthTargetType
{
    VATS = 0,
    AUTO_AIM = 1,
    ACTIVATE = 2,
    NO_TARGET = 3
};

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (struct, members)
struct HUDEnemyHealthDisplayData
{
    BSFixedString TargetName;       // 00
    float EnemyHealth;              // 08
    float BackgroundHealth;         // 0c
    bool UseHUDWarningColor;        // 10
    bool ShowLegendaryIcon;         // 11
    bool ShowSkullIcon;             // 12
    uint8_t unknown013[0x5];
};

// src: PDB 1.10.155 (class template, the buffer, the flag and the accessors)
template <class T>
class BSTOptional
{
public:
    bool QHasValue() const { return hasValue; }
    T& QValue() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    const T& QValue() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }

    void SetValue(const T& arValue)
    {
        if (hasValue)
        {
            QValue() = arValue;
        }
        else
        {
            new (&AlignedBuffer) T(arValue);
            hasValue = true;
        }
    }

    std::_Align_type<T, sizeof(T)> AlignedBuffer;   // 00
    bool hasValue;
};

template <class TEvent>
class BSTValueEventSource;

// src: PDB 1.10.155 (class template instance, the optional value and the data lock)
template <>
class BSTValueEventSource<HUDEnemyHealthDisplayEvent>
{
public:
    bool QHasValue() const
    {
        BSAutoLock<BSSpinLock> dataLock(DataLock);
        return OptionalValue.QHasValue();
    }

    BSSpinLock& QDataLock() const { return DataLock; }

    uint8_t unknown000[0x8];
    BSTOptional<HUDEnemyHealthDisplayData> OptionalValue;   // 08
    mutable BSSpinLock DataLock;                            // 28
};

// src: PDB 1.10.155 (class, members)
class HUDTargetHealthModel
{
public:
    uint8_t unknown000[0xa0];
    EnemyHealthTargetType eCurrentTargetType;                                  // a0
    uint8_t unknown0a4[0x4];
    BSTValueEventSource<HUDEnemyHealthDisplayEvent> CurrentEnemyHealthData;   // a8
};

// src: PDB 1.10.155 (bases, IsDead in slot 192 and its parameter; the size, 0x110); its other slots by their offset
class TESObjectREFR : public TESForm
{
public:
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2A0();
    virtual void unknown2A8();
    virtual void unknown2B0();
    virtual void unknown2B8();
    virtual void unknown2C0();
    virtual void unknown2C8();
    virtual void unknown2D0();
    virtual void unknown2D8();
    virtual void unknown2E0();
    virtual void unknown2E8();
    virtual void unknown2F0();
    virtual void unknown2F8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3A0();
    virtual void unknown3A8();
    virtual void unknown3B0();
    virtual void unknown3B8();
    virtual void unknown3C0();
    virtual void unknown3C8();
    virtual void unknown3D0();
    virtual void unknown3D8();
    virtual void unknown3E0();
    virtual void unknown3E8();
    virtual void unknown3F0();
    virtual void unknown3F8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4A0();
    virtual void unknown4A8();
    virtual void unknown4B0();
    virtual void unknown4B8();
    virtual void unknown4C0();
    virtual void unknown4C8();
    virtual void unknown4D0();
    virtual void unknown4D8();
    virtual void unknown4E0();
    virtual void unknown4E8();
    virtual void unknown4F0();
    virtual void unknown4F8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5A0();
    virtual void unknown5A8();
    virtual void unknown5B0();
    virtual void unknown5B8();
    virtual void unknown5C0();
    virtual void unknown5C8();
    virtual void unknown5D0();
    virtual void unknown5D8();
    virtual void unknown5E0();
    virtual void unknown5E8();
    virtual void unknown5F0();
    virtual void unknown5F8();

    virtual bool IsDead(bool abNotEssential) const;
};

// src: PDB 1.10.155 (base)
class Actor : public TESObjectREFR
{
};

// src: PDB 1.10.155 0x140154ea0 (GetAsActor, the shared map has no name at this address)
Actor* FUN_140154ea0(TESForm* apForm);

template <class T, class Manager>
class BSPointerHandleManagerInterface;

// src: PDB 1.10.155 (class template, the dereference and the conversion)
template <class T>
class BSPointerHandleSmartPointer
{
public:
    operator TESObjectREFR*() const { return pPtr; }

    TESObjectREFR* pPtr;
};

template <class TFunctor>
class BSTCachedCalculation;

class lambda_019abd0bc022d0a18453230dafb8e532;
class lambda_26f1cecd7c21a5c3f02e9f1fe3c5ce76;
class lambda_3d5bff639011fd1b561cacfefb8f98cd;
class lambda_0decbe5db9670466415220d42eed41b6;
class lambda_773cb59d12b1684b87f2ff5af1ca4804;
class lambda_ba98617837fa1a780a8bad2ae1e3d4b8;
class lambda_bf636fe8b821fab1baf9a941dda72909;

// The lambda of another function in this unit, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda returning the next target type: its captures and its call operator)
class lambda_80ecd6738a783c80c41aaeeb489e71f4
{
public:
    EnemyHealthTargetType operator()() const;

    BSTCachedCalculation<lambda_26f1cecd7c21a5c3f02e9f1fe3c5ce76>& hasVatsTarget;
    BSTCachedCalculation<lambda_3d5bff639011fd1b561cacfefb8f98cd>& hasAutoAimTarget;
    BSTCachedCalculation<lambda_0decbe5db9670466415220d42eed41b6>& hasActivateTarget;
    BSTCachedCalculation<lambda_773cb59d12b1684b87f2ff5af1ca4804>& spAutoAimTarget;
    BSTCachedCalculation<lambda_ba98617837fa1a780a8bad2ae1e3d4b8>& spActivateTarget;
};

// lambda_80ecd6738a783c80c41aaeeb489e71f4::operator() (src: PDB 1.10.155): the shared map has no name at this address.
EnemyHealthTargetType FUN_140adb300(const lambda_80ecd6738a783c80c41aaeeb489e71f4& arFunctor);

// The lambda of the next-possible-type calculation, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the functor of the next-possible-type calculation: its capture and its call operator)
class lambda_019abd0bc022d0a18453230dafb8e532
{
public:
    EnemyHealthTargetType operator()() const { return FUN_140adb300(nextTargetTypeCandidate); }

    lambda_80ecd6738a783c80c41aaeeb489e71f4& nextTargetTypeCandidate;
};

// src: PDB 1.10.155 (class template instance, base, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_019abd0bc022d0a18453230dafb8e532> : protected BSTOptional<EnemyHealthTargetType>
{
public:
    EnemyHealthTargetType& operator()()
    {
        if (!this->QHasValue()) this->SetValue(Functor());
        return this->QValue();
    }

    lambda_019abd0bc022d0a18453230dafb8e532 Functor;   // 08
};

// The lambda of the current-health-target calculation, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the functor of the current-health-target calculation: its capture and its call operator)
class lambda_bf069a7c8ec8c216d9da7291f1c17014
{
public:
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > operator()() const;

    HUDTargetHealthModel* __this;
};

// src: PDB 1.10.155 (class template instance, base, the functor member)
template <>
class BSTCachedCalculation<lambda_bf069a7c8ec8c216d9da7291f1c17014>
    : protected BSTOptional<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > >
{
public:
    // BSTCachedCalculation<lambda_bf069a7c8ec8c216d9da7291f1c17014>::operator() (src: PDB 1.10.155): the shared map
    // has no name at this address.
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >& FUN_140adec60();

    lambda_bf069a7c8ec8c216d9da7291f1c17014 Functor;   // 10
};

// The lambda of the actor calculation, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the functor of the actor calculation: its capture and its call operator)
class lambda_5537029308285350b9ffb8471d0feb65
{
public:
    Actor* operator()() const { return FUN_140154ea0(spCurrentHealthTarget.FUN_140adec60()); }

    BSTCachedCalculation<lambda_bf069a7c8ec8c216d9da7291f1c17014>& spCurrentHealthTarget;
};

// src: PDB 1.10.155 (class template instance, base, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_5537029308285350b9ffb8471d0feb65> : protected BSTOptional<Actor*>
{
public:
    Actor*& operator()()
    {
        if (!this->QHasValue()) this->SetValue(Functor());
        return this->QValue();
    }

    lambda_5537029308285350b9ffb8471d0feb65 Functor;   // 10
};

// The lambda of the is-dead calculation, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the functor of the is-dead calculation: its capture and its call operator)
class lambda_3c71c23d98439dedd5bd28defcc5be83
{
public:
    bool operator()() const { return pactor()->IsDead(true); }

    BSTCachedCalculation<lambda_5537029308285350b9ffb8471d0feb65>& pactor;
};

// src: PDB 1.10.155 (class template instance, base, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_3c71c23d98439dedd5bd28defcc5be83> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(Functor());
        return this->QValue();
    }

    lambda_3c71c23d98439dedd5bd28defcc5be83 Functor;   // 08
};

// The lambda of the update-health-target calculation, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the functor of the update-health-target calculation: its captures in their order and its call operator)
class lambda_ebed50ea2226a122736c4908991c3de8
{
public:
    bool operator()() const { return nextPossibleType() <= __this->eCurrentTargetType; }

    BSTCachedCalculation<lambda_019abd0bc022d0a18453230dafb8e532>& nextPossibleType;
    HUDTargetHealthModel* __this;
};

// src: PDB 1.10.155 (class template instance, base, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_ebed50ea2226a122736c4908991c3de8> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(Functor());
        return this->QValue();
    }

    lambda_ebed50ea2226a122736c4908991c3de8 Functor;   // 08
};

// The lambda of the health-target-changed calculation, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the functor of the health-target-changed calculation: its captures in their order and its call operator)
class lambda_fc4892b8dd79df846bd920ec7491852e
{
public:
    bool operator()() const;

    BSTCachedCalculation<lambda_ebed50ea2226a122736c4908991c3de8>& updateHealthTarget;
    HUDTargetHealthModel* __this;
    lambda_bf636fe8b821fab1baf9a941dda72909& getNextHealthTarget;
};

// lambda_fc4892b8dd79df846bd920ec7491852e::operator() (src: PDB 1.10.155): the shared map has no name at this address.
bool FUN_140adb5c0(const lambda_fc4892b8dd79df846bd920ec7491852e& arFunctor);

// src: PDB 1.10.155 (class template instance, base, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_fc4892b8dd79df846bd920ec7491852e> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(FUN_140adb5c0(Functor));
        return this->QValue();
    }

    lambda_fc4892b8dd79df846bd920ec7491852e Functor;   // 08
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda inside HUDTargetHealthModel::UpdateHUDModel: its captures in their order and its call operator)
class lambda_2af2aa84daa689d434709a8e5ee82d7e
{
public:
    bool operator()() const;

    HUDTargetHealthModel* __this;
    BSTCachedCalculation<lambda_fc4892b8dd79df846bd920ec7491852e>& healthTargetChanged;
    BSTCachedCalculation<lambda_ebed50ea2226a122736c4908991c3de8>& updateHealthTarget;
    BSTCachedCalculation<lambda_3c71c23d98439dedd5bd28defcc5be83>& isDead;
};

// src: PDB 1.10.155 0x140adbdd0 (the lambda's call operator)
bool lambda_2af2aa84daa689d434709a8e5ee82d7e::operator()() const
{
    return !__this->CurrentEnemyHealthData.QHasValue() || healthTargetChanged() || updateHealthTarget() || !isDead();
}
}   // namespace f4m_140adbdd0

// @f4 0x140adbf30
namespace f4m_140adbf30 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    Object2* m0;
    Object4* m8;
    Object7* m10;
};

struct Object2
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    Object3* m8;
};

struct Object3
{
    uint8_t pad0[0xa0];
    int ma0;
};

struct Object4
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    Object5* m8;
};

struct Object5
{
    void* m0;
    unsigned char m8;
    uint8_t pad9[0x7];
    void* m10;
};

struct Object6
{
    void* m0;
};

struct Object7
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    Object8* m8;
};

struct Object8
{
    void* m0;
    unsigned char m8;
    uint8_t pad9[0x7];
    void* m10;
};

struct Object9
{
    unsigned char m0;
    unsigned char m1;
};

extern void* DAT_145aa4388;
void* FUN_140154ea0(void*);
Object6* FUN_140adec60(void*, void*);
unsigned char FUN_140d91080(void*, void*);
unsigned char FUN_140dff960(void*, void*);

unsigned char FUN_140adbf30(Object* apArg1)
{
    Object2* value3 = apArg1->m0;
    if (apArg1->m0->m1 == 0)
    {
        Object2* value = apArg1->m0;
        (&apArg1->m0->m0)[0] = (apArg1->m0->m8->ma0 == 0);
        value->m1 = 1;
        value3 = value;
    }
    Object9* value23;
    if (value3->m0 != 0)
    {
        Object4* value9 = apArg1->m8;
        if (apArg1->m8->m1 != 0)
        {
            return apArg1->m8->m0;
        }
        Object5* value10 = apArg1->m8->m8;
        void* value11 = DAT_145aa4388;
        if (apArg1->m8->m8->m8 == 0)
        {
            Object4* value4 = apArg1->m8;
            Object5* value5 = apArg1->m8->m8;
            void* value6 = DAT_145aa4388;
            Object6* result = (Object6*)(FUN_140adec60(apArg1->m8->m8->m10, value3));
            void* result2 = FUN_140154ea0(result->m0);
            (&value5->m0)[0] = result2;
            if (value5->m8 == 0)
            {
                value5->m8 = 1;
            }
            value9 = value4;
            value10 = value5;
            value11 = value6;
        }
        (&value9->m0)[0] = FUN_140d91080(value10->m0, value11);
        value23 = (Object9*)value9;
    }
    else
    {
        Object7* value18 = apArg1->m10;
        if (apArg1->m10->m1 != 0)
        {
            return apArg1->m10->m0;
        }
        Object8* value19 = apArg1->m10->m8;
        void* value20 = DAT_145aa4388;
        if (apArg1->m10->m8->m8 == 0)
        {
            Object7* value13 = apArg1->m10;
            Object8* value14 = apArg1->m10->m8;
            void* value15 = DAT_145aa4388;
            Object6* result4 = (Object6*)(FUN_140adec60(apArg1->m10->m8->m10, value3));
            void* result5 = FUN_140154ea0(result4->m0);
            (&value14->m0)[0] = result5;
            if (value14->m8 == 0)
            {
                value14->m8 = 1;
            }
            value18 = value13;
            value19 = value14;
            value20 = value15;
        }
        (&value18->m0)[0] = FUN_140dff960(value19->m0, value20);
        value23 = (Object9*)value18;
    }
    if (value23->m1 == 0)
    {
        value23->m1 = 1;
    }
    return value23->m0;
}
}   // namespace f4m_140adbf30
