// Functions of shared/ai/BGSProcedureStayAway in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "Setting.h"
#include <intrin.h>
#include "shared/IProcedureTreeExecState.h"
#include "shared/HandleManager.h"

// @f4 0x140027bb0  shared/ai/BGSProcedureStayAway.cpp:221

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (the number of references, held in the low 10 bits of the count)
    uint32_t QRefCount() const { return m_uiRefCount & 0x3ff; }

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; its further bases and members are not needed here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: PC_PDB_2019 0x14040f6f0
    float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool abIgnoreBounds, bool abIgnorePortals,
        bool abUseCenter) const;
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0; its own members are not needed here)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140d95a50
    void InitiateNewFlee(TESObjectREFR* apFleeFrom, float afFleeDistance, float afDestinationRadius,
        float afAvoidNodeRadius, bool abQuiet, bool abFaceTarget);
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: reasoned name (owns the reference a handle lookup returned and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000a8a0
    // Makes a handle for the object, registering it with the handle manager when it has none yet.
    static BSPointerHandle<T> CreateHandle(T* apObject);
    // src: PC_PDB_2019 0x14000ac90
    // Looks the object up by handle. The pointer comes back holding one reference.
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: reasoned name (the null handle)
extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;

// src: reasoned name (the handle of a reference; a reference nobody holds yet gets the null handle)
inline BSPointerHandle<TESObjectREFR> GetRefHandle(TESObjectREFR* apRef)
{
    if (apRef && apRef->QRefCount() == 0)
        return BSUntypedPointerHandle_21_5_hNull;
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef);
}

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// src: PC_PDB_2019 (BGSProcessParams; only its first member, the actor that runs the procedure, is needed here)
class BGSProcessParams
{
public:
    Actor* rProcessingActor;        // 00
};

// src: PC_PDB_2019 (BGSProcessContext; 0x18 bytes)
class BGSProcessContext
{
public:
    BGSProcessParams& rParams;              // 00
    IProcedureTreeExecState& rExecState;    // 08
    bool bNodeDone;                         // 10
    bool bNodeSucceeded;                    // 11
    bool bSuccessCompletesPackage;          // 12
};

// src: PC_PDB_2019 (BGSProcedureStayAwayExecState; 0x40 bytes, its IProcedureTreeExecState base at 0)
class BSPathingRequest;
class BGSProcedureStayAwayExecState : public IProcedureTreeExecState
{
public:
    void ProcessHigh(BGSProcessContext& arContext);

protected:
    // src: PC_PDB_2019 0x140028070
    BSPointerHandle<TESObjectREFR> GetClosestAvoidedRef(BSPointerHandle<TESObjectREFR> ahActor);

public:
    BSPathingRequest* spRequest;                // 08  BSTSmartPointer<BSPathingRequest>
    float fStayAwayDist;            // 10
    float fDestinationRadius;       // 14
    float fAvoidNodeRadius;         // 18
    BSTArray<BSPointerHandle<TESObjectREFR> > AvoidRefsA;  // 20
    bool bQuiet;                    // 38
    bool bFaceTarget;               // 39
};

// src: PC_PDB_2019 0x14371c030 (extra distance the actor keeps beyond the stay-away distance)
extern SettingT<GameSettingCollection> fAIStayAwayHysteresis;

// src: PC_PDB_2019 0x140027bb0
void BGSProcedureStayAwayExecState::ProcessHigh(BGSProcessContext& arContext)
{
    Actor* pActor = arContext.rParams.rProcessingActor;

    // Find the avoided reference closest to the actor.
    // Q14: the lookup goes through LookupRefByHandle and a second holder that owns the reference. A holder whose
    // constructor takes the handle, or one owning holder handed straight to GetSmartPointer, keeps this and the
    // actor in other registers and saves rbx on the stack instead of pushing it.
    BSScopedHandleRef<TESObjectREFR> pavoidRef(LookupRefByHandle(GetClosestAvoidedRef(GetRefHandle(pActor))));

    // Closer than the stay-away distance: flee until the actor is a little beyond it.
    if (pActor->GetDistanceSqFromReference(pavoidRef, false, false, true) < fStayAwayDist * fStayAwayDist)
        pActor->InitiateNewFlee(pavoidRef, fStayAwayDist + fAIStayAwayHysteresis.uValue.f, fDestinationRadius,
            fAvoidNodeRadius, bQuiet, bFaceTarget);
}
