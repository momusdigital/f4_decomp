#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

#include "f4_common.h"
#include "BSSimpleList.h"
#include "ActorPackage.h"
#include "TESForm.h"
#include "Actor.h"
#include "AITimer.h"
#include <intrin.h>
#include <math.h>
#include "shared/HandleManager.h"

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

__declspec(align(16)) struct AlignedPoint3A : public NiPoint3A
{
    AlignedPoint3A() {}
    AlignedPoint3A(const NiPoint3& pt)
    {
        x = pt.x;
        y = pt.y;
        z = pt.z;
    }
    AlignedPoint3A(const __m128& v)
    {
        _mm_store_ps(&x, v);
    }
    operator __m128() const { return _mm_load_ps(&x); }
};

static __forceinline AlignedPoint3A SubPoint3A(const NiPoint3A& a, const NiPoint3A& b)
{
    return AlignedPoint3A(_mm_sub_ps(_mm_load_ps(&a.x), _mm_load_ps(&b.x)));
}

static __forceinline NiPoint3 ToNiPoint3(const AlignedPoint3A& a)
{
    __m128 v = _mm_load_ps(&a.x);
    return NiPoint3(_mm_cvtss_f32(v), _mm_cvtss_f32(_mm_shuffle_ps(v, v, 0x55)), _mm_cvtss_f32(_mm_shuffle_ps(v, v, 0xaa)));
}

static __forceinline float VecLen(const NiPoint3& v) { float r = v.y * v.y; r += v.x * v.x; r += v.z * v.z; return sqrtf(r); }

template <class T>
class NiPointer
{
public:
    NiPointer() {}
    ~NiPointer()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut);
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandleManager;

static __forceinline bool ResolveHandle(ObjectRefHandle& arHandle, NiPointer<TESObjectREFR>& arOut)
{
    arOut.pObject = 0;
    return RefHandleManager::GetSmartPointer(arHandle, arOut);
}

class TBO_InstanceData
{
public:
    virtual void DeleteThis(unsigned int auiFlags);
    long iRefCount;
};

template <class T>
class RefPtr
{
public:
    ~RefPtr()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->iRefCount) == 0)
            p->DeleteThis(1);
    }
    T* pPtr;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    TESForm* pObject;
    RefPtr<TBO_InstanceData> spInstanceData;
};

class PackageLocation
{
public:
    TESObjectREFR* GetLocReference() const;
};

class PackageTarget
{
public:
    int GetTargValue() const;
};

class TESWorldSpace;

class TESBoundObject : public TESForm
{
};

class TESPackage : public TESForm
{
public:
    virtual ~TESPackage();
    bool GetIsCreated();
    TESWorldSpace* GetLocationWorld(Actor* apActor);
    TESObjectCELL* GetLocationCell(Actor* apActor);
    const NiPoint3 GetLocationCoord(Actor* apActor);
    int GetInitialTargetCount();
    bool IsInterruptPackage();

    unsigned char pad_020[4];
    unsigned char eType;            // 0x24
    unsigned char pad_025[0x13];
    PackageLocation* pPackLoc;      // 0x38
    PackageTarget* pPackTarg;       // 0x40
};

struct TESObjectCELL_Fields
{
    unsigned char pad_000[0x40];
    unsigned short sCellFlags; // 0x40
};

extern float fAIEscortWaitDistanceExterior_uValue_str;
extern float fAIEscortWaitDistanceInterior_uValue_str;
extern TESForm* pXMarker;
extern Actor* pPlayer_2;

bool TESObjectREFR_HasObjectId(const TESObjectREFR* apRef, unsigned int auiFormID, bool abA);
void* TESObjectREFR_HasContainer(TESObjectREFR* apRef);
void Actor_PutItemInReference(Actor* apActor, TESBoundObject* apObj, TESObjectREFR* apTarget, int aiCount, unsigned int auiID);
TESBoundObject* Actor_GetObjectBeingEscorted(Actor* apActor, unsigned int* apuiID);
TESPackage* Actor_GetCurrentPackage(const Actor* apActor);
bool Actor_IsPathingComplete(Actor* apActor);

