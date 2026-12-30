// Functions of shared/misc/Workshop in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiBound.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiPoint4.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "NiExtraData.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiNode.h"
#include "NiAVObject.h"
#include "NiObjectNET.h"

// @f4 0x1401fe530  shared/misc/Workshop.cpp:898
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_CalcPreferredGrabPtWS {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS


class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
    NiPoint3A(const __m128& kV) { _mm_store_ps(&x, kV); }
    NiPoint3A(const NiPoint3A& pt) { _mm_store_ps(&x, _mm_load_ps(&pt.x)); }
    const NiPoint3A& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    const NiPoint3A& operator=(const NiPoint3A& pt) { _mm_store_ps(&x, _mm_load_ps(&pt.x)); return *this; }
    const NiPoint3A& operator=(const __m128& kV) { _mm_store_ps(&x, kV); return *this; }
    operator __m128() const { return _mm_load_ps(&x); }

    NiPoint3A operator*(float fScalar) const
    {
        return NiPoint3A(_mm_mul_ps(_mm_load_ps(&x), _mm_set1_ps(fScalar)));
    }

    NiPoint3A operator+(const NiPoint3A& pt) const
    {
        return NiPoint3A(_mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&pt.x)));
    }

    float pad_000c;
};

class NiMatrix3
{
public:
    // Q14: accumulate each component with += and y's middle term first to match VC++ 2012 scheduling
    NiPoint3A operator*(const NiPoint3& pt) const
    {
        NiPoint3A kResult;
        float fX = m_pEntry[0].v.x * pt.x;
        fX += m_pEntry[1].v.x * pt.y;
        fX += m_pEntry[2].v.x * pt.z;
        float fY = m_pEntry[1].v.y * pt.y;
        fY += m_pEntry[0].v.y * pt.x;
        fY += m_pEntry[2].v.y * pt.z;
        float fZ = m_pEntry[0].v.z * pt.x;
        fZ += m_pEntry[1].v.z * pt.y;
        fZ += m_pEntry[2].v.z * pt.z;
        kResult.x = fX;
        kResult.y = fY;
        kResult.z = fZ;
        return kResult;
    }

    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiTransform() : m_fScale(1.0f) {}

    // Q14: outer NiPoint3A copy reproduces the game's extra aligned temp store when inlined
    NiPoint3A operator*(const NiPoint3& kPoint) const
    {
        return NiPoint3A((m_Rotate * kPoint) * m_fScale + NiPoint3A(m_Translate));
    }

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};



class NiTimeController;


struct BSIntrusiveRefCounted
{
public:
    unsigned int IncRef()
    {
        return static_cast<unsigned int>(_InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)));
    }
    unsigned int DecRef()
    {
        return static_cast<unsigned int>(_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)));
    }

protected:
    ~BSIntrusiveRefCounted() {}

public:
    unsigned int uiRefCount;
};

namespace BSConnectPoint
{
    class Parent : public BSIntrusiveRefCounted
    {
    public:
        BSFixedString kParent; // 0x08
        BSFixedString kName;   // 0x10
        float fRotW;           // 0x18
        float fRotX;           // 0x1C
        float fRotY;           // 0x20
        float fRotZ;           // 0x24
        NiPoint3 kPos;         // 0x28
        float fScale;          // 0x34
    };
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObj)
    {
        apObj->IncRef();
    }
    static unsigned int Release(T* apObj)
    {
        return apObj->DecRef();
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr && RefManager<T>::Release(pPtr) == 0)
        {
            T* p = pPtr;
            p->~T();
            MemoryManager::Instance().Deallocate(p, false);
        }
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (pPtr != arOther.pPtr)
        {
            T* pOld = pPtr;
            if (arOther.pPtr)
                RefManager<T>::Acquire(arOther.pPtr);
            pPtr = arOther.pPtr;
            if (pOld && RefManager<T>::Release(pOld) == 0)
            {
                pOld->~T();
                MemoryManager::Instance().Deallocate(pOld, false);
            }
        }
        return *this;
    }

    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace BSConnectPoint
{
    class Parents
    {
    public:
        BSTSmartPointer<Parent> FindMatch(const BSFixedString& arName, const char* apParent) const;
    };
}

