// src: PC_PDB_2019 0x141386760
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "Actor.h"
#include "NiMatrix3.h"
#include "BSPathingLocation.h"
#include "BSPointerHandle.h"
#include "BSScript_ICachedErrorMessage.h"
#include "havok_base.h"
#include <intrin.h>

extern float real_42000000;
extern float real_43800000;
extern const float fHk2BSScaleSC_BGSActorBindings;
extern const __m128 hkVector4fComparison_maskToComparison_4_BGSActorBindings;
extern const __m128 hkVector4fComparison_maskToComparison_8_BGSActorBindings;
extern const __m128 hkVector4fComparison_maskToComparison_16_BGSActorBindings;
extern void* tes_2;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern void* const NEW_REFR_DATA_vftable[];
extern void (__cdecl atexit_BSScript_Variable_QNoneValue_noneVar)();

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

struct NoInitTag {};
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(NoInitTag) {}
    ~NiPointer()
    {
        T* p = m_pObject;
        if (p)
            p->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

namespace BSScript
{
    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        virtual void unk008();
        virtual void unk010();
        virtual void unk018();
        virtual void unk020();
        virtual void unk028();
        virtual void unk030();
        virtual void unk038();
        virtual void unk040();
        virtual void unk048();
        virtual void unk050();
        virtual void unk058();
        virtual void unk060();
        virtual void unk068();
        virtual void unk070();
        virtual void unk078();
        virtual void unk080();
        virtual void unk088();
        virtual void unk090();
        virtual void unk098();
        virtual void unk0a0();
        virtual void unk0a8();
        virtual void unk0b0();
        virtual void unk0b8();
        virtual void unk0c0();
        virtual void unk0c8();
        virtual void unk0d0();
        virtual void unk0d8();
        virtual void unk0e0();
        virtual void unk0e8();
        virtual void unk0f0();
        virtual void unk0f8();
        virtual void unk100();
        virtual void unk108();
        virtual void unk110();
        virtual void unk118();
        virtual void unk120();
        virtual void unk128();
        virtual void unk130();
        virtual void unk138();
        virtual void unk140();
        virtual void unk148();
        virtual void unk150();
        virtual void unk158();
        virtual void unk160();
        virtual void unk168();
        virtual void unk170();
        virtual void unk178();
        virtual void unk180();
        virtual void unk188();
        virtual void unk190();
        virtual void unk198();
        virtual void unk1a0();
        virtual void unk1a8();
        virtual void unk1b0();
        virtual void unk1b8();
        virtual void unk1c0();
        virtual void unk1c8();
        virtual void unk1d0();
        virtual void unk1d8();
        virtual void PostError(const ICachedErrorMessage& arMsg, uint32_t auiStackID, uint32_t aeSeverity);

        void TraceStack(const char* apMsg, uint32_t auiStackID, uint32_t aeSeverity)
        {
            BSScript::Internal::CachedErrorMessageImpl<const char*> msg(apMsg);
            PostError(msg, auiStackID, aeSeverity);
        }
    };

    class TypeInfo
    {
    public:
        TypeInfo()
        {
            uType = 0;
            uiRawType = 0;
        }
        union {
            uint64_t uType;
            uint32_t uiRawType;
        };
    };

    class Variable
    {
    public:
        Variable() : VarType(), uVal(0) {}
        Variable(const Variable& arOther) : VarType(), uVal(0)
        {
            Assign(arOther);
        }
    private:
        void Assign(const Variable& arOther);
    public:

        TypeInfo VarType;
        uint64_t uVal;
    };
}

extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;

class ExtraDataList;
void ExtraDataList_SetAshPileRef(ExtraDataList* apExtraList, const ObjectRefHandle& ahRef);

class ExtraDataList
{
public:
    ~ExtraDataList();
    void SetAshPileRef(const ObjectRefHandle& ahRef) { ExtraDataList_SetAshPileRef(this, ahRef); }

    uint32_t uiRefCount;
};

