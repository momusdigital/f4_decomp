#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "OBJ_REFR.h"
#include "TESForm.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "NiObjectNET.h"

class TESObjectCELL;

namespace BSStringPool
{
class Entry;
}

// src: PC_PDB_2019 (TESBoundObject, a TESForm; the base object a reference places)
class TESBoundObject : public TESForm
{
};


class NiTimeController;



// src: PC_PDB_2019 (NiTimeController); the flag mask and accessors are Gamebryo's
class NiTimeController : public NiRefObject
{
public:
    enum
    {
        ACTIVE_MASK = 0x0008
    };

    bool GetActive() const { return (m_uFlags & ACTIVE_MASK) != 0; }
    void SetActive(bool abActive)
    {
        if (abActive)
            m_uFlags |= ACTIVE_MASK;
        else
            m_uFlags &= ~ACTIVE_MASK;
    }

    unsigned short m_uFlags;   // 0x10
    char cPad12[0x48 - 0x12];
};

// src: PC_PDB_2019 (NiTArray<T>)
template <class T>
class NiTArray
{
public:
    virtual ~NiTArray();

    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int auiIndex) const { return m_pBase[auiIndex]; }

    T* m_pBase;                   // 0x08
    unsigned short m_usMaxSize;   // 0x10
    unsigned short m_usSize;      // 0x12
    unsigned short m_usESize;     // 0x14
    unsigned short m_usGrowBy;    // 0x16
};

class NiControllerManager;

// src: PC_PDB_2019 (NiControllerSequence); the NiObject virtual functions up to the one used here are numbered
class NiControllerSequence : public NiRefObject
{
public:
    enum AnimState
    {
        INACTIVE = 0,
        ANIMATING,
        EASEIN,
        EASEOUT,
        TRANSSOURCE,
        TRANSDEST,
        MORPHSOURCE
    };

    virtual void GetRTTI(); virtual void Virtual03(); virtual void Virtual04(); virtual void IsSwitchNode();
    virtual void IsFadeNode(); virtual void IsMultiBoundNode(); virtual void IsGeometry(); virtual void IsTriStrips();
    virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c(); virtual void Virtual0d();
    virtual void Virtual0e(); virtual void Virtual0f(); virtual void IsNiTriShape(); virtual void IsParticlesGeom();
    virtual void IsParticleSystem(); virtual void IsLinesGeom(); virtual void IsLight(); virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject();
    virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c(); virtual void Virtual1d();
    virtual void Virtual1e(); virtual void Virtual1f(); virtual void ProcessClone(); virtual void PostLinkObject();
    virtual void StreamCanSkip(); virtual void GetStreamableRTTI(); virtual void GetBlockAllocationSize(); virtual void GetGroup();
    virtual void SetGroup(); virtual void IsNiControllerManager();
    virtual bool Deactivate(float afEaseOutTime, bool abTransition);   // slot 0x28 (+0x140)

    AnimState GetState() const { return m_eState; }
    const BSFixedString& GetName() const { return m_kName; }

    BSFixedString m_kName;            // 0x10
    char cPad18[0x60 - 0x18];
    NiControllerManager* m_pkOwner;   // 0x60
    AnimState m_eState;               // 0x68
};

// src: PC_PDB_2019 (NiControllerManager, a NiTimeController)
class NiControllerManager : public NiTimeController
{
public:
    static NiControllerManager* GetNiControllerManager(const NiObjectNET* apObject);   // src: PC_PDB_2019 0x141c0f840

    unsigned int GetSequenceCount() const { return m_kSequenceArray.GetSize(); }
    NiControllerSequence* GetSequenceAt(unsigned int auiIndex) const { return m_kSequenceArray.GetAt(auiIndex); }

    NiTArray<NiPointer<NiControllerSequence> > m_kSequenceArray;   // 0x48
};

// src: PC_PDB_2019 (LOADED_REF_DATA); only the flag word is read here
struct LOADED_REF_DATA
{
    // src: reasoned names: bit 6 is set while the reference is in its cell's animated-reference queue; bit 13 (meaning
    // unknown) keeps it queued while the setting bUseAttachRefController_uValue_str is on
    bool IsAnimated() const { return (usFlags >> 6) & 1; }
    bool IsFlag13Set() const { return (usFlags >> 13) & 1; }

    char cPad00[0x20];
    unsigned short usFlags;   // 0x20
};