class TESObjectCELL;
class TESObjectREFR
{
public:
    virtual void vfunc000(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void vfunc005(); virtual void vfunc006(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
    virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound();
    virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void vfunc050(); virtual void vfunc051();
    virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate();
    virtual void Activate(); virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame();
    virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing();
    virtual void vfunc076(); virtual void vfunc077(); virtual void IsTalking(); virtual void ForceEditorLocation();
    virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer();
    virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent(); virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue(); virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound(); virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition();
    virtual void UpdateRefLight(); virtual void RemoveItem(); virtual void AddWornOutfitImpl(); virtual void AddWornItem();
    virtual void vfunc112(); virtual void vfunc113(); virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags(); virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation();
    virtual void GetMagicCaster(); virtual void GetMagicTarget(); virtual void IsChild(); virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned(); virtual void GetFaceNode(); virtual void ClampToGround();
    virtual void DetachHavok(); virtual void InitHavok(); virtual void Load3D(); virtual void Release3DRelatedData();
    virtual void Set3D(); virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach(); virtual void vfunc139();
    virtual NiAVObject* Get3D() const;

    void GetTransform(NiTransform& arTransform) const;

    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long unk70;
    unsigned long long unk78;
    unsigned long long unk80;
    unsigned long long unk88;
    unsigned long long unk90;
    unsigned long long unk98;
    unsigned long long unkA0;
    unsigned long long unkA8;
    unsigned long long unkB0;
    TESObjectCELL* pParentCell;  // 0xB8
    NiPoint3A Angle;    // 0xC0
    NiPoint3A Location; // 0xD0
};

extern BSFixedString FixedStrings_strRotationPointString;
extern BSFixedString BSConnectPoint_Parents_TagS;

// Q14: GetSpecialSnapPoint lives in Workshop.cpp right above CalcPreferredGrabPtWS; its body lets VC++ 2012
// prove sprecenterPt does not escape across GetTransform and Get3D, hoisting its pointer load into rbx.
// @f4-second-body 0x1401fe3e0
bool GetSpecialSnapPoint(const TESObjectREFR& arRef, const BSFixedString& arName, BSTSmartPointer<BSConnectPoint::Parent>& arOut)
{
    bool bFound = false;
    NiAVObject* p3D = arRef.Get3D();
    if (p3D)
    {
        BSConnectPoint::Parents* pParents = reinterpret_cast<BSConnectPoint::Parents*>(p3D->GetExtraData(BSConnectPoint_Parents_TagS));
        if (pParents)
        {
            BSTSmartPointer<BSConnectPoint::Parent> spMatch = pParents->FindMatch(arName, 0);
            if (spMatch.pPtr)
            {
                arOut = spMatch;
                bFound = true;
            }
        }
    }
    return bFound;
}

namespace
{
    // src: PC_PDB_2019 0x1401fe530
    void CalcPreferredGrabPtWS(const TESObjectREFR& arRef, NiPoint3& arOutGrabPt)
    {
        BSTSmartPointer<BSConnectPoint::Parent> sprecenterPt;
        if (GetSpecialSnapPoint(arRef, FixedStrings_strRotationPointString, sprecenterPt))
        {
            NiTransform krefrTransform;
            arRef.GetTransform(krefrTransform);
            arOutGrabPt = krefrTransform * sprecenterPt->kPos;
        }
        else
        {
            const NiAVObject* p3D = arRef.Get3D();
            arOutGrabPt = p3D ? p3D->m_kWorldBound.m_kCenter : arRef.Location;
        }
    }
}
}   // namespace ns_CalcPreferredGrabPtWS
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