struct DismemberedLimbEntry
{
    uint8_t pad00[0x28];
    uint8_t bFlag;
};

struct ExtraDismemberedLimbs
{
    uint8_t pad00[0x20];
    DismemberedLimbEntry** pEntries;
    uint8_t pad28[0x8];
    uint32_t uiCount;
};

struct hknpBody
{
    uint8_t pad00[0x48];
    const void* pShape;
};

struct __declspec(align(16)) bhkPickData
{
    bhkPickData(uint32_t aFilter, const NiPoint3& arFrom, const NiPoint3& arTo);
    ~bhkPickData()
    {
        if (pHitObject)
            pHitObject->removeReference();
    }

    uint8_t pad00[0x60];
    __m128 vHitPos;        // 0x60
    __m128 vHitNormal;     // 0x70
    uint8_t pad80[0x28];
    uint32_t uiShapeKey;   // 0xa8
    uint8_t padAC[0x14];
    hkReferencedObject* pHitObject; // 0xc0
    uint64_t ulFlags;      // 0xc8
    uint8_t padD0[0x10];   // 0xd0..0xe0
};

struct __declspec(align(16)) NEW_REFR_DATA
{
    NEW_REFR_DATA(const NiPoint3& arLoc, const NiPoint3& arDir, TESBoundObject* apObj, TESObjectCELL* apInterior, void* apWorld)
        : pVtable(NEW_REFR_DATA_vftable)
        , Location(arLoc)
        , Direction(arDir)
        , pObject(apObj)
        , pInterior(apInterior)
        , pWorld(apWorld)
        , pAddToRef(0)
        , unk40(_mm_setzero_si128())
        , vExtraZero(_mm_castps_si128(_mm_setzero_ps()))
        , pModExtra(0)
        , uiFlags(0x1000000)
        , bForcePersist(true)
        , bClearInitiallyDisabled(false)
    {}

    ~NEW_REFR_DATA()
    {
        ExtraDataList* p = pExtraList;
        if (p && _InterlockedDecrement(reinterpret_cast<long*>(&p->uiRefCount)) == 0)
        {
            p->~ExtraDataList();
            MemoryManager::Instance().Deallocate(p, false);
        }
    }

    void* const* pVtable;      // 0x00
    NiPoint3 Location;         // 0x08
    NiPoint3 Direction;        // 0x14
    TESBoundObject* pObject;   // 0x20
    TESObjectCELL* pInterior;  // 0x28
    void* pWorld;              // 0x30
    void* pAddToRef;           // 0x38
    __m128i unk40;             // 0x40
    union {
        __m128i vExtraZero;
        struct {
            ExtraDataList* pExtraList; // 0x50
            uint64_t pInstanceFilter;            // 0x58
        };
    };
    uint64_t pModExtra;            // 0x60
    uint32_t uiFlags;          // 0x68
    bool bForcePersist;        // 0x6c
    bool bClearInitiallyDisabled; // 0x6d
};

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const Actor* apActor);
};
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;

class TESDataHandler
{
public:
    ObjectRefHandle CreateReferenceAtLocation(NEW_REFR_DATA& arData);
};
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

