#include "MemoryManager.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "NiPointer.h"
#include "NiObject.h"

struct BSMaterialObject
{
    char pad[0x34];
    int iSinglePassFlag;
};
struct BGSMaterialObject
{
    char pad[0x50];
    BSMaterialObject material;
};
class TESWaterForm;

extern __declspec(thread) uint32_t etMemContextS;
extern bool bLoadMarkers_uValue_str;
extern bool bShowMarkersGame_uValue_str;
extern int iNumScaledModelsCloned;

extern const float real_3a83126f;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = saved; }
    uint32_t saved;
};

class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiCloningProcess;
class NiControllerManager;
class NiGeometry;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
struct bhkBlendCollisionObject;
struct bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
struct bhkNiCollisionObject;
struct bhkRigidBody;
class NiAlphaProperty;
class NiUpdateData;
class PerformOpFunc;
class NiAVObject : public NiRefObject
{
  public:
    static void* operator new(size_t blocksize);
    virtual NiRTTI const* GetRTTI() const;
    virtual NiNode const* IsNode() const;
    virtual NiNode* IsNode();
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess&);
    virtual void LoadBinary(NiStream& kStream);
    virtual void LinkObject(NiStream& kStream);
    virtual bool RegisterStreamables(NiStream& kStream);
    virtual void SaveBinary(NiStream& kStream);
    virtual bool IsEqual(NiObject* pkObject);
    virtual void ProcessClone(NiCloningProcess& kCloning);
    virtual unsigned int GetBlockAllocationSize() const;
    virtual void PostLinkObject(NiStream&);
    virtual NiRTTI const* GetStreamableRTTI() const;
    virtual void SetGroup(NiObjectGroup*);
    virtual NiObjectGroup* GetGroup() const;
    virtual NiControllerManager* IsNiControllerManager();
    virtual void unresolved_vfunc_39();
    virtual void UpdateControllers(NiUpdateData& arData);
    virtual void PerformOp(PerformOpFunc& arOperation);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void unresolved_vfunc_44();
    virtual void SetAppCulled(bool bAppCulled);
    char pad10[0xf8];
    unsigned __int64 m_uFlags;
};

class NiNode : public NiAVObject
{
    char pad110[0x30];
};
class BSFadeNode : public NiNode
{
  public:
    BSFadeNode();
    char pad140[0x80];
};

class TESObject : public TESForm
{
  public:
    virtual bool IsBoundAnimObject();
    virtual TESWaterForm* GetWaterType() const;
    virtual bool IsAutoCalc() const;
    virtual void SetAutoCalc(bool);
    virtual void Clone3D(TESObjectREFR*, NiPointer<NiAVObject>&, bool);
    virtual void UnClone3D(TESObjectREFR* apRequester);
    virtual bool IsMarker();
    virtual bool IsOcclusionMarker();
    virtual bool ReplaceModel();
    virtual unsigned int IncRef();
    virtual unsigned int DecRef();
    virtual NiAVObject* LoadGraphics(TESObjectREFR* apRef);
    char const* GetModelFileName(TESObjectREFR* apRef);
    void GetScaledDirectionalMaterialFilename(TESObjectREFR* apRef, char* apScaledDirMaterialFilename,
                                              bool abSinglePass);
    void GetDirectionalMaterialFilename(TESObjectREFR* apRef, char* apDirMaterialFilename, bool abSinglePass);
};
class TESBoundObject : public TESObject
{
};
class TESObjectSTAT : public TESBoundObject
{
  public:
    char pad20[0xb0];
    BGSMaterialObject* pMaterialHolder;
    float fThreshold;
};

