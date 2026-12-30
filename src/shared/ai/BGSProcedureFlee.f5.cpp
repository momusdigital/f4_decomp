// Functions of shared/ai/BGSProcedureFlee in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include <xmmintrin.h>

// @f4 0x1406d73c0  shared/ai/BGSProcedureFlee.cpp:776
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#define NIPOINT3A_SPECIAL_MEMBERS

extern "C" const __m128 DirectX_g_XMInfinity;


struct FleeProcedureState
{
    unsigned char pad_0000[0x34];
    float fAvoidanceRadius;
    unsigned char pad_0038[0x2a];
    bool bCheckActor;
}; // src: reasoned

class BSPathingAvoidNode
{
public:
    enum AVOID_NODE_TYPE
    {
        AVOID_NODE_SPHERE = 0
    };

    NiPoint3 Point1;
    NiPoint3 Point2;
    float fRadius;
    float fCost;
    AVOID_NODE_TYPE eType;

    BSPathingAvoidNode(const NiPoint3& arPoint, float afRadius, float afCost)
        : Point1(arPoint), fRadius(afRadius), fCost(afCost), eType(AVOID_NODE_SPHERE)
    {}

}; // src: PDB 1.10.155

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ReferenceHandle;
template<> class BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    unsigned int Add(const BSPathingAvoidNode& arNode);
};
typedef BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator> AvoidNodeArray;
typedef float (__fastcall *ActorStateRadiusFunction)(ActorState*);

class HandleManager {
public:
    struct HandleEntry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };

};

extern HandleManager::HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
        NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(
        const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
        NiPointer<T>& spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
    NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        typename Manager::HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = (static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!(rEntry.iHandleEntryBits & 0x4000000) ||
            (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
    NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        typename Manager::HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!(rEntry.iHandleEntryBits & 0x4000000) ||
            (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

struct ActorFleeStateView
{
    unsigned char pad_0000[0x128];
    ActorState movementState;
}; // src: reasoned

typedef bool (__fastcall *IsDeadFunction)(TESObjectREFR*, bool);

struct lambda_fd6042d759cfc159b9459f558d788a84
{
    FleeProcedureState* procedure;
    const NiPoint3A& actorLocation;
    ActorFleeStateView* actor;
    AvoidNodeArray*& avoidNodes;

    __int64 operator()(const ReferenceHandle& arHandle, bool& abShouldRemove) const;
};

// src: PC_PDB_2019 0x1406d73c0
__int64 lambda_fd6042d759cfc159b9459f558d788a84::operator()(
    const ReferenceHandle& arHandle, bool& abShouldRemove) const
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arHandle, spref);
    TESObjectREFR* object = spref;

    unsigned int formFlags;
    abShouldRemove = spref == nullptr ||
                        (formFlags = spref->iFormFlags,
                         (static_cast<unsigned char>(formFlags >> 11) & 1) != 0) ||
                        (procedure->bCheckActor &&
                         reinterpret_cast<IsDeadFunction*>(*reinterpret_cast<void***>(static_cast<TESObjectREFR*>(spref)))[0xc0](
                             static_cast<TESObjectREFR*>(spref), false));
    if (!abShouldRemove)
    {
        const float squaredRadius = procedure->fAvoidanceRadius * procedure->fAvoidanceRadius;
        const float cost = squaredRadius > 100.0f ? squaredRadius : 100.0f;
        __declspec(align(16)) NiPoint3A vectorToActor;
        _mm_store_ps(reinterpret_cast<float*>(&vectorToActor), _mm_sub_ps(object->data.Location, actorLocation));
        __m128 vectorToActorValue = static_cast<__m128>(vectorToActor);
        __m128 squaredVector = _mm_mul_ps(vectorToActorValue, vectorToActorValue);
        __m128 shuffledVector = _mm_shuffle_ps(squaredVector, squaredVector, 0x66);
        squaredVector = _mm_add_ss(squaredVector, shuffledVector);
        shuffledVector = _mm_shuffle_ps(shuffledVector, shuffledVector, 0x55);
        squaredVector = _mm_add_ss(squaredVector, shuffledVector);
        squaredVector = _mm_shuffle_ps(squaredVector, squaredVector, 0x00);
        __m128 vectorLength = _mm_sqrt_ps(squaredVector);
        vectorLength = _mm_and_ps(
            _mm_cmpneq_ps(DirectX_g_XMInfinity, vectorLength), vectorLength);

        ActorState* actorState = &actor->movementState;
        ActorStateRadiusFunction* functions =
            reinterpret_cast<ActorStateRadiusFunction*>(*reinterpret_cast<void***>(actorState));
        float distance = _mm_cvtss_f32(vectorLength);
        distance -= functions[11](actorState);
        const float radius = distance < procedure->fAvoidanceRadius ? distance : procedure->fAvoidanceRadius;
        if (radius > 0.0f)
        {
            AvoidNodeArray* arr = avoidNodes;
            arr->Add(BSPathingAvoidNode(object->data.Location, radius, cost));
        }
    }


    return 1;
}
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