__declspec(noalias) bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle& arHandle, NiPointer<Actor>& arspOut);
__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle& arHandle, NiPointer<TESObjectREFR>& arspOut);
static __forceinline void ResolveRef(const ObjectRefHandle& arHandle, NiPointer<TESObjectREFR>& arspOut) { arspOut.m_pObject = 0; BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(arHandle, arspOut); }
ObjectRefHandle* BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(ObjectRefHandle* apOut, TESObjectREFR* apRef);
ExtraDismemberedLimbs* ExtraDataList_GetDismembermentExtra(const ExtraDataList* apExtraList);
void bhkPickData_ctor_NiPoint3(bhkPickData* apPickData, uint32_t aFilter, const NiPoint3& arFrom, const NiPoint3& arTo);
void* TES_Pick(void* apTES, bhkPickData& arPickData);
bool bhkPickData_HasHit(const bhkPickData* apPickData);
const hknpBody* bhkPickData_GetBody(const bhkPickData* apPickData);
uint32_t bhkUtilFunctions_GetMaterialForShape(const void* apShape, uint32_t auiShapeKey);
bool bhkUtilFunctions_GetMaterialIsStairs(uint32_t auiMaterial);
bool BSPathing_GetNavmeshNormalForLocation(void* apPathing, BSPathingLocation& arLoc, NiPoint3& arNormal);
void BSPathingLocation_dtor(BSPathingLocation* apLoc);
void BSUtilities_GetRotationZToVectorTranspose(const NiPoint3A& arNormal, NiMatrix3& arMatrix);
void* TESObjectREFR_GetWorldSpace(TESObjectREFR* apRef);
void TESObjectREFR_SetDroppedRef(TESObjectREFR* apRef, bool abDropped);
void TESObjectREFR_SetRefPersists(TESObjectREFR* apRef, bool abPersists);
void TESForm_SetInGameFormFlags(TESForm* apForm, uint16_t ausFlags, bool abSet);
ObjectRefHandle* TESObjectREFR_GetHandle(TESObjectREFR* apRef, ObjectRefHandle* apOut);
void GameScript_LogFormError_TESForm(const TESForm* apForm, const char* apMsg, BSScript::IVirtualMachine* apVM, uint32_t auiStackID, uint32_t aeSeverity);
void atexit_atonexit(void (__cdecl *apFunc)());

inline bhkPickData::bhkPickData(uint32_t aFilter, const NiPoint3& arFrom, const NiPoint3& arTo)
{
    bhkPickData_ctor_NiPoint3(this, aFilter, arFrom, arTo);
}

static __forceinline float ExtractScaledLane(const __m128& v, const __m128& mask)
{
    __m128 t = _mm_and_ps(_mm_load_ps(reinterpret_cast<const float*>(&mask)), v);
    __m128 u = _mm_or_ps(t, _mm_shuffle_ps(t, t, 0x4e));
    __m128 r = _mm_or_ps(u, _mm_shuffle_ps(u, u, 0xb1));
    return _mm_cvtss_f32(r) * fHk2BSScaleSC_BGSActorBindings;
}

namespace GameScript {
namespace {

class AttachAshPileFunctor
{
public:
    virtual ~AttachAshPileFunctor();
    virtual BSScript::Variable operator()();

