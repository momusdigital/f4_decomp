// src/f4staging/f4blk_1413f0000_e_f4_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1413fe7e0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_1413fe7e0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (NiPoint4)
class NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& arPt)
    {
        Set(arPt.x, arPt.y, arPt.z, arPt.w);
        return *this;
    }
    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

// src: PC_PDB_2019 (NiMatrix3)
class NiMatrix3
{
public:
    NiMatrix3() {}
    NiMatrix3& operator=(const NiMatrix3& arMat)
    {
        entry[0] = arMat.entry[0];
        entry[1] = arMat.entry[1];
        entry[2] = arMat.entry[2];
        return *this;
    }

    NiPoint4 entry[3];
};

// src: PC_PDB_2019 (NiTransform)
class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiCamera;

// src: PC_PDB_2019 (NiUpdateData)
class NiUpdateData
{
public:
    NiUpdateData() : fTime(0.0f), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}

    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

// src: PC_PDB_2019 (NiAVObject)
class NiAVObject
{
public:
    void Update(NiUpdateData& arData);

    char pad000[0x30];
    NiTransform m_kLocal;
};

// src: PC_PDB_2019 (bhkNPCollisionObject)
class bhkNPCollisionObject
{
public:
    static void ResetSim(NiAVObject* apObject, bool abRecurse);
};

// The all-bits infinity mask used to clear an infinite length.
extern const __m128 DAT_142c4a520;

// src: PC_PDB_2019 (NiPoint3A)
__declspec(align(16)) class NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(float afX, float afY, float afZ)
    {
        x = afX;
        y = afY;
        z = afZ;
    }

    float Length() const
    {
        __m128 kV = _mm_load_ps(&x);
        __m128 kSq = _mm_mul_ps(kV, kV);
        __m128 kT = _mm_shuffle_ps(kSq, kSq, _MM_SHUFFLE(1, 2, 1, 2));
        __m128 kSum = _mm_add_ss(kSq, kT);
        __m128 kT2 = _mm_shuffle_ps(kT, kT, _MM_SHUFFLE(1, 1, 1, 1));
        kSum = _mm_add_ss(kSum, kT2);
        kSum = _mm_shuffle_ps(kSum, kSum, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 kLen = _mm_sqrt_ps(kSum);
        kLen = _mm_and_ps(_mm_cmpneq_ps(kLen, DAT_142c4a520), kLen);
        return kLen.m128_f32[0];
    }

    float w;
};

// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class BSExtraData;

// src: PC_PDB_2019 (BaseExtraList)
class BaseExtraList
{
public:
    bool HasExtra(unsigned char aucType) const;

    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pPresence;
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    bool HasType(unsigned char aucType)
    {
        BSAutoReadLock kLock(&ExtraRWLock);
        return ExtraData.HasExtra(aucType);
    }

    unsigned int uiRefCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T> struct BSTSmartPointerIntrusiveRefCount {};
template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (TESObjectCELL)
class TESObjectCELL
{
public:
    bool IsInterior() const { return (sCellFlags & 1) != 0; }

    char pad000[0x40];
    unsigned short sCellFlags;
};

class TESWorldSpace;

// src: PC_PDB_2019 (OBJ_REFR)
struct OBJ_REFR
{
    NiPoint3A Angle;
    NiPoint3A Location;
    void* pObjectReference;
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void CopyComponent();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void Unk050();
    virtual void LoadEdit();
    virtual void Unk060();
    virtual void AddChange();
    virtual void Unk070();
    virtual void Unk078();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void TESForm_GetLastSourceFile();
    virtual void GetFile();
    virtual void Unk0C8();
    virtual void GetFormDetailedString();
    virtual void Unk0D8();
    virtual void Unk0E0();
    virtual void Unk0E8();
    virtual void Unk0F0();
    virtual void Unk0F8();
    virtual void Unk100();
    virtual void IsFlagged();
    virtual void GetObstacle();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void SetOnLocalMap();
    virtual void Unk138();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void IsWater();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1A0();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void Unk1C0();
    virtual void Unk1C8();
    virtual void Unk1D0();
    virtual void Unk1D8();
    virtual void Unk1E0();
    virtual void Unk1E8();
    virtual void Unk1F0();
    virtual void Unk1F8();
    virtual void Unk200();
    virtual void SetFormID();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Predestroy();
    virtual void Unk258();
    virtual void GetEditorLocation();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2A0();
    virtual void Unk2A8();
    virtual void Unk2B0();
    virtual void GetExtraValue();
    virtual void Unk2C0();
    virtual void Unk2C8();
    virtual void Unk2D0();
    virtual void Unk2D8();
    virtual void Unk2E0();
    virtual void Unk2E8();
    virtual void UpdateInDialogue();
    virtual void Unk2F8();
    virtual void Unk300();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void Unk318();
    virtual void Unk320();
    virtual void SetActorCause();
    virtual void Unk330();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void Unk348();
    virtual void Unk350();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void Unk370();
    virtual void Unk378();
    virtual void Unk380();
    virtual void Unk388();
    virtual void DispatchToOptionalChild();
    virtual void SendContainerChangedEvent();
    virtual void Unk3A0();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Unk3B8();
    virtual void Unk3C0();
    virtual void Unk3C8();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void Unk3F0();
    virtual void Unk3F8();
    virtual void Unk400();
    virtual void Unk408();
    virtual void Unk410();
    virtual void Unk418();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void Unk450();
    virtual void Unk458();
    virtual NiAVObject* Get3D() const;

