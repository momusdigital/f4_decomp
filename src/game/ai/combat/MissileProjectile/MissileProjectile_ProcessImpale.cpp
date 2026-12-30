#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <DirectXMath.h>
#include "NiRefObject.h"
#include "NiPointer.h"
#include "NiPoint3.h"
#include "NiPoint4.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSExtraData.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "AIProcess.h"
#include "shared/HandleManager.h"
#include "shared/BSTArrayIteratorBase.h"

class NiNode;
class NiTimeController;
class NiExtraDataContainer;
class NiCamera;
class ExtraDataList;
class ProcessLists;
class TaskQueueInterface;
class hknpBSWorld;
struct bhkIAddToWorld;
class bhkNPCollisionObject;

enum LIMB_ENUM
{
    LIMB_NONE = -1
};

enum ImpactResult
{
    IMPACT_RESULT_NONE,
    IMPACT_RESULT_DESTROY,
    IMPACT_RESULT_BOUNCE,
    IMPACT_RESULT_IMPALE,
    IMPACT_RESULT_STICK
};

struct hknpMotionPropertiesId { enum Preset { PRESET_KEYFRAMED = 2 }; };

// src: PC_PDB_2019 class NiMatrix3 (NiPoint4 m_pEntry[3]); stand-in with the engine's inline DirectXMath bodies
class NiMatrix3
{
public:
    NiMatrix3() {}

    NiMatrix3 Transpose() const
    {
        __m128 r0 = _mm_load_ps(m_pEntry[0].m_pt);
        __m128 r1 = _mm_load_ps(m_pEntry[1].m_pt);
        __m128 r2 = _mm_load_ps(m_pEntry[2].m_pt);
        __m128 vTemp1 = _mm_shuffle_ps(r0, r1, _MM_SHUFFLE(1, 0, 1, 0));
        __m128 vTemp3 = _mm_shuffle_ps(r0, r1, _MM_SHUFFLE(3, 2, 3, 2));
        __m128 vTemp2 = _mm_shuffle_ps(r2, DirectX::g_XMIdentityR3, _MM_SHUFFLE(1, 0, 1, 0));
        __m128 vTemp4 = _mm_shuffle_ps(r2, DirectX::g_XMIdentityR3, _MM_SHUFFLE(3, 2, 3, 2));
        NiMatrix3 kResult;
        _mm_store_ps(kResult.m_pEntry[0].m_pt, _mm_shuffle_ps(vTemp1, vTemp2, _MM_SHUFFLE(2, 0, 2, 0)));
        _mm_store_ps(kResult.m_pEntry[1].m_pt, _mm_shuffle_ps(vTemp1, vTemp2, _MM_SHUFFLE(3, 1, 3, 1)));
        _mm_store_ps(kResult.m_pEntry[2].m_pt, _mm_shuffle_ps(vTemp3, vTemp4, _MM_SHUFFLE(2, 0, 2, 0)));
        return kResult;
    }
    NiMatrix3 operator*(const NiMatrix3& mat) const
    {
        NiMatrix3 kResult;
        __m128 kRow0 = _mm_load_ps(m_pEntry[0].m_pt);
        __m128 kRow1 = _mm_load_ps(m_pEntry[1].m_pt);
        __m128 kRow2 = _mm_load_ps(m_pEntry[2].m_pt);
        __m128 kMat0 = _mm_load_ps(mat.m_pEntry[0].m_pt);
        __m128 kMat1 = _mm_load_ps(mat.m_pEntry[1].m_pt);
        _mm_store_ps(kResult.m_pEntry[0].m_pt, _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(kMat0, kMat0, 0x55), kRow1), _mm_mul_ps(_mm_shuffle_ps(kMat0, kMat0, 0), kRow0)), _mm_mul_ps(_mm_shuffle_ps(kMat0, kMat0, 0xaa), kRow2)));
        _mm_store_ps(kResult.m_pEntry[1].m_pt, _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(kMat1, kMat1, 0x55), kRow1), _mm_mul_ps(_mm_shuffle_ps(kMat1, kMat1, 0), kRow0)), _mm_mul_ps(_mm_shuffle_ps(kMat1, kMat1, 0xaa), kRow2)));
        __m128 kMat2 = _mm_load_ps(mat.m_pEntry[2].m_pt);
        _mm_store_ps(kResult.m_pEntry[2].m_pt, _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(kMat2, kMat2, 0x55), kRow1), _mm_mul_ps(_mm_shuffle_ps(kMat2, kMat2, 0), kRow0)), _mm_mul_ps(_mm_shuffle_ps(kMat2, kMat2, 0xaa), kRow2)));
        return kResult;
    }
    NiPoint3 operator*(const NiPoint3& pt) const
    {
        NiPoint3 kResult;
        kResult.x = m_pEntry[0].v.x * pt.x + m_pEntry[1].v.x * pt.y + m_pEntry[2].v.x * pt.z;
        kResult.y = m_pEntry[0].v.y * pt.x + m_pEntry[1].v.y * pt.y + m_pEntry[2].v.y * pt.z;
        kResult.z = m_pEntry[0].v.z * pt.x + m_pEntry[1].v.z * pt.y + m_pEntry[2].v.z * pt.z;
        return kResult;
    }

    NiPoint4 m_pEntry[3];
};