class MiddleLowProcessData;
class MiddleHighProcessData;
class HighProcessData;
class AIProcess
{
public:
    TESPackage* GetPackageThatIsRunning();
    bool SetTargetForPackage(Actor* apActor);
    void AddToProcedureIndexRunning(Actor* apActor, int aiAmount);
    void SetProcedureIndexRunning(int aiIndex);
    void ClearCurrentPackage(Actor& arActor);
    bool CheckforNewPackage(Actor* apActor, bool abA);

private:
    bool SetupPathFinding(Actor* apActor, const NiPoint3& arLoc, TESObjectCELL* apCell, TESWorldSpace* apWorld);
    void ProcessEscort_MiddleHigh(Actor* apActor);

public:
    MiddleLowProcessData* pMiddleLow;                   // 0x0
    MiddleHighProcessData* pMiddleHigh;                  // 0x8
    HighProcessData* pHigh;                        // 0x10
    ActorPackage CurrentPackage;        // 0x18
    unsigned char pad_048[0x74];
    ObjectRefHandle hTarget;            // 0xbc
    ObjectRefHandle hGenericLocation;   // 0xc0
};

static inline Actor* AsActor(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
}

static inline bool IsActorAtLocation(TESPackage* apPkg, Actor* apActor, bool abA, float afB, bool abC)
{
    typedef bool (__fastcall *Fn)(TESPackage*, Actor*, bool, float, bool);
    return (*reinterpret_cast<Fn**>(apPkg))[0x250 / 8](apPkg, apActor, abA, afB, abC);
}


struct HandleRet {
    HandleRet() : iBits(0) {}
    unsigned int iBits;
};
class ActorDropVtbl {
public:
    virtual void _pad0();
    virtual void _pad1();
    virtual void _pad2();
    virtual void _pad3();
    virtual void _pad4();
    virtual void _pad5();
    virtual void _pad6();
    virtual void _pad7();
    virtual void _pad8();
    virtual void _pad9();
    virtual void _pad10();
    virtual void _pad11();
    virtual void _pad12();
    virtual void _pad13();
    virtual void _pad14();
    virtual void _pad15();
    virtual void _pad16();
    virtual void _pad17();
    virtual void _pad18();
    virtual void _pad19();
    virtual void _pad20();
    virtual void _pad21();
    virtual void _pad22();
    virtual void _pad23();
    virtual void _pad24();
    virtual void _pad25();
    virtual void _pad26();
    virtual void _pad27();
    virtual void _pad28();
    virtual void _pad29();
    virtual void _pad30();
    virtual void _pad31();
    virtual void _pad32();
    virtual void _pad33();
    virtual void _pad34();
    virtual void _pad35();
    virtual void _pad36();
    virtual void _pad37();
    virtual void _pad38();
    virtual void _pad39();
    virtual void _pad40();
    virtual void _pad41();
    virtual void _pad42();
    virtual void _pad43();
    virtual void _pad44();
    virtual void _pad45();
    virtual void _pad46();
    virtual void _pad47();
    virtual void _pad48();
    virtual void _pad49();
    virtual void _pad50();
    virtual void _pad51();
    virtual void _pad52();
    virtual void _pad53();
    virtual void _pad54();
    virtual void _pad55();
    virtual void _pad56();
    virtual void _pad57();
    virtual void _pad58();
    virtual void _pad59();
    virtual void _pad60();
    virtual void _pad61();
    virtual void _pad62();
    virtual void _pad63();
    virtual void _pad64();
    virtual void _pad65();
    virtual void _pad66();
    virtual void _pad67();
    virtual void _pad68();
    virtual void _pad69();
    virtual void _pad70();
    virtual void _pad71();
    virtual void _pad72();
    virtual void _pad73();
    virtual void _pad74();
    virtual void _pad75();
    virtual void _pad76();
    virtual void _pad77();
    virtual void _pad78();
    virtual void _pad79();
    virtual void _pad80();
    virtual void _pad81();
    virtual void _pad82();
    virtual void _pad83();
    virtual void _pad84();
    virtual void _pad85();
    virtual void _pad86();
    virtual void _pad87();
    virtual void _pad88();
    virtual void _pad89();
    virtual void _pad90();
    virtual void _pad91();
    virtual void _pad92();
    virtual void _pad93();
    virtual void _pad94();
    virtual void _pad95();
    virtual void _pad96();
    virtual void _pad97();
    virtual void _pad98();
    virtual void _pad99();
    virtual void _pad100();
    virtual void _pad101();
    virtual void _pad102();
    virtual void _pad103();
    virtual void _pad104();
    virtual void _pad105();
    virtual void _pad106();
    virtual void _pad107();
    virtual void _pad108();
    virtual void _pad109();
    virtual void _pad110();
    virtual void _pad111();
    virtual void _pad112();
    virtual void _pad113();
    virtual void _pad114();
    virtual void _pad115();
    virtual void _pad116();
    virtual void _pad117();
    virtual void _pad118();
    virtual void _pad119();
    virtual void _pad120();
    virtual void _pad121();
    virtual void _pad122();
    virtual void _pad123();
    virtual void _pad124();
    virtual void _pad125();
    virtual void _pad126();
    virtual void _pad127();
    virtual void _pad128();
    virtual void _pad129();
    virtual void _pad130();
    virtual void _pad131();
    virtual void _pad132();
    virtual void _pad133();
    virtual void _pad134();
    virtual void _pad135();
    virtual void _pad136();
    virtual void _pad137();
    virtual void _pad138();
    virtual void _pad139();
    virtual void _pad140();
    virtual void _pad141();
    virtual void _pad142();
    virtual void _pad143();
    virtual void _pad144();
    virtual void _pad145();
    virtual void _pad146();
    virtual void _pad147();
    virtual void _pad148();
    virtual void _pad149();
    virtual void _pad150();
    virtual void _pad151();
    virtual void _pad152();
    virtual void _pad153();
    virtual void _pad154();
    virtual void _pad155();
    virtual void _pad156();
    virtual void _pad157();
    virtual void _pad158();
    virtual void _pad159();
    virtual void _pad160();
    virtual void _pad161();
    virtual void _pad162();
    virtual void _pad163();
    virtual void _pad164();
    virtual void _pad165();
    virtual void _pad166();
    virtual void _pad167();
    virtual void _pad168();
    virtual void _pad169();
    virtual void _pad170();
    virtual void _pad171();
    virtual void _pad172();
    virtual void _pad173();
    virtual void _pad174();
    virtual void _pad175();
    virtual void _pad176();
    virtual void _pad177();
    virtual void _pad178();
    virtual void _pad179();
    virtual void _pad180();
    virtual void _pad181();
    virtual void _pad182();
    virtual void _pad183();
    virtual void _pad184();
    virtual void _pad185();
    virtual void _pad186();
    virtual void _pad187();
    virtual void _pad188();
    virtual void _pad189();
    virtual void _pad190();
    virtual void _pad191();
    virtual void _pad192();
    virtual void _pad193();
    virtual void _pad194();
    virtual void _pad195();
    virtual void _pad196();
    virtual void _pad197();
    virtual void _pad198();
    virtual void _pad199();
    virtual void _pad200();
    virtual void _pad201();
    virtual void _pad202();
    virtual void _pad203();
    virtual void _pad204();
    virtual void _pad205();
    virtual void _pad206();
    virtual void _pad207();
    virtual void _pad208();
    virtual void _pad209();
    virtual void _pad210();
    virtual void _pad211();
    virtual void _pad212();
    virtual void _pad213();
    virtual void _pad214();
    virtual void _pad215();
    virtual void _pad216();
    virtual void _pad217();
    virtual void _pad218();
    virtual void _pad219();
    virtual void _pad220();
    virtual void _pad221();
    virtual void _pad222();
    virtual void _pad223();
    virtual void _pad224();
    virtual void _pad225();
    virtual void _pad226();
    virtual void _pad227();
    virtual void _pad228();
    virtual void _pad229();
    virtual void _pad230();
    virtual void _pad231();
    virtual void _pad232();
    virtual void _pad233();
    virtual void _pad234();
    virtual HandleRet DropObject(const BGSObjectInstance& arObj, void* apExtra, int aiCount, const NiPoint3* apLoc, const NiPoint3* apRot);
};