    void MoveHavokSaveData(const NiPoint3& arLocation, const NiPoint3& arAngle);
    void SetLocationOnReference(const NiPoint3& arLocation);
    void SetAngleOnReference(const NiPoint3& arAngle);
    NiMatrix3& GetOrientation(NiMatrix3& arMatrix) const;
    TESWorldSpace* GetWorldspace();
    static void MoveRefToNewSpace(TESObjectREFR* apRef, TESObjectCELL* apCell, TESWorldSpace* apWorld);

    char pad008[0x12];
    unsigned char cFormType;
    char pad01b[0x9d];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    char pad0f0[0x10];
    BSTSmartPointer<ExtraDataList> spExtraList;
};

// src: PC_PDB_2019 (IMovementInterface)
struct IMovementInterface
{
    virtual ~IMovementInterface();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
};

// src: PC_PDB_2019 (MovementControllerNPC)
class MovementControllerNPC
{
public:
    virtual ~MovementControllerNPC();
    virtual void Unk08();
    virtual void Unk10();
    virtual IMovementInterface* GetInterface(const BSFixedString& arName);
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    void StopInteractingQuick(bool abA, bool abB, bool abC);
    void ClearPath();
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
    void WarpTo(const NiPoint3& arPos, float afAngleZ, float afAngleX, TESObjectCELL* apCell, TESWorldSpace* apWorld, bool abA, bool abB, bool abC);
};

template <int I, int J> class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle
{
};

// The null reference handle.  src: PC_PDB_2019 (static member)
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DAT_1438cce04;

class DoorTeleportData;

// src: PC_PDB_2019 (PLAYER_TARGET_LOC)
struct PLAYER_TARGET_LOC
{
    PLAYER_TARGET_LOC()
        : pWorld(0), pInterior(0), pTransitionTel(0), Angle(NiPoint3::ZERO), pWalkThroughDoor(0), pfnArrivalFunc(0), iArrivalFuncData(0), hFurnitureRef(DAT_1438cce04),
          hFastTravelMarker(DAT_1438cce04), fFastTravelDist(0.0f), bResetWeather(false), bAllowAutoSave(true), bPreventLoadMenu(false),
          bSkyTransition(false), bIsValid(false)
    {
    }

    TESWorldSpace* pWorld;
    TESObjectCELL* pInterior;
    DoorTeleportData* pTransitionTel;
    NiPoint3 Location;
    NiPoint3 Angle;
    TESObjectREFR* pWalkThroughDoor;
    void (*pfnArrivalFunc)(__int64);
    __int64 iArrivalFuncData;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFurnitureRef;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFastTravelMarker;
    float fFastTravelDist;
    bool bResetWeather;
    bool bAllowAutoSave;
    bool bPreventLoadMenu;
    bool bSkyTransition;
    bool bIsValid;
};

// src: PC_PDB_2019 (PlayerCharacter)
class PlayerCharacter : public Actor
{
public:
    void RequestPositionPlayer(const PLAYER_TARGET_LOC& arLoc);
    void CheckForQuestTargetUpdate(TESObjectREFR* apRef);
};

// src: PC_PDB_2019 (TES)
class TES
{
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abIgnoreBuffered);
};