struct ModelEntry
{
    char pad00[0x20];
    NiNode* pValue;
};
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* apEntry);
extern void BSResource_EntryQueue_Push_NiNode(void* self, void* apEntry);
struct EntryQueue
{
    char pad00[0x18];
};
struct EntryBucketQueue
{
    EntryQueue Buckets[512];
    volatile unsigned uiStep;
    void Push(ModelEntry* apEntry)
    {
        unsigned step = uiStep + 511;
        BSResource_EntryQueue_Push_NiNode(&Buckets[static_cast<size_t>(step) & 511], apEntry);
    }
};
struct ModelDatabase
{
    char pad[0x88700];
    EntryBucketQueue ReleaseQueue;
};
extern ModelDatabase* BSTSingletonSDMBase_pinstanceS_BSModelDB;
class ModelHandle
{
  public:
    ModelEntry* pEntry;
    ModelHandle() : pEntry(0) {}
    ModelHandle(ModelHandle&& arOther)
    {
        ModelEntry* entry = arOther.pEntry;
        arOther.pEntry = 0;
        pEntry = entry;
    }
    bool operator!=(const ModelHandle& other) const { return pEntry != other.pEntry; }
    ~ModelHandle()
    {
        ModelEntry* entry = pEntry;
        if (entry)
        {
            ModelDatabase* db = BSTSingletonSDMBase_pinstanceS_BSModelDB;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry))
                db->ReleaseQueue.Push(entry);
        }
    }
};
namespace BSModelDB
{
struct DBTraits
{
    struct ArgsType
    {
        int eLODFadeMult;
        unsigned uiLoadLevel;
        bool bPrepareAfterLoad : 1;
        bool bFaceGenModel : 1;
        bool bUseErrorMarker : 1;
        bool bPerformProcess : 1;
        bool bCreateFadeNode : 1;
        bool bLoadTextures : 1;
    };
};
struct HandleListHead
{
    struct HandleList
    {
        ModelHandle hHandle;
        HandleList* pNext;
        // A failed allocation skips construction.
        static void* operator new(size_t size) throw()
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }
        HandleList(ModelHandle& arHandle) : hHandle(static_cast<ModelHandle&&>(arHandle)), pNext(0) {}
    };
    HandleList* pHead;
    __forceinline void Add(ModelHandle& arHandle)
    {
        HandleList* head = pHead;
        HandleList* node = new HandleList(arHandle);
        if (head)
        {
            HandleList* next = head->pNext;
            head->pNext = node;
            node->pNext = next;
        }
        else
        {
            head = node;
        }
        pHead = head;
    }
};
}
struct LOADED_REF_DATA
{
    BSModelDB::HandleListHead HandleList;
};
extern bool BSModelDB_GetCached(char const* apNameText, void* arResult);
extern int BSModelDB_Demand_BSResource(char const* apNameText, void* arResult, void* arArgs);
extern bool TESObjectREFR_IsMarker(TESObjectREFR const* self);
extern float TESObjectREFR_GetScale(TESObjectREFR const* self);
extern void TESObjectREFR_GetTransform(TESObjectREFR const* self, NiTransform& arOutTransform);
extern int BSsprintf_char_uint64(char* apDest, unsigned __int64 auiSize, char const* apFormat, ...);
extern int TES_GetLODMult(TESObject* apObj);

extern bool BSMultiIndexTriShapeUtils_ProcessMultiIndexGeometry(NiNode* apNode, NiTransform const& aObjectWorldTrans, BSMaterialObject* apMaterial,
                          float afThreshold);
extern bool TESForm_GetHiResFirstPerson(TESForm const* self);

static inline bool NearlyOne(float afScale)
{
    if (afScale > 1.0f)
        return !(afScale - 1.0f >= real_3a83126f);
    return !(1.0f - afScale >= real_3a83126f);
}