// src: PC_PDB_2019 class NiTransform (size 0x40)
class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PC_PDB_2019 class NiUpdateData (size 0x20)
struct NiUpdateData
{
    NiUpdateData() : fTime(0.0f), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}

    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class NiObject : public NiRefObject
{
public:
    virtual void VSlot002(); virtual void VSlot003();
    virtual NiNode* IsNode();
    virtual void VSlot005(); virtual void VSlot006(); virtual void VSlot007(); virtual void VSlot008(); virtual void VSlot009();
    virtual void VSlot010(); virtual void VSlot011(); virtual void VSlot012(); virtual void VSlot013(); virtual void VSlot014();
    virtual void VSlot015(); virtual void VSlot016(); virtual void VSlot017(); virtual void VSlot018(); virtual void VSlot019();
    virtual void VSlot020(); virtual void VSlot021(); virtual void VSlot022(); virtual void VSlot023(); virtual void VSlot024();
    virtual void VSlot025(); virtual void VSlot026(); virtual void VSlot027(); virtual void VSlot028(); virtual void VSlot029();
    virtual void VSlot030(); virtual void VSlot031(); virtual void VSlot032(); virtual void VSlot033(); virtual void VSlot034();
    virtual void VSlot035(); virtual void VSlot036(); virtual void VSlot037(); virtual void VSlot038(); virtual void VSlot039();
    virtual void VSlot040(); virtual void VSlot041(); virtual void VSlot042(); virtual void VSlot043(); virtual void VSlot044();
    virtual void VSlot045(bool abValue);
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

class NiAVObject : public NiObjectNET
{
public:
    void SetLocalRotate(const NiMatrix3& kRot) { m_kLocal.m_Rotate = kRot; }

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

class NiNode : public NiAVObject
{
};

void NiObjectNET_SetName(NiObjectNET* apObject, const BSFixedString& arName);   // NiObjectNET::SetName
void NiAVObject_Update(NiAVObject* apObject, NiUpdateData& arData);       // NiAVObject::Update


template <class T>
class BSTArray<T, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator : public BSTArrayIteratorBase
    {
    public:
        iterator(T* apItem) : pItem(apItem) {}
        T& operator*() const { return *pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }

        T* pItem;
    };

    bool empty() const { return size == 0; }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(QBuffer())[auiIndex]; }
    iterator begin()
    {
        T* pFirst;
        if (!size)
            pFirst = 0;
        else
            pFirst = static_cast<T*>(data);
        return iterator(pFirst);
    }
    iterator end()
    {
        T* pLast;
        if (!size)
            pLast = 0;
        else
            pLast = static_cast<T*>(data) + size;
        return iterator(pLast);
    }
};

struct DismemberedLimb
{
    uint64_t ObjectArray_pBuffer;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t DismemberRoot_pData;
    float fDepth;
    unsigned char ucLimb;
    bool bRemoved;
};

class DismemberedLimbsExtraData : public BSExtraData
{
public:
    uint64_t unk18;
    BSTArray<DismemberedLimb*, BSTArrayHeapAllocator> LimbsA;
};

struct ImpactData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t hImpactDecalQuery_ullData;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCollidee;
    uint32_t unk24;
    uint64_t spColObj_m_pObject;
    uint64_t pMaterialType;
    LIMB_ENUM eDamageLimb;
    uint32_t eCollisionLayer;
    uint64_t spClosestBone_m_pObject;
    uint64_t unk48;
    uint64_t unk50;
    bool bProcessed;
};

