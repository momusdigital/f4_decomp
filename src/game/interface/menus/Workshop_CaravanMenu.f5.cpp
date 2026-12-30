// Functions of game/interface/menus/Workshop_CaravanMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include "types/BGSKeyword.h"
#include "BSTEventSink.h"
#include "types/BSAnimationGraphEvent.h"
#include "BSTArray_inst.h"
#include "BSTEventSource.h"
#include "BSTSingletonImplicit.h"
#include "shared/HandleManager.h"
#include "IAnimationGraphManagerHolder.h"

// @f4 0x140c02dc0  game/interface/menus/Workshop_CaravanMenu.cpp:138
namespace ns_Workshop_CaravanMenu_lambda_ab131299_operator_call {
class TESWorldSpace {
public:
    TESWorldSpace* GetParentWorldSimple() const;
};
class ActorValueInfo;
class TESObjectCELL;
class BSHandleRefObject : public NiRefObject {
public:
    void DecRef() {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};
class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const;
};
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetValue(const ActorValueInfo&) const;
};
namespace ActorValueEvents { class ActorValueChangedEvent; }
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A operator-(const NiPoint3A& rhs) const {
        NiPoint3A delta;
        _mm_store_ps(&delta.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&rhs.x)));
        return delta;
    }
    float Length() const {
        __m128 delta = _mm_load_ps(&x);
        __m128 sum = _mm_mul_ps(delta, delta);
        __m128 lanes = _mm_shuffle_ps(sum, sum, _MM_SHUFFLE(1, 2, 1, 2));
        sum = _mm_add_ss(sum, lanes);
        lanes = _mm_shuffle_ps(lanes, lanes, _MM_SHUFFLE(1, 1, 1, 1));
        sum = _mm_add_ss(sum, lanes);
        sum = _mm_shuffle_ps(sum, sum, 0);
        __m128 length = _mm_sqrt_ps(sum);
        extern __m128 DirectX_g_XMInfinity;
        return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(DirectX_g_XMInfinity, length), length));
    }
};
struct OBJ_REFR {
    NiPoint3A Angle, Location;
    TESBoundObject* pObjectReference;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESWorldSpace* GetWorldspace();
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};
class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    unsigned char field_0000[0x3a0];
    ActorValueInfo* pWORKSHOP_PLAYER_OWNED;
};
struct PlayerCharacter {
    unsigned char field_0000[0x8b0];
    TESWorldSpace* pCachedWorldspace;
};
extern PlayerCharacter* pPlayer_2;
extern float fPotentialVassalDistance_uValue_str;
template<class T, class Manager> struct BSPointerHandleManagerInterface {
    typedef T Object;
};
template<class Interface> struct BSPointerHandleSmartPointer {
    BSPointerHandleSmartPointer(const BSPointerHandleSmartPointer&);
    typename Interface::Object* ptr;
    ~BSPointerHandleSmartPointer() {
        if (ptr)
            ptr->DecRef();
    }
};
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > WorkshopPtr;

static inline float GetWorkshopOwnership(TESObjectREFR* workshop) {
    const ActorValueInfo& value = *ActorValue::QInstance().pWORKSHOP_PLAYER_OWNED;
    return workshop->GetValue(value);
}

class lambda_ab131299b07137ee5991641e2f4c3c34 {
    const bool& requireOwned;
    const BGSKeyword* const& keyword;
public:
    bool operator()(WorkshopPtr, WorkshopPtr) const;
};

// src: PC_PDB_2019 0x140c02dc0
bool lambda_ab131299b07137ee5991641e2f4c3c34::operator()(WorkshopPtr OwnedWorkshop, WorkshopPtr CompareWorkshop) const
{
    bool sameWorld = false;
    TESWorldSpace* world = OwnedWorkshop.ptr->GetWorldspace();
    if (!world)
        world = pPlayer_2->pCachedWorldspace;
    while (CompareWorkshop.ptr && !sameWorld && world)
    {
        TESWorldSpace* other = CompareWorkshop.ptr->GetWorldspace();
        while (!sameWorld && other)
        {
            sameWorld = other == world;
            other = other->GetParentWorldSimple();
        }
        world = world->GetParentWorldSimple();
    }
    return sameWorld && CompareWorkshop.ptr && CompareWorkshop.ptr != OwnedWorkshop.ptr &&
        (!requireOwned || (CompareWorkshop.ptr->HasKeyword(keyword, nullptr) &&
         GetWorkshopOwnership(CompareWorkshop.ptr) != 0.0f)) &&
        (CompareWorkshop.ptr->data.Location - OwnedWorkshop.ptr->data.Location).Length() < fPotentialVassalDistance_uValue_str;
}

}   // namespace ns_Workshop_CaravanMenu_lambda_ab131299_operator_call