// src: PC_PDB_2019 (TESObjectREFR, 0x110 bytes); the virtual functions after TESForm's are numbered up to the one used
class TESObjectREFR : public TESForm
{
public:
    virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c(); virtual void Virtual4d();
    virtual void Virtual4e(); virtual void Virtual4f(); virtual void Update3DPosition(); virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC(); virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef();
    virtual void SetFullLODRef(); virtual void GetSequencer(); virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent();
    virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c(); virtual void Virtual5d();
    virtual void Virtual5e(); virtual void Virtual5f(); virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue(); virtual void ResumeCurrentDialogue(); virtual void SetActorCause();
    virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter(); virtual void GetActorHeightOrRefBound(); virtual void GetStartingAngle();
    virtual void Virtual6a(); virtual void Virtual6b();
    virtual void UpdateRefLight(float afDelta);   // slot 0x6c (+0x360)  src: PC_PDB_2019 0x1403f8de0
    virtual void Virtual6d(); virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70();
    virtual void Virtual71(); virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent(); virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag(); virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight(); virtual void Virtual7a(); virtual void Virtual7b(); virtual void Virtual7c();
    virtual void Virtual7d(); virtual void Virtual7e(); virtual void Virtual7f(); virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned(); virtual void GetFaceNode(); virtual void ClampToGround(); virtual void DetachHavok();
    virtual void InitHavok(); virtual void Load3D(); virtual void Release3DRelatedData(); virtual void Set3D();
    virtual void ShouldBackgroundClone(); virtual void Virtual8a();
    virtual NiAVObject* Get3D(bool abBackground) const;   // slot 0x8b (+0x458)  src: PC_PDB_2019 0x14042ad90
    virtual NiAVObject* Get3D() const;                    // slot 0x8c (+0x460)  src: PC_PDB_2019 0x140405e50

    // src: reasoned name (the reference is loaded and in its cell's animated-reference queue)
    bool IsAnimatedRef() const { return pLoadedData ? pLoadedData->IsAnimated() : false; }
    void SetLastFinishedSequence(const char* apSequenceName);   // src: PC_PDB_2019 0x1403edd20
    void UpdateAnimation_Controllers(float afDelta);

    char cBases20[0xb8 - 0x20];       // BSHandleRefObject and the event sink and interface bases
    TESObjectCELL* pParentCell;       // 0xb8
    OBJ_REFR data;                    // 0xc0
    LOADED_REF_DATA* pLoadedData;     // 0xf0
};

// src: PC_PDB_2019 (TESObjectCELL)
class TESObjectCELL
{
public:
    static void QueueAnimatedRefOperation(TESObjectREFR* apRef, bool abAdd);   // src: PC_PDB_2019 0x1403e1210
};

// src: PC_PDB_2019 (BGSOpenCloseForm)
class BGSOpenCloseForm
{
public:
    static void HandleAnimEnd(TESObjectREFR* apAnimRef, NiControllerSequence* apEndSeq);   // src: PC_PDB_2019 0x140143020
};

// src: PC_PDB_2019 0x140431d00 (`anonymous namespace'::PlaySequenceSounds)
bool PlaySequenceSounds(NiControllerSequence* apSequence, TESObjectREFR* apRef);

// A game setting read here (its name is not known).
extern bool bUseAttachRefController_uValue_str;

enum
{
    kLIGH = 0x22   // src: modding community (ENUM_FORM_ID: a light)
};

// src: PC_PDB_2019 0x1404318e0
// Steps the reference's controller sequences: finished ones are ended and reported; once none is left playing the
// manager is switched off and the reference leaves the animated-reference queue.
void TESObjectREFR::UpdateAnimation_Controllers(float afDelta)
{
    if (data.pObjectReference->cFormType == kLIGH)
        UpdateRefLight(afDelta);

    NiPointer<NiAVObject> sp3D = TESObjectREFR::Get3D();
    if (sp3D->m_spControllers)
    {
        NiControllerManager* pManager = NiControllerManager::GetNiControllerManager(sp3D);
        if (pManager && pManager->GetActive())
        {
            unsigned int uiPlaying = 0;
            for (unsigned int i = 0; i < pManager->GetSequenceCount(); ++i)
            {
                NiControllerSequence* pSequence = pManager->GetSequenceAt(i);
                if (pSequence && pSequence->GetState() != NiControllerSequence::INACTIVE)
                {
                    if (PlaySequenceSounds(pSequence, this))
                    {
                        pSequence->Deactivate(0.0f, false);
                        SetLastFinishedSequence(pSequence->GetName().QString());
                        BGSOpenCloseForm::HandleAnimEnd(this, pSequence);
                    }
                    else
                    {
                        ++uiPlaying;
                    }
                }
            }
            if (uiPlaying == 0)
            {
                pManager->SetActive(false);
                if (IsAnimatedRef() && (!pLoadedData->IsFlag13Set() || !bUseAttachRefController_uValue_str))
                    TESObjectCELL::QueueAnimatedRefOperation(this, false);
            }
        }
        else
        {
            if (IsAnimatedRef() && (!pLoadedData->IsFlag13Set() || !bUseAttachRefController_uValue_str))
                TESObjectCELL::QueueAnimatedRefOperation(this, false);
        }
    }
}