// src: PC_PDB_2019 0x140323bb0
NiAVObject* TESObject::LoadGraphics(TESObjectREFR* apRef)
{
    ScopedMemoryContext context(100);
    char const* pFilename = GetModelFileName(apRef);
    NiAVObject* pResult = 0;
    ModelHandle modelHandle;
    if (!bLoadMarkers_uValue_str && apRef && TESObjectREFR_IsMarker(apRef) && apRef->data.pObjectReference->cFormType != 0x22)
    {
        if (BSModelDB_GetCached(pFilename, &modelHandle))
        {
            pResult = new BSFadeNode;
            pResult->SetAppCulled(!bShowMarkersGame_uValue_str);
        }
    }
    else
    {
        int eLOD = TES_GetLODMult(this);
        bool bSinglePass = false;
        float fThreshold = 0.0f;
        bool bHasMaterial = false;
        BSMaterialObject* pMaterial = 0;
        TESForm* pBase = apRef ? apRef->data.pObjectReference : 0;
        NiNode* pCached = nullptr;
        if (pBase && pBase->cFormType == 0x24)
        {
            TESObjectSTAT* pBaseMaterial = static_cast<TESObjectSTAT*>(pBase);
            BGSMaterialObject* pHolder = pBaseMaterial->pMaterialHolder;
            bHasMaterial = pHolder != 0;
            pMaterial = pHolder ? &pHolder->material : nullptr;
            fThreshold = pBaseMaterial->fThreshold;
            if (bHasMaterial && pMaterial && pMaterial->iSinglePassFlag != 0)
                bSinglePass = true;
        }
        if (apRef)
        {
            if (!NearlyOne(TESObjectREFR_GetScale(apRef)))
            {
                char pscaledFilename[260];
                const char* name = GetModelFileName(apRef);
                BSsprintf_char_uint64(pscaledFilename, sizeof(pscaledFilename), "%s.%.2f", name,
                              TESObjectREFR_GetScale(apRef));
                if (bHasMaterial)
                {
                    char pscaledDirMaterialFilename[260];
                    GetScaledDirectionalMaterialFilename(apRef, pscaledDirMaterialFilename, bSinglePass);
                    if (BSModelDB_GetCached(pscaledDirMaterialFilename, &modelHandle))
                    {
                        ++iNumScaledModelsCloned;
                        pCached = modelHandle.pEntry->pValue;
                    }
                }
                else if (BSModelDB_GetCached(pscaledFilename, &modelHandle))
                {
                    ++iNumScaledModelsCloned;
                    pCached = modelHandle.pEntry->pValue;
                }
            }
            else if (bHasMaterial)
            {
                char pdirMaterialFilename[260];
                GetDirectionalMaterialFilename(apRef, pdirMaterialFilename, bSinglePass);
                if (BSModelDB_GetCached(pdirMaterialFilename, &modelHandle))
                    pCached = modelHandle.pEntry->pValue;
            }
            if (bHasMaterial && !bSinglePass && pCached)
            {
                NiTransform objtrans;
                objtrans.m_fScale = 1.0f;
                TESObjectREFR_GetTransform(apRef, objtrans);
                BSMultiIndexTriShapeUtils_ProcessMultiIndexGeometry(pCached, objtrans, pMaterial, fThreshold);
            }
        }
        if (pCached)
        {
            // Release the temporary base handle before returning the cached node.
            {
                ModelHandle baseModelHandle;
                if (BSModelDB_GetCached(pFilename, &baseModelHandle))
                {
                    if (baseModelHandle != ModelHandle() && apRef->pLoadedData)
                        apRef->pLoadedData->HandleList.Add(baseModelHandle);
                }
            }
            pResult = pCached;
        }
        else
        {
            BSModelDB::DBTraits::ArgsType args;
            args.eLODFadeMult = eLOD;
            args.uiLoadLevel = 0;
            args.bCreateFadeNode = IsBoundObject();
            args.bPrepareAfterLoad = true;
            args.bFaceGenModel = false;
            args.bUseErrorMarker = true;
            args.bPerformProcess = true;
            args.bLoadTextures = true;
            if (BSModelDB_Demand_BSResource(pFilename, &modelHandle, &args) == 0)
            {
                pResult = modelHandle.pEntry ? modelHandle.pEntry->pValue : pCached;
            }
            else
            {
                pResult = pCached;
            }
        }
    }
    if (apRef && apRef->pLoadedData)
        apRef->pLoadedData->HandleList.Add(modelHandle);
    if (pResult)
    {
        BSFadeNode* pNode = pResult->IsFadeNode();
        if (pNode)
        {
            if (TESForm_GetHiResFirstPerson(this))
                pNode->m_uFlags |= 0x4000000000000ull;
            else
                pNode->m_uFlags &= ~0x4000000000000ull;
        }
    }
    return pResult;
}
