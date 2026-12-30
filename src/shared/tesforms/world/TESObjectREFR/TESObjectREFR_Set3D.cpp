#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "BSHandleRefObject.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "OBJ_REFR.h"
#include "TESForm.h"
#include <intrin.h>
#include <math.h>
#include "AIProcess.h"

#define VPAD(n) virtual void VirtualPad##n();
#define VPAD10(t) VPAD(t##0) VPAD(t##1) VPAD(t##2) VPAD(t##3) VPAD(t##4) VPAD(t##5) VPAD(t##6) VPAD(t##7) VPAD(t##8) VPAD(t##9)

class Actor;
class BSFadeNode;
class BSFaceGenNiNode;
class BSLightingShaderProperty;
class NiNode;
class TESObjectREFR;

template <class T> class NiPointer {
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

template <class T> struct BSTSmartPointerIntrusiveRefCount {};
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { Release(pPtr); }
    static void Release(T* apPtr)
    {
        if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
            delete apPtr;
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& aRhs);
    ~BSFixedString();
    void* pData;
};

class NiPoint4 {
public:
    NiPoint4() {}
    NiPoint4(const NiPoint4& arPt) : x(arPt.x), y(arPt.y), z(arPt.z), w(arPt.w) {}
    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }
    NiPoint4& operator=(const NiPoint4& arPt)
    {
        Set(arPt.x, arPt.y, arPt.z, arPt.w);
        return *this;
    }
    float x, y, z, w;
};
class NiMatrix3 {
public:
    NiPoint4 m_pEntry[3];
};
class NiTransform {
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiCamera;
class NiUpdateData {
public:
    NiUpdateData() : fTime(0), pCamera(0), uiFlags(0), uiRenderObjects(0), uiFadeNodeDepth(0) {}
    float fTime;
    NiCamera* pCamera;
    unsigned int uiFlags, uiRenderObjects, uiFadeNodeDepth;
};

class NiObject : public NiRefObject {
public:
    VPAD(2) VPAD(3)
    virtual NiNode* IsNode();          // slot 4 (+0x20)
    VPAD(5)
    virtual BSFadeNode* IsFadeNode();  // slot 6 (+0x30)
};

class NiAVObject : public NiObject {
public:
    void Update(NiUpdateData& arData);
    bool QFlag(unsigned int auiBit) const { return (m_uFlags >> auiBit) & 1; }
    // the fade node behind this object, if it is one (flag bit 14)
    BSFadeNode* GetFadeNode() { return QFlag(14) ? IsFadeNode() : 0; }

    char pad_0010[0x18];
    NiNode* m_pkParent;           // 0x28
    NiTransform m_kLocal;         // 0x30
    char pad_0070[0x98];
    unsigned __int64 m_uFlags;    // 0x108
    unsigned __int64 uiUserData;  // 0x110
};

class NiNode : public NiAVObject {
public:
    VPAD(7) VPAD10(1) VPAD10(2) VPAD10(3) VPAD10(4) VPAD10(5)
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);   // slot 58 (+0x1d0)
    VPAD(59a) VPAD(60a)
    virtual void DetachChild(NiAVObject* apChild);                      // slot 61 (+0x1e8)
};
class BSFadeNode : public NiNode {};

class TESWaterForm;
struct LOADED_REF_DATA {
    void* HandleList;
    NiPointer<NiAVObject> m_spData3D;  // 0x8
    TESWaterForm* pCurrentWaterType;
    float fRelevantWaterHeight;
    float fCachedRadius;
    // iFlags (0x20) in the PDB; the listing reads and writes single bits (bit 1: addon nodes, bit 2: keep the clone)
    unsigned short bFlag0 : 1;
    unsigned short bAddonNodes : 1;
    unsigned short bKeepClone : 1;
    unsigned short uiOtherFlags : 13;
    short iUnderwaterCount;            // 0x22
};