// src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager
{
public:
    struct Entry
    {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Points the smart pointer at the handle's object; clears a stale handle and the pointer.  src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        const unsigned int iBits = aHandle.iBits;
        if (iBits)
        {
            const unsigned int iIndex = iBits & 0x1fffff;
            const unsigned int iAge = iBits & 0x3e00000;
            BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
            spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
                || (spSmartPointerOut->m_uiRefCount >> 11) != iIndex)
            {
                aHandle.iBits = 0;
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

class bhkWorld
{
public:
    bool AddObjects(NiAVObject* apObject, bool abAddRoot, bool abForceAdd, unsigned int auiGroup, bool abRecurse, const bhkIAddToWorld* apAdder);
    static bool SetCollisionGroup(NiAVObject* apObject, unsigned int auiGroup, bool abRecurse, bool abForce);
    static bool UpdatePosition(NiAVObject* apObject, bool abRecurse, bool abForce);
    static bool SetMotion(NiAVObject* apObject, hknpMotionPropertiesId::Preset aePreset, bool abRecurse, bool abForce, bool abActivate);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t spTaskQueue_m_pntr;
    uint64_t StepListenerA_pBuffer;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t spBehaviorInterface_m_pntr;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    hknpBSWorld* pWorld;
};

bhkWorld* TESObjectCELL_GetbhkWorld(TESObjectCELL* apCell);   // TESObjectCELL::GetbhkWorld
bool TESObjectREFR_GetDismembered(TESObjectREFR* apRef, LIMB_ENUM aeLimb);   // TESObjectREFR::GetDismembered
void TESObjectREFR_SetLimbRemoved(TESObjectREFR* apRef, LIMB_ENUM aeLimb, bool abRemoved);   // TESObjectREFR::SetLimbRemoved
BSExtraData* ExtraDataList_GetDismembermentExtra(const ExtraDataList* apList);   // the dismembered limbs extra data of a list
NiNode* AIProcess_GetDamageNode(const AIProcess* apProcess, LIMB_ENUM aeLimb);   // AIProcess::GetDamageNode
void AIProcess_StoreDismemberedLimbNode(AIProcess* apProcess, LIMB_ENUM aeLimb, NiNode* apNode);   // AIProcess::StoreDismemberedLimbNode
void ProcessLists_RemoveParticleTempEffectsFor3D(ProcessLists* apLists, NiAVObject* apObject);   // ProcessLists::RemoveParticleTempEffectsFor3D
void TaskQueueInterface_QueueNodeAttach(TaskQueueInterface* apQueue, NiAVObject* apObject, NiNode* apParent, bool abUpdate, bool abSkipTransform);   // QueueNodeAttach
void hknpBSWorld_markForWrite(hknpBSWorld* apWorld);
void hknpBSWorld_unmarkForWrite(hknpBSWorld* apWorld);
void hknpBSWorld_unmarkForRead(hknpBSWorld* apWorld);

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern BSFixedString FixedStrings_strPinnedLimb;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern const float fCombatMissileImpaleDepth_uValue_str;

// World write-lock RAII scope
class WorldWriteLocker
{
public:
    WorldWriteLocker(bhkWorld* apWorld)
    {
        iMode = 1;
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            pWorld = apWorld ? apWorld->pWorld : 0;
            if (pWorld)
                hknpBSWorld_markForWrite(pWorld);
        }
        else
        {
            iMode = 2;
            pWorld = 0;
        }
    }
    ~WorldWriteLocker()
    {
        if (pWorld)
        {
            if (iMode == 0)
                hknpBSWorld_unmarkForRead(pWorld);
            else
                hknpBSWorld_unmarkForWrite(pWorld);
        }
    }

    hknpBSWorld* pWorld;
    int iMode;
};

class Projectile : public TESObjectREFR
{
public:
    virtual void VSlot074(); virtual void VSlot075(); virtual void VSlot076(); virtual void VSlot077(); virtual void VSlot078(); virtual void VSlot079();
    virtual void VSlot080(); virtual void VSlot081(); virtual void VSlot082(); virtual void VSlot083(); virtual void VSlot084();
    virtual void VSlot085(); virtual void VSlot086(); virtual void VSlot087(); virtual void VSlot088(); virtual void VSlot089();
    virtual void VSlot090(); virtual void VSlot091(); virtual void VSlot092(); virtual void VSlot093(); virtual void VSlot094();
    virtual void VSlot095(); virtual void VSlot096(); virtual void VSlot097(); virtual void VSlot098(); virtual void VSlot099();
    virtual void VSlot100(); virtual void VSlot101(); virtual void VSlot102(); virtual void VSlot103(); virtual void VSlot104();
    virtual void VSlot105(); virtual void VSlot106(); virtual void VSlot107(); virtual void VSlot108(); virtual void VSlot109();
    virtual void VSlot110(); virtual void VSlot111(); virtual void VSlot112(); virtual void VSlot113(); virtual void VSlot114();
    virtual void VSlot115(); virtual void VSlot116(); virtual void VSlot117(); virtual void VSlot118(); virtual void VSlot119();
    virtual void VSlot120(); virtual void VSlot121(); virtual void VSlot122(); virtual void VSlot123(); virtual void VSlot124();
    virtual void VSlot125(); virtual void VSlot126(); virtual void VSlot127(); virtual void VSlot128(); virtual void VSlot129();
    virtual void VSlot130(); virtual void VSlot131(); virtual void VSlot132(); virtual void VSlot133(); virtual void VSlot134();
    virtual void VSlot135(); virtual void VSlot136(); virtual void VSlot137(); virtual void VSlot138(); virtual void VSlot139();
    virtual NiAVObject* Get3D() const;
    virtual void VSlot141(); virtual void VSlot142(); virtual void VSlot143(); virtual void VSlot144();
    virtual void VSlot145(); virtual void VSlot146(); virtual void VSlot147(); virtual void VSlot148(); virtual void VSlot149();
    virtual void VSlot150(); virtual void VSlot151(); virtual void VSlot152(); virtual void VSlot153(); virtual void VSlot154();
    virtual void VSlot155(); virtual void VSlot156(); virtual void VSlot157(); virtual void VSlot158(); virtual void VSlot159();
    virtual void VSlot160(); virtual void VSlot161(); virtual void VSlot162(); virtual void VSlot163(); virtual void VSlot164();
    virtual void VSlot165(); virtual void VSlot166(); virtual void VSlot167(); virtual void VSlot168(); virtual void VSlot169();
    virtual void VSlot170(); virtual void VSlot171(); virtual void VSlot172(); virtual void VSlot173(); virtual void VSlot174();
    virtual void VSlot175(); virtual void VSlot176(); virtual void VSlot177(); virtual void VSlot178(); virtual void VSlot179();
    virtual void VSlot180(); virtual void VSlot181(); virtual void VSlot182(); virtual void VSlot183(); virtual void VSlot184();
    virtual void VSlot185(); virtual void VSlot186(); virtual void VSlot187(); virtual void VSlot188(); virtual void VSlot189();
    virtual void VSlot190(); virtual void VSlot191(); virtual void VSlot192(); virtual void VSlot193(); virtual void VSlot194();
    virtual void VSlot195(); virtual void VSlot196(); virtual void VSlot197(); virtual void VSlot198(); virtual void VSlot199();
    virtual void VSlot200(); virtual void VSlot201(); virtual void VSlot202(); virtual void VSlot203(); virtual void VSlot204();
    virtual void VSlot205(); virtual void VSlot206(); virtual void VSlot207(); virtual void VSlot208(); virtual void VSlot209();
    virtual void VSlot210(); virtual void VSlot211(); virtual void VSlot212(); virtual void VSlot213(); virtual void VSlot214();
    virtual void VSlot215(); virtual void VSlot216(); virtual void VSlot217(); virtual void VSlot218(); virtual void VSlot219();
    virtual void VSlot220(); virtual void VSlot221(); virtual void VSlot222(); virtual void VSlot223();
    virtual unsigned int GetCollisionLayer() const;

    BSTArray<ImpactData, BSTArrayHeapAllocator> ImpactsA;
    uint64_t unk128;
    uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158;
    uint64_t unk160; uint64_t unk168; uint64_t unk170; uint64_t unk178; uint64_t unk180; uint64_t unk188;
    uint64_t unk190; uint64_t unk198; uint64_t unk1a0; uint64_t unk1a8; uint64_t unk1b0; uint64_t unk1b8;
    uint64_t pExplosion; uint64_t unk1c8; uint64_t unk1d0; uint64_t unk1d8; uint64_t unk1e0; uint64_t unk1e8;
    uint64_t spMuzzleFlashArt_m_pObject; uint64_t unk1f8; uint64_t unk200; uint64_t unk208; uint64_t unk210; uint64_t unk218;
    uint64_t unk220; uint64_t unk228; uint64_t unk230; uint64_t unk238; uint64_t unk240; uint64_t unk248;
    uint64_t unk250; uint64_t unk258; uint64_t unk260; uint64_t unk268;
};

class MissileProjectile : public Projectile
{
protected:
    void ProcessImpale();
    void ProcessStick();

public:
    NiMatrix3 DismemberedLimbRotation;
    NiPoint3 DismemberedLimbOffset;
    NiPointer<bhkNPCollisionObject> spModelCollision;
    ImpactResult eImpactResult;
    bool bWaitingToInitialize3D;
    bool bDeferProcessImpale;
};


// src: PC_PDB_2019 0x140fc5160
void MissileProjectile::ProcessImpale()
{
    if (ImpactsA.empty() || !Get3D())
        return;

    NiNode* pprojNode = Get3D()->IsNode();
    ImpactData& rimpact = ImpactsA[0];
    NiPointer<TESObjectREFR> spcollidee;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(rimpact.hCollidee, spcollidee);

    Actor* pactor = 0;
    if (spcollidee)
        pactor = (spcollidee->cFormType == 0x41) ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spcollidee)) : pactor;

    DismemberedLimbsExtraData* pextra;
    if (pactor && pprojNode && (pextra = static_cast<DismemberedLimbsExtraData*>(ExtraDataList_GetDismembermentExtra(pactor->spExtraList.pPtr))) != 0
        && TESObjectREFR_GetDismembered(pactor, rimpact.eDamageLimb))
    {
        for (DismemberedLimb* plimb : pextra->LimbsA)
        {
            if (plimb && plimb->ucLimb == rimpact.eDamageLimb)
            {
                if (!plimb->bRemoved && pactor->pCurrentProcess)
                {
                    NiPointer<NiNode> splimbNode = AIProcess_GetDamageNode(pactor->pCurrentProcess, rimpact.eDamageLimb);
                    if (splimbNode)
                    {
                        TESObjectREFR_SetLimbRemoved(pactor, rimpact.eDamageLimb, true);
                        AIProcess_StoreDismemberedLimbNode(pactor->pCurrentProcess, rimpact.eDamageLimb, 0);
                        ProcessLists_RemoveParticleTempEffectsFor3D(BSTSingletonSDMBase_pinstanceS_ProcessLists, splimbNode);
                        splimbNode->VSlot045(false);
                        NiUpdateData updateData;
                        NiAVObject_Update(splimbNode, updateData);
                        bhkWorld* pworld = TESObjectCELL_GetbhkWorld(pParentCell);
                        if (pworld)
                            pworld->AddObjects(splimbNode, true, false, 0, true, 0);
                        if (!bWaitingToInitialize3D)
                        {
                            NiMatrix3 projInverseRot = pprojNode->m_kWorld.m_Rotate.Transpose();
                            DismemberedLimbRotation = projInverseRot * splimbNode->m_kWorld.m_Rotate;
                            float fOff = fCombatMissileImpaleDepth_uValue_str;
                            DismemberedLimbOffset.x = 0.0f;
                            DismemberedLimbOffset.z = 0.0f;
                            DismemberedLimbOffset.y = fOff;
                            NiPoint3 kdir(splimbNode->m_kWorld.m_Rotate.m_pEntry[0].v.x, splimbNode->m_kWorld.m_Rotate.m_pEntry[0].v.y, splimbNode->m_kWorld.m_Rotate.m_pEntry[0].v.z);
                            NiPoint3 kturn = projInverseRot * (kdir * (-plimb->fDepth - 4.0f));
                            DismemberedLimbOffset.x = kturn.x;
                            DismemberedLimbOffset.z = kturn.z;
                            DismemberedLimbOffset.y = kturn.y + fOff;
                        }
                        splimbNode->SetLocalRotate(DismemberedLimbRotation);
                        splimbNode->m_kLocal.m_Translate = DismemberedLimbOffset;
                        TaskQueueInterface_QueueNodeAttach(TaskQueueInterface_pInstance, splimbNode, pprojNode, true, false);
                        NiObjectNET_SetName(splimbNode, FixedStrings_strPinnedLimb);
                        {
                            WorldWriteLocker kLocker(pworld);
                            bhkWorld::SetCollisionGroup(splimbNode, GetCollisionLayer(), true, true);
                            bhkWorld::UpdatePosition(splimbNode, true, true);
                            bhkWorld::SetMotion(splimbNode, hknpMotionPropertiesId::PRESET_KEYFRAMED, true, true, true);
                            NiUpdateData UpdateData;
                            NiAVObject_Update(pprojNode, UpdateData);
                            rimpact.bProcessed = true;
                        }
                    }
                }
                break;
            }
        }
    }
    else
    {
        eImpactResult = IMPACT_RESULT_STICK;
        ProcessStick();
    }
}