    uint32_t uiRefCount;        // 0x08
    uint32_t uiStackID;         // 0x0c
    ActorHandle hTargetActor;   // 0x10
    TESBoundObject* pAshPile;   // 0x18
    BSScript::IVirtualMachine* pVM; // 0x20
};

BSScript::Variable AttachAshPileFunctor::operator()()
{
    NiPointer<Actor> ptargetActor;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(hTargetActor, ptargetActor);

    if (!ptargetActor)
    {
        pVM->TraceStack("Cannot turn a None actor into an ash pile", uiStackID, 2);
    }
    else if (!pAshPile)
    {
        GameScript_LogFormError_TESForm(ptargetActor, "Cannot replace the actor with a None ash pile", pVM, uiStackID, 2);
    }
    else
    {
        bool bHasDismembered = false;
        ExtraDismemberedLimbs* pLimbs = ExtraDataList_GetDismembermentExtra(ptargetActor->spExtraList.pPtr);
        if (pLimbs)
        {
            uint32_t uiCount = pLimbs->uiCount;
            for (uint32_t i = 0; i < uiCount && !bHasDismembered; ++i)
            {
                DismemberedLimbEntry* pEntry = pLimbs->pEntries[i];
                bHasDismembered = (pEntry && pEntry->bFlag != 0);
            }
        }

        if (!bHasDismembered)
        {
            float fRotZ = ptargetActor->data.Angle.z;
            NiPoint3 kloc(ptargetActor->data.Location.x, ptargetActor->data.Location.y, ptargetActor->data.Location.z);
            NiPoint3 kfrom(kloc);
            kfrom.z += real_42000000;
            NiPoint3 krotation(0.0f, 0.0f, fRotZ);
            NiPoint3 kto(kloc);
            kto.z -= real_43800000;

            bool bHit = false;
            bhkPickData kpickData(0x60000, kfrom, kto);
            kpickData.ulFlags = 0x802280a;
            TES_Pick(tes_2, kpickData);

            if (bhkPickData_HasHit(&kpickData))
            {
                const hknpBody* pBody = bhkPickData_GetBody(&kpickData);
                uint32_t uiMat = bhkUtilFunctions_GetMaterialForShape(pBody->pShape, kpickData.uiShapeKey);
                NiPoint3 khitNormal;
                if (bhkUtilFunctions_GetMaterialIsStairs(uiMat))
                {
                    BSPathingLocation loc = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(ptargetActor);
                    BSPathing_GetNavmeshNormalForLocation(BSTSingletonSDMBase_pinstanceS_Pathing, loc, khitNormal);
                    BSPathingLocation_dtor(&loc);
                }
                else
                {
                    khitNormal.x = ExtractScaledLane(kpickData.vHitNormal, hkVector4fComparison_maskToComparison_4_BGSActorBindings);
                    khitNormal.y = ExtractScaledLane(kpickData.vHitNormal, hkVector4fComparison_maskToComparison_8_BGSActorBindings);
                    khitNormal.z = ExtractScaledLane(kpickData.vHitNormal, hkVector4fComparison_maskToComparison_16_BGSActorBindings);
                }

                NiMatrix3 krotMatrix;
                __declspec(align(16)) NiPoint3A kNormalA(khitNormal);
                BSUtilities_GetRotationZToVectorTranspose(kNormalA, krotMatrix);
                krotMatrix.ToEulerAnglesXYZ(krotation.x, krotation.y, krotation.z);

                kloc.x = ExtractScaledLane(kpickData.vHitPos, hkVector4fComparison_maskToComparison_4_BGSActorBindings);
                kloc.y = ExtractScaledLane(kpickData.vHitPos, hkVector4fComparison_maskToComparison_8_BGSActorBindings);
                kloc.z = ExtractScaledLane(kpickData.vHitPos, hkVector4fComparison_maskToComparison_16_BGSActorBindings);
                bHit = true;
            }

            {
                TESObjectCELL* pCell = ptargetActor->pParentCell;
                void* pWorld = TESObjectREFR_GetWorldSpace(ptargetActor);

                NEW_REFR_DATA refData(kloc, krotation, pAshPile, pCell, pWorld);

                NiPointer<TESObjectREFR> spashpile((NoInitTag()));
                ResolveRef(BSTSingletonSDMBase_pinstanceS_TESDataHandler->CreateReferenceAtLocation(refData), spashpile);

                TESObjectREFR_SetDroppedRef(spashpile, !bHit);
                spashpile->iFormFlags |= 0x8000000;
                TESObjectREFR_SetRefPersists(spashpile, true);
                TESForm_SetInGameFormFlags(spashpile, 0x40, true);

                ExtraDataList* pAshExtra = spashpile->spExtraList.pPtr;
                ObjectRefHandle hTargetHandle;
                pAshExtra->SetAshPileRef(*TESObjectREFR_GetHandle(ptargetActor, &hTargetHandle));

                ObjectRefHandle hAshHandle;
                if ((spashpile->m_uiRefCount & 0x3ff) == 0)
                    hAshHandle.iBits = BSUntypedPointerHandle_21_5_hNull;
                else
                    BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&hAshHandle, spashpile);
                ptargetActor->spExtraList.pPtr->SetAshPileRef(hAshHandle);

                spashpile->AddChange(0x80000000);
                ptargetActor->AddChange(0x80000000);
            }
        }
    }

    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.VarType.uType = 0;
        BSScript_Variable_QNoneValue_noneVar.VarType.uiRawType = 0;
        BSScript_Variable_QNoneValue_noneVar.uVal = 0;
        atexit_atonexit(&atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

} // namespace
} // namespace GameScript