class BSPortalGraph {
public:
    void DetachQAlwaysRenderChild(NiAVObject* pkChild);
};
class TESObjectCELL {
public:
    BSPortalGraph* GetPortalGraph() const;
    void SetLowestProcessToMiddleLow(bool abFlag);
    char pad_0000[0x44];
    unsigned char cCellState;  // 0x44
};
class TES {
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abIgnorebuffered);
};
class TaskQueueInterface {
public:
    void QueueNodeDetach(NiAVObject* __restrict apObject);
    void QueueSSNRemoveObject(NiAVObject* __restrict apObject, int aiIndex);
};
class ShadowSceneNode {
public:
    void RemoveObject(BSFadeNode* apObject, bool abAlwaysRenderChild, bool abQueueAlwaysRenderDetach);
};
class ModelLoader {
public:
    void CancelReference(TESObjectREFR* apRef);
};
struct BGSChangeFlags {
    BGSChangeFlags(unsigned int auiFlags) : uiFlags(auiFlags) {}
    unsigned int uiFlags;
};
class BGSSaveLoadGame {
public:
    // const in the PDB; the listing calls the non-const decorated name
    bool GetChange(TESForm* apForm, BGSChangeFlags aiChanges);
    bool QSaving() const { return (uiGlobalFlags >> 1) & 1; }
    char pad_0000[0x360];
    unsigned int uiGlobalFlags;  // 0x360
};
class BGSSaveLoadBuffer {
public:
    BGSSaveLoadBuffer() : pBuffer(0) {}
    char* pBuffer;
};
class BGSLoadGameSubBuffer {
public:
    void SaveAnimation(TESForm* apForm);
    BGSSaveLoadBuffer Buffer;
};
class BGSPrimitive {
public:
    void ClearGeometryData();
};
class ExtraDataList {
public:
    BGSPrimitive* GetPrimitive() const;
    float GetObjectHealth();
    void SetSavedAnimation(const BGSLoadGameSubBuffer& arBuffer);
    long uiRefCount;
};
class TESBoundObject : public TESForm {
public:
    VPAD(74) VPAD(75) VPAD(76) VPAD(77) VPAD(78)
    virtual void UnClone3D(TESObjectREFR* apRequester);  // slot 79 (+0x278)
};
class BGSDestructibleObjectForm {
public:
    static BGSDestructibleObjectForm* GetDestructionForm(TESForm* apForm);
    void UnloadReplacementModels();
    void PreloadReplacementModels(TESBoundObject* apObject);
};
class DoorTeleportData {
public:
    TESObjectCELL* GetTeleportCell();
    TESObjectCELL* pTransitionCell;
};
class TESObjectDOOR {
public:
    static void ReleaseTransitionCell(TESObjectCELL& arCell);
};
class BSXFlags {
public:
    static BSXFlags* Find(class NiObjectNET* apObject);
    bool QFlag(unsigned int auiBit) const { return (iValue >> auiBit) & 1; }
    char pad_0000[0x18];
    unsigned int iValue;  // 0x18
};
class BipedAnim {
public:
    ~BipedAnim();
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
    long uiRefCount;
};
class bhkCharacterController {
public:
    void SetNiObject(NiAVObject* apObject);
};
class bhkRagdollPenetrationUtil {
public:
    virtual ~bhkRagdollPenetrationUtil();
    void Clear();
    long uiRefCount;
};
class bhkNPCollisionObject {
public:
    static void ResetSim(NiAVObject* apObject, bool);
};
class BSAudioManager {
public:
    void StopMovingSounds(NiAVObject* apObj, float afFadeSeconds, unsigned int auiFlags);
};
// BSAudioManager::QPlatformInstance in the PDB (returns BSAudio&); the listing passes its result as the manager
extern BSAudioManager& BSAudioManager_QInstance();