// @f4 0x140c03060  game/interface/menus/Workshop_CaravanMenu.cpp:138
namespace ns_Workshop_CaravanMenu_lambda_cee154a6_operator_call {
class TESWorldSpace {
public:
    TESWorldSpace* GetParentWorldSimple() const;
};
class ActorValueInfo;
class TESObjectCELL;
class BSHandleRefObject : public NiRefObject {
public:
    void DecRef() {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};
class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const;
};
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetValue(const ActorValueInfo&) const;
};
namespace ActorValueEvents { class ActorValueChangedEvent; }
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A operator-(const NiPoint3A& rhs) const {
        NiPoint3A delta;
        _mm_store_ps(&delta.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&rhs.x)));
        return delta;
    }
    float Length() const {
        __m128 delta = _mm_load_ps(&x);
        __m128 sum = _mm_mul_ps(delta, delta);
        __m128 lanes = _mm_shuffle_ps(sum, sum, _MM_SHUFFLE(1, 2, 1, 2));
        sum = _mm_add_ss(sum, lanes);
        lanes = _mm_shuffle_ps(lanes, lanes, _MM_SHUFFLE(1, 1, 1, 1));
        sum = _mm_add_ss(sum, lanes);
        sum = _mm_shuffle_ps(sum, sum, 0);
        __m128 length = _mm_sqrt_ps(sum);
        extern __m128 DirectX_g_XMInfinity;
        return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(DirectX_g_XMInfinity, length), length));
    }
};
struct OBJ_REFR {
    NiPoint3A Angle, Location;
    TESBoundObject* pObjectReference;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESWorldSpace* GetWorldspace();
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};
class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    unsigned char field_0000[0x3a0];
    ActorValueInfo* pWORKSHOP_PLAYER_OWNED;
};
struct PlayerCharacter {
    unsigned char field_0000[0x8b0];
    TESWorldSpace* pCachedWorldspace;
};
extern PlayerCharacter* pPlayer_2;
extern float fPotentialVassalDistance_uValue_str;
template<class T, class Manager> struct BSPointerHandleManagerInterface {
    typedef T Object;
};
template<class Interface> struct BSPointerHandleSmartPointer {
    BSPointerHandleSmartPointer(const BSPointerHandleSmartPointer&);
    typename Interface::Object* ptr;
    ~BSPointerHandleSmartPointer() {
        if (ptr)
            ptr->DecRef();
    }
};
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > WorkshopPtr;

static inline float GetWorkshopOwnership(TESObjectREFR* workshop) {
    const ActorValueInfo& value = *ActorValue::QInstance().pWORKSHOP_PLAYER_OWNED;
    return workshop->GetValue(value);
}

class lambda_cee154a69a2c89ef8887db0d52f61c00 {
    const bool& requireOwned;
    const BGSKeyword* const& keyword;
public:
    bool operator()(WorkshopPtr, WorkshopPtr) const;
};

// src: PC_PDB_2019 0x140c03060
bool lambda_cee154a69a2c89ef8887db0d52f61c00::operator()(WorkshopPtr OwnedWorkshop, WorkshopPtr CompareWorkshop) const
{
    bool sameWorld = false;
    TESWorldSpace* world = OwnedWorkshop.ptr->GetWorldspace();
    if (!world)
        world = pPlayer_2->pCachedWorldspace;
    while (CompareWorkshop.ptr && !sameWorld && world)
    {
        TESWorldSpace* other = CompareWorkshop.ptr->GetWorldspace();
        while (!sameWorld && other)
        {
            sameWorld = other == world;
            other = other->GetParentWorldSimple();
        }
        world = world->GetParentWorldSimple();
    }
    return sameWorld && CompareWorkshop.ptr && CompareWorkshop.ptr != OwnedWorkshop.ptr &&
        (!requireOwned || (CompareWorkshop.ptr->HasKeyword(keyword, nullptr) &&
         GetWorkshopOwnership(CompareWorkshop.ptr) != 0.0f)) &&
        (CompareWorkshop.ptr->data.Location - OwnedWorkshop.ptr->data.Location).Length() < fPotentialVassalDistance_uValue_str;
}
}   // namespace ns_Workshop_CaravanMenu_lambda_cee154a6_operator_call