// src: PC_PDB_2019 0x140e81880
void AIProcess::ProcessEscort_MiddleHigh(Actor* apActor)
{
    TESPackage* pPackage = GetPackageThatIsRunning();
    NiPointer<TESObjectREFR> sptarget;
    ResolveHandle(hTarget, sptarget);
    if (!sptarget) {
        SetTargetForPackage(apActor);
        RefHandleManager::GetSmartPointer(hTarget, sptarget);
    }

    unsigned int id = 0;
    TESBoundObject* pItem = Actor_GetObjectBeingEscorted(apActor, &id);
    if (!pItem) {
        if (!sptarget || (!AsActor(sptarget) && !TESObjectREFR_HasObjectId(apActor, sptarget->iFormID, false))) {
            AddToProcedureIndexRunning(apActor, 1);
            Actor_IsPathingComplete(apActor);
            return;
        }
    }

    Actor* pTargetActor = 0;
    if (sptarget) {
        pTargetActor = AsActor(sptarget);
        if (pTargetActor && pTargetActor != apActor) {
            TESPackage* pTargetPkg = pTargetActor->pCurrentProcess->CurrentPackage.pPackage;
            if (pTargetActor != pPlayer_2 && (!pTargetPkg || (pTargetPkg->eType != 1 && !pTargetPkg->GetIsCreated()))) {
                SetProcedureIndexRunning(0);
                return;
            }
        }
    }

    Actor* pCompanion = 0;
    NiPoint3 kDiff = (NiPoint3)(SubPoint3A(apActor->data.Location, apActor->data.Location));
    float fWaitDist = 0.0f;
    if (pTargetActor) {
        pCompanion = pTargetActor;
        kDiff = (NiPoint3)(SubPoint3A(apActor->data.Location, pTargetActor->data.Location));
        int iDist = pPackage->pPackTarg->GetTargValue();
        if (iDist <= 0)
            iDist = 200;
        if (pTargetActor == pPlayer_2)
            fWaitDist = static_cast<float>(iDist);
        else if (reinterpret_cast<TESObjectCELL_Fields*>(apActor->pParentCell)->sCellFlags & 1)
            fWaitDist = fAIEscortWaitDistanceInterior_uValue_str;
        else
            fWaitDist = static_cast<float>(iDist) * fAIEscortWaitDistanceExterior_uValue_str;
    }

    if (pPackage->pPackLoc && IsActorAtLocation(pPackage, apActor, false, -1.0f, false)) {
        if (!pTargetActor) {
            if (pItem) {
                TESObjectREFR* pDest = pPackage->pPackLoc->GetLocReference();
                NiPointer<TESObjectREFR> spgeneric;
                ResolveHandle(hGenericLocation, spgeneric);
                if ((pDest || (pDest = spgeneric)) && TESObjectREFR_HasContainer(pDest)) {
                    Actor_PutItemInReference(apActor, pItem, pDest, pPackage->GetInitialTargetCount(), id);
                } else {
                    const NiPoint3* pDropPos = 0;
                    if (pPackage->pPackLoc) {
                        TESObjectREFR* pMarker = pPackage->pPackLoc->GetLocReference();
                        if (!pMarker)
                            pMarker = spgeneric;
                        if (pMarker) {
                            TESForm* pBase = pMarker->data.pObjectReference;
                            if (pBase == pXMarker || pBase->IsHeadingMarker())
                                pDropPos = &pMarker->data.Location;
                        }
                    }
                    BGSObjectInstance kObj(pItem, 0);
                    reinterpret_cast<ActorDropVtbl*>(apActor)->DropObject(kObj, 0, pPackage->GetInitialTargetCount(), pDropPos, 0);
                }
            }
            AddToProcedureIndexRunning(apActor, 1);
        } else {
            if (!(VecLen(kDiff) > fWaitDist)) {
                AddToProcedureIndexRunning(apActor, 1);
                if (pTargetActor->pCurrentProcess->GetPackageThatIsRunning()) {
                    pTargetActor->pCurrentProcess->AddToProcedureIndexRunning(apActor, 1);
                    if (pTargetActor->pCurrentProcess->GetPackageThatIsRunning()->GetIsCreated()) {
                        TESPackage* pDel = pTargetActor->pCurrentProcess->GetPackageThatIsRunning();
                        delete pDel;
                        pTargetActor->pCurrentProcess->ClearCurrentPackage(*apActor);
                        CheckforNewPackage(apActor, false);
                        return;
                    }
                }
            }
        }
        Actor_IsPathingComplete(apActor);
    } else {
        if (pTargetActor) {
            AlignedPoint3A kActorDelta = SubPoint3A(apActor->data.Location, AlignedPoint3A(pPackage->GetLocationCoord(apActor)));
            AlignedPoint3A kCompDelta = SubPoint3A(pCompanion->data.Location, AlignedPoint3A(pPackage->GetLocationCoord(apActor)));
            if ((VecLen(kDiff) > fWaitDist && !(VecLen(kActorDelta) > VecLen(kCompDelta))) ||
                (pCompanion != pPlayer_2 && Actor_GetCurrentPackage(pCompanion) && Actor_GetCurrentPackage(pCompanion)->IsInterruptPackage())) {
                if (!Actor_IsPathingComplete(apActor)) {
                    AddToProcedureIndexRunning(apActor, -1);
                    return;
                }
            }
        }

        if (Actor_IsPathingComplete(apActor) && (!pTargetActor || !(VecLen(kDiff) > fWaitDist))) {
            SetupPathFinding(apActor, pPackage->GetLocationCoord(apActor), pPackage->GetLocationCell(apActor), pPackage->GetLocationWorld(apActor));
        }
    }
}