struct BSAnimationGraphEvent {
    BSAnimationGraphEvent(const TESObjectREFR* apHolder, const BSFixedString& arTag) : uiHolderIDC((__int64)apHolder), TagC(arTag) {}
    const __int64 uiHolderIDC;
    const BSFixedString TagC;
    const BSFixedString PayloadC;
};
template <class Event> class BSTEventSource {
public:
    void Notify(const Event& arEvent);
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    explicit BSScrapArray(unsigned int auiReserve)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kAllocator(this);
        InitialReserve(kAllocator, auiReserve, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    struct IteratorBase {
        ~IteratorBase() {}
    };
    class iterator : public IteratorBase {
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
    iterator begin()
    {
        T* pItem = static_cast<T*>(data);
        if (!size)
            pItem = 0;
        return iterator(pItem);
    }
    iterator end()
    {
        T* pItem = 0;
        if (size)
            pItem = static_cast<T*>(data) + size;
        return iterator(pItem);
    }
};
namespace AnimationSystemUtils {
template <class Event> struct GetEventSourcePointersFunctor {
    GetEventSourcePointersFunctor(BSScrapArray<BSTEventSource<Event>*>& arSources) : pSources(&arSources), bFound(false) {}
    BSScrapArray<BSTEventSource<Event>*>* pSources;
    bool bFound;
};
}
class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();
    template <class Functor> void ForEachAnimationGraph(Functor& arFunctor);
    long uiRefCount;
};
// the holder base at +0x48 of the reference (kit IAnimationGraphManagerHolder leaves slot 4 unnamed)
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    VPAD(1) VPAD(2) VPAD(3)
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arManager) const;  // slot 4 (+0x20)
};
// IAnimationGraphManagerHolder::ClearAnimationGraphManager (protected in the PDB)
extern void IAnimationGraphManagerHolder_ClearAnimationGraphManager(IAnimationGraphManagerHolder* self);
// DeferredDeleter::Add for the graph manager and for the 3D (the PDB names both after the NiPointer<NiAVObject> form)
extern void DeferredDeleter_Add_BSAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager>& aspManager);
extern void DeferredDeleter_Add_NiAVObject(const NiPointer<NiAVObject>& aspActor3D);
class RefrInteraction {
public:
    static void Desync(const TESObjectREFR& arRef, bool aDeleting);
};
namespace BSConnectPoint {
class ChildOrigin {
public:
    static void ClearAllOriginData(NiNode& arNode);
};
}

extern __declspec(thread) TESObjectREFR* TESObjectREFR_pBackgroundLoadingRef;  // the reference whose 3D this thread is setting
extern __declspec(thread) NiAVObject* TESObjectREFR_pBackgroundLoading3D;     // and that 3D
extern ModelLoader* BSTSingletonSDMBase_pinstanceS_ModelLoader;
extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern ShadowSceneNode* BSShaderManager_St;
extern TES* tes_2;
extern BGSSaveLoadGame* pSaveLoadGame;
extern Actor* pPlayer_2;   // the player
extern BSFixedString FixedStrings_strGraphDeleting;