extern TES* DAT_145aa4288;
extern PlayerCharacter* DAT_145aa4388;
extern TESObjectREFR* DAT_1459d6fd0;
extern NiPoint3 DAT_145c08da0;
extern const float DAT_14381d148;
extern BSFixedString DAT_145ad3b60;

namespace GameScript
{
// src: PC_PDB_2019 0x1413fe7e0
void MoveObjectTo(TESObjectREFR& aObj, const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahDestFurniture, TESObjectCELL* apTargetCell,
                  TESWorldSpace* apTargetWorldSpace, const NiPoint3& aTargetPosition, const NiPoint3& aTargetRotation)
{
    Actor* pActor = (aObj.cFormType == 0x41) ? static_cast<Actor*>(&aObj) : 0;
    bool bIsPlayer = (&aObj == DAT_1459d6fd0);
    if (!aObj.Get3D() && aObj.spExtraList->HasType(0x3c))
        aObj.MoveHavokSaveData(aTargetPosition, aTargetRotation);

    if (bIsPlayer)
    {
        PLAYER_TARGET_LOC loc;
        loc.Location = aTargetPosition;
        loc.Angle.z = aTargetRotation.z;
        loc.bResetWeather = true;
        loc.bIsValid = true;
        if (apTargetWorldSpace)
            loc.pWorld = apTargetWorldSpace;
        else if (apTargetCell && apTargetCell->IsInterior())
            loc.pInterior = apTargetCell;
        loc.hFurnitureRef = ahDestFurniture;
        if ((loc.pInterior && loc.pInterior == DAT_145aa4388->pParentCell) || (loc.pWorld && loc.pWorld == DAT_145aa4388->GetWorldspace()))
        {
            const NiPoint3A& rPlayerPos = DAT_145aa4388->data.Location;
            NiPoint3A kDelta(loc.Location.x - rPlayerPos.x, loc.Location.y - rPlayerPos.y, loc.Location.z - rPlayerPos.z);
            if (kDelta.Length() < DAT_14381d148)
                loc.bPreventLoadMenu = true;
        }
        if (aObj.pParentCell) DAT_145aa4388->RequestPositionPlayer(loc); else DAT_145aa4388->RequestPositionPlayer(loc);
    }
    else if (pActor)
    {
        pActor->StopInteractingQuick(true, true, true);
        pActor->ClearPath();
        if (pActor->QMovementControllerNPC())
        {
            IMovementInterface* pInterface = pActor->QMovementControllerNPC()->GetInterface(DAT_145ad3b60);
            if (pInterface)
                pInterface->Unk30();
        }
        pActor->WarpTo(aTargetPosition, aTargetRotation.z, 0.0f, apTargetCell, apTargetWorldSpace, true, false, true);
    }
    else
    {
        aObj.SetLocationOnReference(aTargetPosition);
        if (apTargetCell && DAT_145aa4288->IsCellLoaded(apTargetCell, false))
        {
            aObj.SetAngleOnReference(aTargetRotation);
            NiAVObject* p3D = aObj.Get3D();
            if (p3D)
            {
                p3D->m_kLocal.m_Translate = aObj.data.Location;
                NiMatrix3 rot;
                const NiMatrix3& rOrient = aObj.GetOrientation(rot);
                p3D->m_kLocal.m_Rotate.entry[0] = rOrient.entry[0];
                p3D->m_kLocal.m_Rotate.entry[1] = rOrient.entry[1];
                float f2x = rOrient.entry[2].x;
                float f2y = rOrient.entry[2].y;
                float f2z = rOrient.entry[2].z;
                float f2w = rOrient.entry[2].w;
                NiPoint4* apD[1] = { &p3D->m_kLocal.m_Rotate.entry[2] };
                apD[0]->x = f2x;
                p3D->m_kLocal.m_Rotate.entry[2].y = f2y;
                p3D->m_kLocal.m_Rotate.entry[2].z = f2z;
                p3D->m_kLocal.m_Rotate.entry[2].w = f2w;
                bhkNPCollisionObject::ResetSim(p3D, true);
                NiUpdateData updateData;
                p3D->Update(updateData);
            }
        }
        TESObjectREFR::MoveRefToNewSpace(&aObj, apTargetCell, apTargetWorldSpace);
        if (aObj.pParentCell && DAT_145aa4288->IsCellLoaded(aObj.pParentCell, false))
            aObj.InitHavok();
    }
    DAT_145aa4388->CheckForQuestTargetUpdate(&aObj);
}
} // namespace GameScript
}   // namespace f4m_1413fe7e0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