class BGSInventoryList;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    VPAD(74) VPAD(75) VPAD(76) VPAD(77) VPAD(78) VPAD(79)
    VPAD10(8) VPAD10(9) VPAD10(10) VPAD10(11) VPAD10(12)
    VPAD(130) VPAD(131) VPAD(132) VPAD(133) VPAD(134)
    virtual void Release3DRelatedData();                      // slot 135 (+0x438)
    virtual void Set3D(NiAVObject* apObject, bool abQueue3DTasks);  // slot 136 (+0x440)
    VPAD(137) VPAD(138) VPAD(139)
    virtual NiAVObject* Get3D() const;                        // slot 140 (+0x460)
    VPAD(141) VPAD(142) VPAD(143) VPAD(144) VPAD(145) VPAD(146) VPAD(147) VPAD(148) VPAD(149)
    VPAD(150) VPAD(151) VPAD(152) VPAD(153) VPAD(154) VPAD(155)
    virtual bool ShouldSaveAnimationOnUnloading() const;      // slot 156 (+0x4e0)
    VPAD(157) VPAD(158) VPAD(159) VPAD(160) VPAD(161) VPAD(162) VPAD(163)
    virtual void SetBiped(const BSTSmartPointer<BipedAnim>& aspBiped);  // slot 164 (+0x520)
    VPAD(165) VPAD(166) VPAD(167) VPAD(168) VPAD(169) VPAD10(17) VPAD(180) VPAD(181)
    virtual void* IsProjectile();                             // slot 182 (+0x5b0)

    // Get3D's body, inline (the listing reads the thread's current reference at each site; the virtual is also called)
    NiAVObject* Loaded3D() const
    {
        NiAVObject* pObject = 0;
        if (this == TESObjectREFR_pBackgroundLoadingRef)
            pObject = TESObjectREFR_pBackgroundLoading3D;
        else if (pLoadedData)
            pObject = pLoadedData->m_spData3D;
        return pObject;
    }
    bool QFormFlag(unsigned int auiBit) const { return (iFormFlags >> auiBit) & 1; }
    bool QInGameFormFlag(unsigned int auiBit) const { return (sInGameFormFlags >> auiBit) & 1; }
    Actor* AsActor() { return cFormType == 0x41 ? reinterpret_cast<Actor*>(this) : 0; }

    DoorTeleportData* GetTeleport() const;
    bool GeneratePhysicsSaveExtra();
    void FreeUpAllMarkers();
    void RemoveLight(bool abMagic);
    void UpdateAddonNodeSounds(bool abDetachAll);
    void DetachAllChildRef3D();
    void Set3DSimple(NiAVObject* ap3D, bool abQueue3DTasks);
    NiMatrix3& GetOrientation(NiMatrix3& arRot) const;
    float GetScale() const;
    void AttachSound(bool abAttach);
    static bool RemoveMasterParticleAddonNodes(NiNode* apNode);
    static bool RemoveSounds(NiNode* apNode);
    static bool RemoveAddonNodes(NiNode* apNode);

    char pad_0030[0x18];
    IAnimationGraphManagerHolder AnimGraphHolder;                     // 0x48 (IAnimationGraphManagerHolder base)
    char pad_0050[0x68];
    TESObjectCELL* pParentCell;                               // 0xb8
    OBJ_REFR data;                                            // 0xc0
    LOADED_REF_DATA* pLoadedData;                             // 0xf0
    BGSInventoryList* pInventoryList;                                     // 0xf8
    BSTSmartPointer<ExtraDataList> spExtraList;               // 0x100
    unsigned short usRefScale;                                // 0x108
    unsigned char eModelState;                                // 0x10a
    bool bPredestroyed;                                       // 0x10b
};
enum PROCESS_TYPE { PROCESS_TYPE_NONE = -1 };
class Actor : public TESObjectREFR {
public:
    PROCESS_TYPE GetCurrentProcessType() const;
    bhkCharacterController* GetCharController() const;
    bool GetRagdollPenetrationUtil(BSTSmartPointer<bhkRagdollPenetrationUtil>& arRagdollPen) const;
    char pad_0110[0x1f0];
    AIProcess* pCurrentProcess;  // 0x300
};

// src: PC_PDB_2019 0x140404b30
void TESObjectREFR::Set3D(NiAVObject* apObject, bool abQueue3DTasks)
{
    unsigned char eOldModelState = eModelState;
    if (!apObject)
        eModelState = 0;
    if (Loaded3D() == apObject) {
        if (!apObject && BSTSingletonSDMBase_pinstanceS_ModelLoader && eOldModelState)
            BSTSingletonSDMBase_pinstanceS_ModelLoader->CancelReference(this);
        return;
    }
    if (Loaded3D() && (!Loaded3D()->m_pkParent || (!apObject && eOldModelState == 1)) && eOldModelState != 2)
        BSTSingletonSDMBase_pinstanceS_ModelLoader->CancelReference(this);

    if (pLoadedData && pLoadedData->m_spData3D && !apObject) {
        // the listing tests the cast and then works on this itself
        if (AsActor() && static_cast<Actor*>(this)->pCurrentProcess && static_cast<Actor*>(this)->GetCurrentProcessType() <= 1) {
            AIProcess* pProcess = static_cast<Actor*>(this)->pCurrentProcess;
            pProcess->SetFaceSkinnedNode(0);
            pProcess->ClearNodes();
        }
    }
    if (data.pObjectReference->cFormType == 0x20) {
        DoorTeleportData* pTeleport = GetTeleport();
        if (pTeleport && pTeleport->pTransitionCell)
            TESObjectDOOR::ReleaseTransitionCell(*pTeleport->pTransitionCell);
    }
    if (pLoadedData)
        pLoadedData->iUnderwaterCount = 0;
    BGSPrimitive* pPrimitive = spExtraList->GetPrimitive();
    if (!apObject) {
        if (pPrimitive)
            pPrimitive->ClearGeometryData();
        Release3DRelatedData();
    }
    Actor* pActor = AsActor();
    if (Loaded3D() && apObject && data.pObjectReference && data.pObjectReference->cFormType == 0x28)
        return;

    if ((iFormFlags >> 24) & 1 && spExtraList->GetObjectHealth() != 0.0f) {
        BGSDestructibleObjectForm* pDestructible = BGSDestructibleObjectForm::GetDestructionForm(data.pObjectReference);
        if (pDestructible) {
            if (TESObjectREFR::Get3D() && !apObject)
                pDestructible->UnloadReplacementModels();
            else if (apObject && !TESObjectREFR::Get3D())
                pDestructible->PreloadReplacementModels(data.pObjectReference);
        }
    }

    NiPoint3 translation;
    NiMatrix3 rotation;
    float fScale = 1.0f;
    NiPointer<NiAVObject> sp3D = Loaded3D();
    NiNode* pParent = sp3D ? sp3D->m_pkParent : 0;
    if (sp3D) {
        bool bQueueTasks = abQueue3DTasks && (pParent || (pParentCell && pParentCell->cCellState == 8));
        if (pParent) {
            if (!QFormFlag(14) ||!data.pObjectReference || data.pObjectReference->cFormType != 0x28) {
                if (bQueueTasks)
                    TaskQueueInterface_pInstance->QueueNodeDetach(sp3D);
                else
                    pParent->DetachChild(sp3D);
            }
            if (apObject) {
                translation = sp3D->m_kLocal.m_Translate;
                rotation = sp3D->m_kLocal.m_Rotate;
                fScale = sp3D->m_kLocal.m_fScale;
            }
        }
        if (bQueueTasks)
            TaskQueueInterface_pInstance->QueueSSNRemoveObject(sp3D, 0);
        else if (BSFadeNode* pFadeNode = sp3D->GetFadeNode())
            BSShaderManager_St->RemoveObject(pFadeNode, true, false);
        if (pParentCell && !tes_2->IsCellLoaded(pParentCell, true) && pParentCell->GetPortalGraph())
            pParentCell->GetPortalGraph()->DetachQAlwaysRenderChild(sp3D);

        if (!apObject) {
            bool bHadAddonNodes = pLoadedData ? pLoadedData->bAddonNodes : false;
            if (bHadAddonNodes)
                RemoveMasterParticleAddonNodes(sp3D->IsNode());
            bool bHadSounds = false;
            if (BSFadeNode* pFadeNode = sp3D->GetFadeNode()) {
                pFadeNode->uiUserData = 0;
                bHadSounds = pFadeNode->QFlag(49);
            }
            if (sp3D->QFlag(49))
                RemoveSounds(sp3D->IsNode());
            if (!QFormFlag(5)) {
                if (!pSaveLoadGame->QSaving())
                    GeneratePhysicsSaveExtra();
                if (pSaveLoadGame->GetChange(this, 0x10000000)) {
                    bool bSaved = false;
                    if (!pSaveLoadGame->QSaving() && ShouldSaveAnimationOnUnloading()) {
                        BGSLoadGameSubBuffer savedAnimation;
                        savedAnimation.SaveAnimation(this);
                        if (savedAnimation.Buffer.pBuffer) {
                            spExtraList->SetSavedAnimation(savedAnimation);
                            bSaved = true;
                        }
                    }
                    if (!bSaved)
                        RemoveChange(0x10000000);
                }
            } else {
                if (pSaveLoadGame->GetChange(this, 0x10000000))
                    RemoveChange(0x10000000);
                if (pSaveLoadGame->GetChange(this, 4))
                    RemoveChange(4);
            }
            RefrInteraction::Desync(*this, false);
            FreeUpAllMarkers();
            RemoveLight(false);
            {
                BSScrapArray<BSTEventSource<BSAnimationGraphEvent>*> pcurFromGraphSourceA(2);
                BSTSmartPointer<BSAnimationGraphManager> spgraphManager;
                if (AnimGraphHolder.GetAnimationGraphManagerImpl(spgraphManager) && spgraphManager) {
                    AnimationSystemUtils::GetEventSourcePointersFunctor<BSAnimationGraphEvent> kFunctor(pcurFromGraphSourceA);
                    spgraphManager->ForEachAnimationGraph(kFunctor);
                    if (kFunctor.bFound) {
                        for (BSTEventSource<BSAnimationGraphEvent>* pSource : pcurFromGraphSourceA) {
                            if (pSource) {
                                BSAnimationGraphEvent deletingEvent(this, FixedStrings_strGraphDeleting);
                                pSource->Notify(deletingEvent);
                            }
                        }
                    }
                }
                IAnimationGraphManagerHolder_ClearAnimationGraphManager(&AnimGraphHolder);
                if (spgraphManager)
                    DeferredDeleter_Add_BSAnimationGraphManager(spgraphManager);
            }
            SetBiped(BSTSmartPointer<BipedAnim>());
            BSXFlags* pXFlags = BSXFlags::Find(reinterpret_cast<NiObjectNET*>(sp3D->IsNode()));
            bool bAddonNodes = pXFlags && pXFlags->QFlag(4);
            if (pLoadedData) {
                if (bAddonNodes)
                    pLoadedData->bAddonNodes = true;
                else
                    pLoadedData->bAddonNodes = false;
            }
            if (bAddonNodes)
                RemoveAddonNodes(static_cast<NiNode*>(sp3D.m_pObject));
            if (pActor) {
                if (bhkCharacterController* pController = pActor->GetCharController())
                    pController->SetNiObject(0);
                BSTSmartPointer<bhkRagdollPenetrationUtil> spragdollPenUtil;
                if (pActor->GetRagdollPenetrationUtil(spragdollPenUtil))
                    spragdollPenUtil->Clear();
            }
            if (bHadSounds || IsProjectile() || AsActor())
                BSAudioManager_QInstance().StopMovingSounds(Get3D(), 0.0f, 0);
            UpdateAddonNodeSounds(true);
        }
        if (pActor && pActor != pPlayer_2) {
            if (pActor->pCurrentProcess)
                pActor->pCurrentProcess->SetLightingShaderProperty(0);
            RemoveAddonNodes(sp3D->IsNode());
            DeferredDeleter_Add_NiAVObject(sp3D);
        }
        if (QInGameFormFlag(2))
            DetachAllChildRef3D();
        bool bKeepClone = pLoadedData ? pLoadedData->bKeepClone : false;
        if (sp3D->IsNode())
            BSConnectPoint::ChildOrigin::ClearAllOriginData(*sp3D->IsNode());
        sp3D = 0;
        Set3DSimple(0, abQueue3DTasks);
        if (!apObject && data.pObjectReference) {
            if (!(iFormFlags & 0x80000)) {
                if (!bKeepClone)
                    data.pObjectReference->UnClone3D(this);
            } else {
                BSTSingletonSDMBase_pinstanceS_ModelLoader->CancelReference(this);
            }
        }
    } else if (!apObject) {
        Set3DSimple(0, abQueue3DTasks);
        BSTSingletonSDMBase_pinstanceS_ModelLoader->CancelReference(this);
    } else {
        translation = data.Location;
        GetOrientation(rotation);
        fScale = GetScale();
    }

    if (apObject)
        Set3DSimple(apObject, abQueue3DTasks);
    if (!apObject)
        AttachSound(false);
    if (apObject && pParent) {
        apObject->m_kLocal.m_Translate = translation;
        apObject->m_kLocal.m_Rotate = rotation;
        apObject->m_kLocal.m_fScale = fabsf(fScale);
        pParent->AttachChild(apObject, true);
        bhkNPCollisionObject::ResetSim(apObject, true);
        NiUpdateData UpdateData;
        apObject->Update(UpdateData);
    }
    if (apObject) {
        if (data.pObjectReference && data.pObjectReference->cFormType != 0x28)
            apObject->GetFadeNode()->uiUserData = reinterpret_cast<unsigned __int64>(this);
    } else if (GetTeleport() && GetTeleport()->GetTeleportCell()) {
        GetTeleport()->GetTeleportCell()->SetLowestProcessToMiddleLow(false);
    }
}
