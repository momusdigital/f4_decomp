// Functions of shared/facegen/BSFaceGenManager in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiBound.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "NiExtraData.h"
#include "Setting.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BaseFormComponent.h"
#include "NiObject.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/NiColor.h"
#include "BSNonReentrantSpinLock.h"
#include "NiPointer.h"
#include "NiObjectNET.h"
#include "SEX.h"
#include "shared/BSTAtomicValue.h"
#include "shared/IOTask.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "shared/QueuedFile.h"
#include "types/BSFaceGenModelMeshData.h"
#include "types/BSDynamicTriShape.h"
#include "types/ScrapHeap.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiProperty.h"
#include "types/NiShadeProperty.h"
#include "types/BSShaderMaterial.h"
#include "types/BSFadeNode.h"
#include "types/BSEffectShaderData.h"
#include "types/BSRenderPass.h"
#include "types/BSLightingShaderProperty.h"
#include "types/TESModelTri.h"
#include "types/ACTOR_BASE_DATA.h"
#include "types/BSFaceGenNiNode.h"
#include "types/NiNode.h"
#include "types/BGSHeadPart.h"

// @f4 0x1406788d0  shared/facegen/BSFaceGenManager.cpp:307
namespace ns_BSFaceGenManager_GetFaceGenModel {
enum MEM_CONTEXT
{
};
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

template<class T>
class NiPointer
{
public:
    NiPointer& operator=(T* object)
    {

        if (m_pObject != object) {
            T* old = m_pObject;
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (old)
                old->DecRefCount();
        }

        return *this;
    }

    T* m_pObject;
};

class BSTSmartPointerIntrusiveRefCount;
template<class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};


class BSFaceGenModel;
void NiPointer_BSFaceGenModel_operator_assign_BSFaceGenManager(NiPointer<BSFaceGenModel>*, BSFaceGenModel*);
void* AllocateDefaultAlignedBytes(size_t size);

class BSFaceGenModel : public NiRefObject
{
public:
    BSFaceGenModel();
    BSFaceGenModel(const BSFaceGenModel&);
    virtual ~BSFaceGenModel();
    static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
    bool LoadModel(const char*, const char*, bool, bool, const char*);

    BSTSmartPointer<BSFaceGenModelMeshData> spMeshData;
    BSNonReentrantSpinLock MeshProtect;
};

class BSFaceGenModelMap
{
public:
    char pad[0x40];
    bool GetAt(const char*, NiPointer<BSFaceGenModel>&);
    void SetAt(const char*, BSFaceGenModel*);
};

class BSFaceGenManager
{
public:
    void GetFaceGenModel(const char*, const char*, NiPointer<BSFaceGenModel>&,
                         bool, bool, bool, const char*);
    char pad0[0x34b0];
    BSFaceGenModelMap ModelMap;
};

// src: PC_PDB_2019 0x1406788d0
void BSFaceGenManager::GetFaceGenModel(const char* apNIFFilename, const char* apTRIFilename,
    NiPointer<BSFaceGenModel>& aspModel, bool abAllowCreate, bool abHair,
    bool abHasWrinkleData, const char* apWrinkleMapPath)
{
    AutoMemContext context(static_cast<MEM_CONTEXT>(77), false, 0, 0);
    if (!apNIFFilename)
        return;

    if (ModelMap.GetAt(apNIFFilename, aspModel)) {
        if (aspModel.m_pObject && !aspModel.m_pObject->spMeshData.pPtr && abAllowCreate)
            aspModel.m_pObject->LoadModel(apNIFFilename, apTRIFilename, abHair,
                                         abHasWrinkleData, apWrinkleMapPath);
    } else if (abAllowCreate) {
        BSFaceGenModel model;
        if (model.LoadModel(apNIFFilename, apTRIFilename, abHair, abHasWrinkleData, apWrinkleMapPath)) {
            NiPointer_BSFaceGenModel_operator_assign_BSFaceGenManager(&aspModel, new BSFaceGenModel(model));
            if (apTRIFilename && *apTRIFilename)
                ModelMap.SetAt(apNIFFilename, aspModel.m_pObject);
        } else {
            aspModel = 0;
        }
    }
}
}   // namespace ns_BSFaceGenManager_GetFaceGenModel

// @f4 0x140678e40  shared/facegen/BSFaceGenManager.cpp:364
namespace ns_BSFaceGenManager_RefreshMeshFromBaseMorphExtraData {

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
    static MemoryManager& GetSingleton();

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class CompactingStore
{
public:
    class Accessor
    {
    public:
        Accessor();
        ~Accessor();

    private:
        CompactingStore* store;
        void* block;
    };
};

class NiObjectNET
{
public:
    NiExtraData* GetExtraData(const BSFixedString& name) const;
    virtual ~NiObjectNET();
    virtual void DeleteThis();
    virtual const void* GetRTTI() const;
    virtual void* IsNode();
    virtual const void* IsNode() const;
    virtual void* IsSwitchNode();
    virtual void* IsMultiBoundNode();
    virtual void* IsGeometry();
    virtual void* IsTriShape();
    virtual void* IsSegmentedTriShape();
    virtual void* IsBSTriShape();
    virtual BSDynamicTriShape* IsBSDynamicTriShape();
};

class BSGeometry : public NiObjectNET
{
public:
    uint64_t GetVertexDesc() const;
};

class BSTriShape : public BSGeometry
{
private:
    unsigned char geometryState[0x15c];

public:
    unsigned short vertexCount;
};


class BSFaceGenBaseMorphExtraData : public NiExtraData
{
public:
    NiPoint3* AccessBaseVerts(CompactingStore::Accessor& access) const;
};

extern "C" BSFixedString BSFaceGenBaseMorphExtraData_sTag;  // src: face morph extra-data key

class BSFaceGenManager
{
public:
    void RefreshMeshFromBaseMorphExtraData(BSTriShape* shape);
};

// src: PC_PDB_2019 0x140678e40
void BSFaceGenManager::RefreshMeshFromBaseMorphExtraData(BSTriShape* apGeom)
{
    BSDynamicTriShape* dynamicShape = apGeom->IsBSDynamicTriShape();
    const BSFaceGenBaseMorphExtraData* morph =
        static_cast<const BSFaceGenBaseMorphExtraData*>(apGeom->GetExtraData(BSFaceGenBaseMorphExtraData_sTag));
    if (dynamicShape && morph) {
        CompactingStore::Accessor bvaccess;
        NiPoint3* positions = morph->AccessBaseVerts(bvaccess);
        const uint64_t eyeDataFlags = 0x4010000000000000ULL;
        if (dynamicShape->GetVertexDesc() & eyeDataFlags) {
            const unsigned int vertexCount = apGeom->vertexCount;
            float* eyeData = static_cast<float*>(
                MemoryManager::GetSingleton().GetThreadScrapHeap()->Allocate(vertexCount * sizeof(float), 8));
            memset(eyeData, 0, apGeom->vertexCount * sizeof(float));
            dynamicShape->UpdateDynamicPositionsEyeData(positions, eyeData, false);
            MemoryManager::GetSingleton().GetThreadScrapHeap()->Deallocate(eyeData);
        } else {
            dynamicShape->UpdateDynamicPositions(positions, false);
        }
    }
}
}   // namespace ns_BSFaceGenManager_RefreshMeshFromBaseMorphExtraData

// @f4 0x1406792d0  shared/facegen/BSFaceGenManager.cpp:499
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSFaceGenManager_OverrideHeadPartTextures {
#define BSFIXEDSTRING_SPECIAL_MEMBERS


class NiTexture : public NiObject
{
public:
    BSFixedString m_kName;
};




class BSShaderProperty : public NiShadeProperty
{
public:
    enum TextureTypeEnum : int {};

    class RenderPassArray
    {
    public:
        BSRenderPass* uiUnknown00; // meaning unknown
    };

    float fAlpha;
    int iLastRenderPassState;
    uint64_t ulFlags;
    RenderPassArray kRenderPassList;
    RenderPassArray kDebugRenderPassList;
    BSFadeNode* pFadeNode;
    BSEffectShaderData* pEffectData;
    BSShaderMaterial* pMaterial;
};

class BSTextureSet : public NiObject
{
public:
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual29();
    virtual void UnknownVirtual2A();
    virtual void UnknownVirtual2B();
    virtual void SetTextureFilename(BSShaderProperty::TextureTypeEnum aeType, const char* apFilename);
};


class BSLightingShaderMaterialBase : public BSShaderMaterial
{
public:
    NiColor kSpecularColor;

    // The constructor and CopyMembers establish the texture-pointer fields.
    NiPointer<NiTexture> spDiffuseTexture;
    NiPointer<NiTexture> spNormalTexture;
    NiPointer<NiTexture> spRimSoftLightingTexture;
    NiPointer<NiTexture> spSmoothnessSpecMaskTexture;
    NiPointer<NiTexture> spLookupTexture;
    unsigned int eTextureClampMode;
    NiPointer<BSTextureSet> spTextureSet;

    // CopyMembers and SaveBinary establish the remaining material values.
    float fMaterialAlpha;
    float fRefractionPower;
    float fSmoothness;
    float fSpecularColorScale;
    float fFresnelPower;
    float fWetnessControl_SpecScale;
    float fWetnessControl_SpecPowerScale;
    float fWetnessControl_SpecMin;
    float fWetnessControl_EnvMapScale;
    float fWetnessControl_FresnelPower;
    float fWetnessControl_Metalness;
    float fSubSurfaceLightRolloff;
    float fRimLightPower;
    float fBackLightPower;
    float fLookupScale;
};

class BSLightingShaderMaterialEnvmap : public BSLightingShaderMaterialBase
{
public:
    NiPointer<NiTexture> spUnknownC0; // meaning unknown
};


class TESTexture : public BaseFormComponent
{
public:
    BSFixedString kUnknown08; // meaning unknown
};

class BGSTextureSet
{
public:
    enum TexType : int {};

    TESTexture* GetTESTexture(TexType aeType);
};

class TES
{
public:
    void CreateTextureImage(const char*, NiPointer<NiTexture>&, bool, bool, bool);
};

extern TES* tes;
extern NiTexture* BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject;
extern NiTexture* BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
extern NiTexture* BSGraphics_gState_pDefaultTextureBlack_m_pObject;

class BSFaceGenManager
{
public:
    void OverrideHeadPartTextures(BGSTextureSet* apTexSet, BSLightingShaderProperty* apLightingShaderProp,
                                  unsigned int auiWhich, bool abForceDefault);
};

// src: PC_PDB_2019 0x1406792d0
void BSFaceGenManager::OverrideHeadPartTextures(BGSTextureSet* apTexSet, BSLightingShaderProperty* apLightingShaderProp,
                                                unsigned int auiWhich, bool abForceDefault)
{
    BSLightingShaderMaterialBase* pMaterial = static_cast<BSLightingShaderMaterialBase*>(apLightingShaderProp->pMaterial);
    NiPointer<NiTexture> sptex;

    for (unsigned int uiIndex = 0; uiIndex < 8; ++uiIndex)
    {
        if (auiWhich != static_cast<unsigned int>(-1) && auiWhich != uiIndex)
            continue;

        bool bTextureCreated = false;
        TESTexture* pSource = apTexSet->GetTESTexture(static_cast<BGSTextureSet::TexType>(uiIndex));
        if (pSource)
        {
            const BSFixedString& rName = pSource->kUnknown08;
            if (rName.QLength())
            {
                BSFixedString texname(rName.QString());
                tes->CreateTextureImage(texname.QString(), sptex, true, true, false);
                if (sptex)
                {
                    bTextureCreated = true;
                    sptex->m_kName = texname;

                    switch (uiIndex)
                    {
                    case 0:
                    {
                        BSTextureSet* pTextureSet = pMaterial->spTextureSet; // Q14: Load the texture set before the string call.
                        const char* pFilename = rName.QString(); // Q14: Resolve the filename before loading the virtual dispatch pointer.
                        pTextureSet->SetTextureFilename(static_cast<BSShaderProperty::TextureTypeEnum>(0), pFilename);
                        pMaterial->spDiffuseTexture = sptex;
                        break;
                    }
                    case 1:
                    {
                        BSTextureSet* pTextureSet = pMaterial->spTextureSet; // Q14: Load the texture set before the string call.
                        const char* pFilename = rName.QString(); // Q14: Resolve the filename before loading the virtual dispatch pointer.
                        pTextureSet->SetTextureFilename(static_cast<BSShaderProperty::TextureTypeEnum>(1), pFilename);
                        pMaterial->spNormalTexture = sptex;
                        break;
                    }
                    case 5:
                    {
                        BSTextureSet* pTextureSet = pMaterial->spTextureSet; // Q14: Load the texture set before the string call.
                        const char* pFilename = rName.QString(); // Q14: Resolve the filename before loading the virtual dispatch pointer.
                        pTextureSet->SetTextureFilename(static_cast<BSShaderProperty::TextureTypeEnum>(5), pFilename);
                        static_cast<BSLightingShaderMaterialEnvmap*>(pMaterial)->spUnknownC0 = sptex;
                        break;
                    }
                    case 7:
                    {
                        BSTextureSet* pTextureSet = pMaterial->spTextureSet; // Q14: Load the texture set before the string call.
                        const char* pFilename = rName.QString(); // Q14: Resolve the filename before loading the virtual dispatch pointer.
                        pTextureSet->SetTextureFilename(static_cast<BSShaderProperty::TextureTypeEnum>(7), pFilename);
                        pMaterial->spSmoothnessSpecMaskTexture = sptex;
                        break;
                    }
                    }
                }
            }
        }

        if (!bTextureCreated && abForceDefault)
        {
            switch (uiIndex)
            {
            case 0:
                if (!pMaterial->spDiffuseTexture)
                    pMaterial->spDiffuseTexture = BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject;
                break;
            case 1:
                if (!pMaterial->spNormalTexture)
                    pMaterial->spNormalTexture = BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
                break;
            case 7:
                if (!pMaterial->spSmoothnessSpecMaskTexture)
                    pMaterial->spSmoothnessSpecMaskTexture = BSGraphics_gState_pDefaultTextureBlack_m_pObject;
                break;
            }
        }
    }
}
}   // namespace ns_BSFaceGenManager_OverrideHeadPartTextures
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x1406795c0  shared/facegen/BSFaceGenManager.cpp:597
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSFaceGenManager_QueueHeadParts {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
class QueuedFile {
public:
  virtual ~QueuedFile();
  char taskState[7];
  unsigned char priority;
  char queueLinks[0x20];
  long refCount;
  void IncRefCount() { _InterlockedIncrement(&refCount); }
  void DecRefCount() {
    unsigned remaining = _InterlockedDecrement(&refCount);
    if (!remaining)
      delete this;
  }
};
template <class T> struct BSTSmartPointerGamebryoRefCount;
template <class T, template <class> class Policy = BSTSmartPointerGamebryoRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  explicit BSTSmartPointer(T *value = 0) : ptr(value) {
    if (value)
      value->IncRefCount();
  }
  operator T *() const { return ptr; }
  ~BSTSmartPointer() {
    T *old = ptr;
    if (old)
      old->DecRefCount();
  }
  void Set(T *value) {
    if (value != ptr) {
      T *old = ptr;
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->DecRefCount();
    }
  }
};

enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_DEFAULT };
extern void QueuedFile_QueueMe(QueuedFile *self);
extern __declspec(thread) unsigned ModelLoader_uiTextureLoadLevel;
namespace BSTextureDB {
class QueuedHandles : public QueuedFile {
  char handles[0xd0 - sizeof(QueuedFile)];

public:
  QueuedHandles(IO_TASK_PRIORITY, QueuedFile *);
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
} // namespace BSTextureDB
template <class T> class BSAutoQueuedResourceCollection {
public:
  BSTSmartPointer<T> spCollection;
  QueuedFile *pParent;
  IO_TASK_PRIORITY ePriority;
  BSAutoQueuedResourceCollection(IO_TASK_PRIORITY priority, QueuedFile *parent)
      : pParent(parent), ePriority(priority) {}
  virtual ~BSAutoQueuedResourceCollection() {
    if (spCollection.ptr)
      QueuedFile_QueueMe(spCollection.ptr);
  }
  // The inline request uses the held pointer directly after lazy allocation.
  T *operator->() {
    if (!spCollection.ptr)
      spCollection.Set(new T(ePriority, pParent));
    return spCollection.ptr;
  }
};

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned context) : previous(etMemContextS) {
    etMemContextS = context;
  }
  ~MemoryContext() { etMemContextS = previous; }
};
namespace TESModelDB {
class TESQueuedHandles : public QueuedFile {};
} // namespace TESModelDB
namespace BSFaceGenDB {
namespace TRI {
class QueuedHandles : public QueuedFile {};
} // namespace TRI
} // namespace BSFaceGenDB

struct TESModel {
  void *vtable;
  BSFixedString model;
  char modelData[0x20];
};
struct BSTextureSet {
  struct Dispatch {
    void *inherited[40];
    const BSFixedString &(*GetTextureFilename)(const BSTextureSet *, int);
  } *vtable;
  const BSFixedString &GetTextureFilename(int slot) const {
    return vtable->GetTextureFilename(this, slot);
  }
};
class TESBoundObject : public TESForm {
  char boundObject[0x48];
};
struct BGSTextureSet : TESBoundObject, BSTextureSet {};
struct BGSHeadPart : TESForm {
  char fullName[16];
  TESModel model;
  char materialSwap[16];
  signed char cFlags;
  bool TestFlag(unsigned bit) const {
    return (static_cast<unsigned>(cFlags) >> bit) & 1;
  }
  int eType;
  char extraParts[24];
  BGSTextureSet *pTextureSet;
  TESModel ChargenModel;
  TESModelTri MorphsA[3];
};
struct FaceRelatedData {
  char morphData[0x60];
  BSFixedString WrinkleMapPath;
};
struct TESRace {
  char raceData[0x698];
  FaceRelatedData *faceRelatedData[2];
};
struct HeadRelatedData {
  void *hairColor, *facialHairColor;
  BGSTextureSet *faceDetails;
};
class TESActorBase : public TESForm {
  char actorBase[0x198];
};
class TESNPC : public TESActorBase {
public:
  TESRace *race;
  char appearance[0x88];
  HeadRelatedData *headRelatedData;
  char combatStyleAndData[0x20];
  TESNPC *faceNPC;
};
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};
namespace BSFaceGenDB {
namespace TRI {
struct DBTraits {
  struct ArgsType {
    BSFixedString WrinkleMapPath;
    unsigned uiBaseVertexCount;
    bool bHair, bOverrideBaseVertexCount;
    bool bHasWrinkleData;
  };
};
} // namespace TRI
} // namespace BSFaceGenDB
typedef BSFaceGenDB::TRI::DBTraits::ArgsType TRIArgs;
extern bool BSFaceGenManager_CheckNPCUsesPreCalcFace(TESNPC *);
extern void BGSTextureSet_QueueTextureSet(const BGSTextureSet *, IO_TASK_PRIORITY, QueuedFile *,
                          bool);
extern void TESNPC_GenerateFlattenedHeadPartArray(const TESNPC *, BSScrapArray<BGSHeadPart *> &);
extern void
TESModel_QueueTextures(const TESModel *,
              BSAutoQueuedResourceCollection<BSTextureDB::QueuedHandles> &,
              unsigned);
extern const BSTSmartPointer<TESModelDB::TESQueuedHandles> &
BSAutoQueuedResourceCollection_operator_arrow_TESModelDB(BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles> *);
namespace BSModelDB { struct DBTraits { struct ArgsType; }; }
extern void TESModelDB_TESQueuedHandles_AddRequest(TESModelDB::TESQueuedHandles *, TESModel *,
                          const BSModelDB::DBTraits::ArgsType &);
extern BGSTextureSet *TESNPC_GetBodyTextureSet(const TESNPC *);
extern const BSTSmartPointer<BSTextureDB::QueuedHandles> &
BSAutoQueuedResourceCollection_BSTextureDB_QueuedHandles_operator_arrow(BSAutoQueuedResourceCollection<BSTextureDB::QueuedHandles> *);
extern void BSTextureDB_QueuedHandles_AddRequest_char(BSTextureDB::QueuedHandles *, const char *, bool,
                          bool, unsigned, bool, bool, bool);
extern SEX TESActorBase_GetSex(const TESActorBase *);
extern const BSTSmartPointer<BSFaceGenDB::TRI::QueuedHandles> &
BSAutoQueuedResourceCollection_operator_arrow_BSFaceGenDB(BSAutoQueuedResourceCollection<BSFaceGenDB::TRI::QueuedHandles> *);
extern void BSFaceGenDB_TRI_QueuedHandles_AddRequest(BSFaceGenDB::TRI::QueuedHandles *, TESModelTri *,
                          const TRIArgs &);
extern int BSsprintf_char_uint64(char *, size_t, const char *, ...);
extern bool BSFaceGenManager_bUseFaceGenPreprocessedHeads_uValue_str;
extern const BSModelDB::DBTraits::ArgsType HeadModelArgs;
extern const char *pprefix, *psuffixes[];
class BSFaceGenManager {
public:
  void QueueHeadParts(TESNPC *, IO_TASK_PRIORITY, QueuedFile *);
};

// src: PC_PDB_2019 0x1406795c0
void BSFaceGenManager::QueueHeadParts(TESNPC *apNPC,
                                      IO_TASK_PRIORITY aePriority,
                                      QueuedFile *apParent) {
  MemoryContext context(0x4d);
  BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles> queuedModels(
      aePriority, apParent);
  BSAutoQueuedResourceCollection<BSTextureDB::QueuedHandles> queuedTextures(
      aePriority, apParent);
  BSAutoQueuedResourceCollection<BSFaceGenDB::TRI::QueuedHandles> queuedTRI(
      aePriority, apParent);
  unsigned loadLevel = ModelLoader_uiTextureLoadLevel;
  bool queueMeshes = !BSFaceGenManager_bUseFaceGenPreprocessedHeads_uValue_str || !BSFaceGenManager_CheckNPCUsesPreCalcFace(apNPC);
  if (apNPC->headRelatedData && apNPC->headRelatedData->faceDetails)
    BGSTextureSet_QueueTextureSet(apNPC->headRelatedData->faceDetails, aePriority, apParent,
                  true);
  BSScrapArray<BGSHeadPart *> headparts;
  TESNPC_GenerateFlattenedHeadPartArray(apNPC, headparts);
  for (unsigned i = 0; i < headparts.size; ++i) {
    BGSHeadPart *part = headparts[i];
    if (!part || !part->model.model.QLength())
      continue;
    TESModel_QueueTextures(&part->model, queuedTextures, loadLevel);
    if (queueMeshes)
      TESModelDB_TESQueuedHandles_AddRequest(BSAutoQueuedResourceCollection_operator_arrow_TESModelDB(&queuedModels), &part->model, HeadModelArgs);
    BGSTextureSet *set = part->pTextureSet;
    if (part->TestFlag(5))
      set = TESNPC_GetBodyTextureSet(apNPC);
    if (!set)
      continue;
    const BSFixedString *filename = &set->GetTextureFilename(0);
    if (filename->QLength()) {
      unsigned level = ModelLoader_uiTextureLoadLevel;
      BSTextureDB::QueuedHandles *textures = BSAutoQueuedResourceCollection_BSTextureDB_QueuedHandles_operator_arrow(&queuedTextures);
      BSTextureDB_QueuedHandles_AddRequest_char(textures, filename->QString(), true, false, level,
                    false, true, true);
      filename = &set->GetTextureFilename(1);
      if (filename->QLength()) {
        level = ModelLoader_uiTextureLoadLevel;
        textures = BSAutoQueuedResourceCollection_BSTextureDB_QueuedHandles_operator_arrow(&queuedTextures);
        BSTextureDB_QueuedHandles_AddRequest_char(textures, filename->QString(), true, false, level,
                      false, false, true);
      }
    }
    TRIArgs md;
    // Q14: Read the texture dispatch table before initializing the request fields.
    const BSTextureSet::Dispatch *dispatch = set->vtable;
    md.uiBaseVertexCount = 0;
    md.bHair = false;
    md.bOverrideBaseVertexCount = false;
    md.bHasWrinkleData = false;
    if (dispatch->GetTextureFilename(set, 5).QLength() && part->eType == ::BGSHeadPart::HeadPartFace) {
      md.bHasWrinkleData = true;
      TESRace *race = apNPC->race;
      if (race) {
        FaceRelatedData *face = race->faceRelatedData[TESActorBase_GetSex(apNPC)];
        md.WrinkleMapPath = face ? face->WrinkleMapPath.QString() : 0;
      }
    }
    BSFaceGenDB_TRI_QueuedHandles_AddRequest(BSAutoQueuedResourceCollection_operator_arrow_BSFaceGenDB(&queuedTRI), &part->MorphsA[1], md);
  }
  if (!queueMeshes) {
    TESNPC *faceNPC = apNPC;
    for (TESNPC *next = faceNPC->faceNPC; next; next = next->faceNPC)
      faceNPC = next;
    for (unsigned i = 0; i < 3; ++i) {
      char path[260];
      BSsprintf_char_uint64(path, sizeof(path), "%s\\%08X%s", pprefix,
                    faceNPC->iFormID, psuffixes[i]);
      unsigned level = ModelLoader_uiTextureLoadLevel;
      BSTextureDB_QueuedHandles_AddRequest_char(queuedTextures.operator->(), path, false, false, level,
                    false, i == 0, true);
    }
  }
}
}   // namespace ns_BSFaceGenManager_QueueHeadParts
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14067adc0  shared/facegen/BSFaceGenManager.cpp:1354
namespace ns_BSFaceGenPendingHeadData_Attach_TESObjectREFR {
class TESObjectREFR; class TESNPC; class TESRace; class TESBoundObject; class Actor;
class NiNode; class BSFaceGenNiNode; class NiCamera; class NiTimeController;
class NiExtraDataContainer; class AIProcess; class QueuedFile; class BSFaceGenPendingHeadData;
namespace BSStringPool { class Entry; }
struct BSTSmartPointerIntrusiveRefCount {};
template<class T,class Policy> class BSTSmartPointer { public: T *pObject; };

// src: PC_PDB_2019 NiPointer<T>, 8B; this function only default constructs borrowed output wrappers.
template<class T> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer &operator=(T *next)
    {
        T *old=m_pObject;
        if (old != next)
        {
            if (next) next->IncRefCount();
            m_pObject=next;
            if (old) old->DecRefCount();
        }
        return *this;
    }
    T *operator->() const { return m_pObject; }
    operator T *() const { return m_pObject; }
    T *m_pObject;
};
// src: PC_PDB_2019 BSUntypedPointerHandle<21,5>, BSPointerHandle<TESObjectREFR,...>.
template<unsigned int IndexBits,unsigned int AgeBits> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    unsigned int iBits;
};
template<class T,class Base=BSUntypedPointerHandle<21,5> > class BSPointerHandle : public Base
{
public:
    BSPointerHandle() : Base() {}
    BSPointerHandle(const BSPointerHandle &rhs) : Base(rhs) {}
};
// src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry.
template<class Handle> class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21,5> > {};
extern HandleManager::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template<class T,class Manager> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T,BSUntypedPointerHandle<21,5> > &,NiPointer<T> &);
    static void Destroy(const BSPointerHandle<T,BSUntypedPointerHandle<21,5> > &);
};

// src: PC_PDB_2019 IOTask/QueuedFile. Attach only uses the derived fields beyond this prefix.
enum BS_TASK_STATE : int {};
enum MEM_CONTEXT : int {};
class QueuedChildren;
class QueuedFile : public IOTask
{
public:
    MEM_CONTEXT eContext;
    NiPointer<QueuedFile> spParent;
    QueuedChildren *pChildren;
    volatile unsigned int uiState;
};

class NiUpdateData
{
public:
    NiUpdateData(float time=0.0f) : fTime(time),pCamera(0),Flags(0),RenderObjects(0),FadeNodeDepth(0) {}
    float fTime;
    NiCamera *pCamera;
    unsigned int Flags,RenderObjects,FadeNodeDepth;
};
template<class T,class Owner> class NiTFlags
{
public:
    T value;
};
class NiAVObject : public NiObjectNET
{
public:
    void Update(NiUpdateData &);
    NiNode *m_pkParent;
    unsigned char unusedLocalAndWorldTransforms[128];
    NiBound m_kWorldBound;
    unsigned char unusedPreviousWorldAndCollision[72];
    NiTFlags<unsigned __int64,NiAVObject> m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType,cMeshLODFadingLevel,ucCurrentMeshLODLevel,ucPreviousMeshLODLevel;
};
template<class T> class NiTNewInterface;
template<class T,class Allocator> class NiTArray
{
public:
    virtual ~NiTArray();
    T &operator[](unsigned int i) { return m_pBase[i]; }
    T *m_pBase;
    unsigned short m_usMaxSize,m_usSize,m_usESize,m_usGrowBy;
};
template<class T> class NiTObjectArray : public NiTArray<T,NiTNewInterface<T> > {};
class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    BSTAtomicValue<unsigned int> DirtyState;
    float fMeshLODFadeAmount;
};
// Only the used NiNode prefix is declared; no BSFaceGenNiNode allocation occurs here.
class BSFaceGenNiNode : public NiNode {};

class TESFileArray;
class TESFileContainer { public: const TESFileArray *pArray; };
class BaseFormComponent { public: virtual ~BaseFormComponent(); };
class TESForm : public BaseFormComponent
{
public:
    void SetTemporary();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags,iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
// src: PC_PDB_2019 TESObjectREFR. Used primary vslots confirmed against the owned Actor vtable.
class TESObjectREFR : public TESForm,public BSHandleRefObject
{
public:
    static void *operator new(size_t);
    BSPointerHandle<TESObjectREFR> GetHandle();
    virtual void UnusedPrimarySlot001();
    virtual void UnusedPrimarySlot002();
    virtual void UnusedPrimarySlot003();
    virtual void UnusedPrimarySlot004();
    virtual void UnusedPrimarySlot005();
    virtual void UnusedPrimarySlot006();
    virtual void UnusedPrimarySlot007();
    virtual void UnusedPrimarySlot008();
    virtual void UnusedPrimarySlot009();
    virtual void UnusedPrimarySlot010();
    virtual void UnusedPrimarySlot011();
    virtual void UnusedPrimarySlot012();
    virtual void UnusedPrimarySlot013();
    virtual void UnusedPrimarySlot014();
    virtual void UnusedPrimarySlot015();
    virtual void UnusedPrimarySlot016();
    virtual void UnusedPrimarySlot017();
    virtual void UnusedPrimarySlot018();
    virtual void UnusedPrimarySlot019();
    virtual void UnusedPrimarySlot020();
    virtual void UnusedPrimarySlot021();
    virtual void UnusedPrimarySlot022();
    virtual void UnusedPrimarySlot023();
    virtual void UnusedPrimarySlot024();
    virtual void UnusedPrimarySlot025();
    virtual void UnusedPrimarySlot026();
    virtual void UnusedPrimarySlot027();
    virtual void UnusedPrimarySlot028();
    virtual void UnusedPrimarySlot029();
    virtual void UnusedPrimarySlot030();
    virtual void UnusedPrimarySlot031();
    virtual void UnusedPrimarySlot032();
    virtual void UnusedPrimarySlot033();
    virtual void UnusedPrimarySlot034();
    virtual void UnusedPrimarySlot035();
    virtual void UnusedPrimarySlot036();
    virtual void UnusedPrimarySlot037();
    virtual void UnusedPrimarySlot038();
    virtual void UnusedPrimarySlot039();
    virtual void UnusedPrimarySlot040();
    virtual void UnusedPrimarySlot041();
    virtual void UnusedPrimarySlot042();
    virtual void UnusedPrimarySlot043();
    virtual void UnusedPrimarySlot044();
    virtual void UnusedPrimarySlot045();
    virtual void UnusedPrimarySlot046();
    virtual void UnusedPrimarySlot047();
    virtual void UnusedPrimarySlot048();
    virtual void UnusedPrimarySlot049();
    virtual void UnusedPrimarySlot050();
    virtual void UnusedPrimarySlot051();
    virtual void UnusedPrimarySlot052();
    virtual void UnusedPrimarySlot053();
    virtual void UnusedPrimarySlot054();
    virtual void UnusedPrimarySlot055();
    virtual void UnusedPrimarySlot056();
    virtual void UnusedPrimarySlot057();
    virtual void UnusedPrimarySlot058();
    virtual void UnusedPrimarySlot059();
    virtual void UnusedPrimarySlot060();
    virtual void UnusedPrimarySlot061();
    virtual void UnusedPrimarySlot062();
    virtual void UnusedPrimarySlot063();
    virtual void UnusedPrimarySlot064();
    virtual void UnusedPrimarySlot065();
    virtual void UnusedPrimarySlot066();
    virtual void UnusedPrimarySlot067();
    virtual void UnusedPrimarySlot068();
    virtual void UnusedPrimarySlot069();
    virtual void UnusedPrimarySlot070();
    virtual void UnusedPrimarySlot071();
    virtual void UnusedPrimarySlot072();
    virtual void UnusedPrimarySlot073();
    virtual void UnusedPrimarySlot074();
    virtual void UnusedPrimarySlot075();
    virtual void UnusedPrimarySlot076();
    virtual void UnusedPrimarySlot077();
    virtual void UnusedPrimarySlot078();
    virtual void UnusedPrimarySlot079();
    virtual void UnusedPrimarySlot080();
    virtual void UnusedPrimarySlot081();
    virtual void UnusedPrimarySlot082();
    virtual void UnusedPrimarySlot083();
    virtual void UnusedPrimarySlot084();
    virtual void UnusedPrimarySlot085();
    virtual void UnusedPrimarySlot086();
    virtual void UnusedPrimarySlot087();
    virtual void UnusedPrimarySlot088();
    virtual void UnusedPrimarySlot089();
    virtual void UnusedPrimarySlot090();
    virtual void UnusedPrimarySlot091();
    virtual void UnusedPrimarySlot092();
    virtual void UnusedPrimarySlot093();
    virtual void UnusedPrimarySlot094();
    virtual void UnusedPrimarySlot095();
    virtual void UnusedPrimarySlot096();
    virtual void UnusedPrimarySlot097();
    virtual void UnusedPrimarySlot098();
    virtual void UnusedPrimarySlot099();
    virtual void UnusedPrimarySlot100();
    virtual void UnusedPrimarySlot101();
    virtual void UnusedPrimarySlot102();
    virtual void UnusedPrimarySlot103();
    virtual void UnusedPrimarySlot104();
    virtual void UnusedPrimarySlot105();
    virtual void UnusedPrimarySlot106();
    virtual void UnusedPrimarySlot107();
    virtual void UnusedPrimarySlot108();
    virtual void UnusedPrimarySlot109();
    virtual void UnusedPrimarySlot110();
    virtual void UnusedPrimarySlot111();
    virtual void UnusedPrimarySlot112();
    virtual void UnusedPrimarySlot113();
    virtual void UnusedPrimarySlot114();
    virtual void UnusedPrimarySlot115();
    virtual void UnusedPrimarySlot116();
    virtual void UnusedPrimarySlot117();
    virtual void UnusedPrimarySlot118();
    virtual void UnusedPrimarySlot119();
    virtual void UnusedPrimarySlot120();
    virtual void UnusedPrimarySlot121();
    virtual void UnusedPrimarySlot122();
    virtual void UnusedPrimarySlot123();
    virtual void UnusedPrimarySlot124();
    virtual void UnusedPrimarySlot125();
    virtual void UnusedPrimarySlot126();
    virtual void UnusedPrimarySlot127();
    virtual void UnusedPrimarySlot128();
    virtual void UnusedPrimarySlot129();
    virtual void UnusedPrimarySlot130();
    virtual void UnusedPrimarySlot131();
    virtual void UnusedPrimarySlot132();
    virtual void UnusedPrimarySlot133();
    virtual NiAVObject *Load3D(bool);
    virtual void UnusedPrimarySlot135();
    virtual void Set3D(NiAVObject *,bool);
    virtual void UnusedPrimarySlot137();
    virtual void UnusedPrimarySlot138();
    virtual NiAVObject *Get3D() const;
    virtual NiAVObject *Get3D(bool) const;
    virtual void UnusedPrimarySlot141();
    virtual void UnusedPrimarySlot142();
    virtual void UnusedPrimarySlot143();
    virtual void UnusedPrimarySlot144();
    virtual void UnusedPrimarySlot145();
    virtual void UnusedPrimarySlot146();
    virtual void UnusedPrimarySlot147();
    virtual void UnusedPrimarySlot148();
    virtual void UnusedPrimarySlot149();
    virtual void UnusedPrimarySlot150();
    virtual void UnusedPrimarySlot151();
    virtual void OnHeadInitialized();
    virtual void UnusedPrimarySlot153();
    virtual void UnusedPrimarySlot154();
    virtual void UnusedPrimarySlot155();
    virtual void UnusedPrimarySlot156();
    virtual void UnusedPrimarySlot157();
    virtual void UnusedPrimarySlot158();
    virtual void UnusedPrimarySlot159();
    virtual void UnusedPrimarySlot160();
    virtual void UnusedPrimarySlot161();
    virtual void UnusedPrimarySlot162();
    virtual void UnusedPrimarySlot163();
    virtual void UnusedPrimarySlot164();
    virtual void UnusedPrimarySlot165();
    virtual void UnusedPrimarySlot166();
    virtual void UnusedPrimarySlot167();
    virtual void UnusedPrimarySlot168();
    virtual void UnusedPrimarySlot169();
    virtual void SetObjectReference(TESBoundObject *);
    // Remaining event sinks/components and fields are unused; the reference prefix is 272B.
    unsigned char unusedReferenceTail[224];
};

// src: PC_PDB_2019 TESActorBase/TESNPC used prefixes. Unused components retain their measured byte ranges.
class TESBoundObject : public TESForm {};
class TESActorBase : public TESBoundObject
{
public:
    unsigned char unusedBoundObjectAndComponentPrefix[80];
    ACTOR_BASE_DATA actorData;
    unsigned char unusedActorBaseComponents[300];
    bool TestActorBaseFlag(unsigned int bit) const
    { return ((static_cast<unsigned int>(actorData.iActorBaseFlags) >> bit) & 1) != 0; }
};
struct RACE_DATA
{
    unsigned char unusedRacePrefix[88];
    unsigned int uiFlags2;
    unsigned char unusedRaceTail[164];
    bool TestFlag2(unsigned int bit) const { return ((uiFlags2 >> bit) & 1) != 0; }
};
class TESRace : public TESForm
{
public:
    unsigned char unusedRaceComponents[352];
    RACE_DATA Data;
};
class TESRaceForm : public BaseFormComponent { public: TESRace *pFormRace; };
struct BSTDefaultScatterTable;
template<class K,class V,class Traits> class BSTHashMap;
class TESNPC : public TESActorBase,public TESRaceForm
{
public:
    void ScaleFaceBones(NiAVObject *,bool) const;
    void ScaleSkinBones(BSPointerHandle<TESObjectREFR>,NiAVObject *,const NiPoint3 *) const;
    void BakeChargenMorphs(NiNode *,NiNode *,const BSTHashMap<BSFixedString,NiPoint3,BSTDefaultScatterTable> *);
    const TESNPC *GetRootFaceNPC() const; // Proper PDB name currently absent from shared bindings.
    unsigned char unusedNPCComponentsAndTail[328];
};
class AIProcess { public: void ClearAll3DUpdateFlags(); };
// src: PC_PDB_2019 resource entry/queue/handle layouts. Stream smart-pointer representation only is used.
namespace BSModelDB { struct DBTraits; }
namespace BSResource
{
    class Stream;
    struct FileID { unsigned int uiFile,uiExt; };
    struct ID : public FileID { unsigned int uiDir; };
    struct EntryBase
    {
        ID NameID;
        BSTAtomicValue<volatile unsigned int> Ctrl;
        BSTSmartPointer<Stream,BSTSmartPointerIntrusiveRefCount> pStream;
    };
    struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase *); };
    template<class Traits> class EntryDB;
    template<class Traits,class Database> struct EntryDBTraits { struct CArgs; };
    template<class Resource,class Args> class Entry : public EntryBase
    {
    public:
        Entry *pNext;
        Resource Data;
        unsigned int UserFlags;
    };
    template<class EntryType> struct EntryQueue
    {
        void Push(EntryType *);
        BSNonReentrantSpinLock Lock;
        EntryType *pHead,**ppTail;
    };
    template<class EntryType,unsigned int N> struct EntryBucketQueue
    {
        EntryQueue<EntryType> Buckets[N];
        volatile unsigned int uiStep;
        void Push(EntryType *apEntry,unsigned int auiStepDelay)
        {
            auiStepDelay += uiStep;
            auiStepDelay %= N;
            Buckets[auiStepDelay].Push(apEntry);
        }
    };
    template<class Traits> class EntryDB
    {
    public:
        typedef Entry<NiPointer<NiNode>,typename EntryDBTraits<Traits,EntryDB<Traits> >::CArgs> EntryType;
        static EntryDB *GetSingleton();
        // IEntryDB + EntryDBBase's cache/streamer prefix, not otherwise accessed by Attach.
        unsigned char unusedDatabaseBeforeReleaseQueue[0x88700];
        EntryBucketQueue<EntryType,512> ReleaseQueue;
    };
    template<class EntryType,class Database> class RHandleType
    {
    public:
        RHandleType() : pEntry(0) {}
        ~RHandleType()
        {
            EntryType *entry=pEntry;
            if (entry)
            {
                Database *db=Database::GetSingleton();
                if (EntryDBBaseUtil::ReleaseEntryAction(entry)) db->ReleaseQueue.Push(entry,511);
            }
        }
        EntryType *pEntry;
    };
}
typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelDB;
typedef BSResource::EntryDBTraits<BSModelDB::DBTraits,ModelDB>::CArgs ModelCArgs;
typedef BSResource::Entry<NiPointer<NiNode>,ModelCArgs> ModelEntry;
typedef BSResource::RHandleType<ModelEntry,ModelDB> FaceGeomHandle;
extern ModelDB *BSTSingletonSDMBase_pinstanceS_BSModelDB;
namespace BSResource
{
    template<> inline ModelDB *EntryDB<BSModelDB::DBTraits>::GetSingleton() { return BSTSingletonSDMBase_pinstanceS_BSModelDB; }
}

// src: PC_PDB_2019 Actor, full allocation extent with only the two accessed fields declared.
class Actor : public TESObjectREFR
{
public:
    explicit Actor(bool);
    virtual NiAVObject *Load3D(bool);
    virtual void Set3D(NiAVObject *,bool);
    virtual void OnHeadInitialized();
    virtual void SetObjectReference(TESBoundObject *);
    void SetHasChargenSkeleton(bool,bool);
    void SetFaceGenGeomHandle(FaceGeomHandle &);
    unsigned char unusedActorBasesAndFields[496];
    AIProcess *pCurrentProcess;
    unsigned char unusedActorFieldsToMoreFlags[312];
    unsigned int uiMoreFlags;
    unsigned char unusedActorTail[76];
    bool TestMoreFlag(unsigned int bit) const { return ((uiMoreFlags >> bit) & 1) != 0; }
};

// src: PC_PDB_2019 BSFaceGenPendingHeadData.
class BSFaceGenPendingHeadData : public QueuedFile
{
public:
    void Attach(TESObjectREFR *);
    TESNPC *pNPC;
    BSPointerHandle<TESObjectREFR> hActor;
    FaceGeomHandle hFaceGenGeom;
    NiPointer<BSFaceGenNiNode> spFaceNode;
    bool bChargen,bPrepareForShaders,bCreated,bCustomizationPending,bForceBake,bUpdateBodyTint;
};

// Original anonymous-namespace/helper names and signatures are recorded in library-reference.json.
void CreateHeadHelper(TESNPC *,NiPointer<BSFaceGenNiNode> &,FaceGeomHandle &,bool,bool,BSFaceGenPendingHeadData *);
void UpdateBodyTintHelper(TESNPC *,NiAVObject *);
// PDB helper_func_cdecl metadata identifies a captureless closure; no fields are read by the visitor.
struct EmptyAttachVisitor {};
namespace BSVisit { enum BSVisitControl : int {}; }
BSVisit::BSVisitControl BSVisit_TraverseScenegraphAVObjects_lambda_b137e7bb(NiAVObject *,const EmptyAttachVisitor &);
const TESNPC *TESNPC_GetRootFaceNPC(const TESNPC *); // TESNPC::GetRootFaceNPC, proper binding absent.
void BSShaderUtil_ClearRenderPasses(NiAVObject *); // BSShaderUtil::ClearRenderPasses, proper binding absent.
extern bool BSFaceGenManager_bUseFaceGenPreprocessedHeads_uValue_str;
namespace BSFaceGenUtils
{
    void AttachHeadHelper(const TESNPC *,BSFaceGenNiNode *,TESObjectREFR *,Actor *);
}

static_assert(sizeof(NiRefObject)==16,"reference base");
static_assert(sizeof(BSHandleRefObject)==16,"handle reference base");
static_assert(sizeof(NiPointer<BSFaceGenNiNode>)==8,"scene pointer");
static_assert(sizeof(BSPointerHandle<TESObjectREFR>)==4,"actor handle");
static_assert(sizeof(IOTask)==64,"task prefix");
static_assert(sizeof(QueuedFile)==96,"queued file");
static_assert(sizeof(BSFaceGenPendingHeadData)==136,"pending head");
static_assert(offsetof(BSFaceGenPendingHeadData,pNPC)==96,"npc");
static_assert(offsetof(BSFaceGenPendingHeadData,hActor)==104,"actor handle");
static_assert(offsetof(BSFaceGenPendingHeadData,hFaceGenGeom)==112,"geometry handle");
static_assert(offsetof(BSFaceGenPendingHeadData,spFaceNode)==120,"face pointer");
static_assert(offsetof(BSFaceGenPendingHeadData,bForceBake)==132,"force bake");
static_assert(offsetof(BSFaceGenPendingHeadData,bUpdateBodyTint)==133,"body tint");
static_assert(sizeof(TESForm)==32,"form prefix");
static_assert(sizeof(TESObjectREFR)==272,"reference prefix");
static_assert(sizeof(Actor)==1168,"actor allocation size");
static_assert(offsetof(Actor,pCurrentProcess)==768,"process");
static_assert(offsetof(Actor,uiMoreFlags)==1088,"more flags");
static_assert(sizeof(TESActorBase)==432,"actor base prefix");
static_assert(sizeof(TESNPC)==776,"npc layout extent");
static_assert(offsetof(TESActorBase,actorData)==112,"actor base flags");
static_assert(offsetof(TESNPC,pFormRace)==440,"race pointer");
static_assert(offsetof(TESRace,Data)==384,"race data");
static_assert(offsetof(RACE_DATA,uiFlags2)==88,"race secondary flags");
static_assert(sizeof(NiObjectNET)==40,"scene named object");
static_assert(sizeof(NiAVObject)==288,"scene object");
static_assert(sizeof(NiNode)==320,"scene node");
static_assert(offsetof(NiNode,m_kChildren)==288,"child array");
static_assert(offsetof(NiAVObject,m_kWorldBound)==176,"world bound");
static_assert(offsetof(NiAVObject,m_uFlags)==264,"object flags");
static_assert(sizeof(NiUpdateData)==32,"update data");
static_assert(sizeof(BSResource::EntryBase)==24,"entry base");
static_assert(sizeof(ModelEntry)==48,"model entry");
static_assert(sizeof(BSResource::EntryQueue<ModelEntry>)==24,"release queue");
static_assert(offsetof(ModelDB,ReleaseQueue)==0x88700,"release bucket array");
static_assert(sizeof(FaceGeomHandle)==8,"resource handle");

// src: PC_PDB_2019 0x14000ab60; template behavior reconstructed from the native helper.
template<class T,class Manager> inline bool BSPointerHandleManagerInterface<T,Manager>::GetSmartPointer(
    BSPointerHandle<T,BSUntypedPointerHandle<21,5> > &aHandle,NiPointer<T> &spSmartPointerOut)
{
    const unsigned int bits=aHandle.iBits;
    if (bits)
    {
        const unsigned int index=bits & 0x1fffff;
        const unsigned int age=bits & 0x3e00000;
        const HandleManager::Entry &entry=BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        spSmartPointerOut=static_cast<T *>(entry.spPointer.m_pObject);
        const unsigned int entryBits=entry.iHandleEntryBits;
        if (!((entryBits >> 26) & 1) || (entryBits & 0x3e00000) != age ||
            (spSmartPointerOut->m_uiRefCount >> 11) != index)
        {
            aHandle.iBits=0;
            spSmartPointerOut=0;
        }
    }
    else spSmartPointerOut=0;
    return spSmartPointerOut.m_pObject != 0;
}

// src: PC_PDB_2019 0x14067adc0
void BSFaceGenPendingHeadData::Attach(TESObjectREFR *apRef)
{
    if (!pNPC || !spFaceNode) return;
    Actor *actor=apRef->cFormType==65 ? static_cast<Actor *>(apRef) : 0;
    if (!actor->TestMoreFlag(5) && (bForceBake || !BSFaceGenManager_bUseFaceGenPreprocessedHeads_uValue_str) &&
        pNPC->pFormRace && pNPC->pFormRace->Data.TestFlag2(18))
    {
        Actor *temp=new Actor(false);
        temp->SetObjectReference(const_cast<TESNPC *>(TESNPC_GetRootFaceNPC(pNPC)));
        temp->SetHasChargenSkeleton(true,true);
        temp->pCurrentProcess->ClearAll3DUpdateFlags();
        temp->SetTemporary();
        temp->Load3D(false);
        NiPointer<BSFaceGenNiNode> spfaceNode;
        FaceGeomHandle hgeom;
        CreateHeadHelper(pNPC,spfaceNode,hgeom,true,false,0);
        const unsigned int childCount=spfaceNode->m_kChildren.m_usESize;
        for (unsigned int i=0;i<childCount;++i)
        {
            NiAVObject *child=spfaceNode->m_kChildren[i];
            if (child)
            {
                child->m_uFlags.value |= 0x2000;
                child->m_kWorldBound.m_fRadius=0.1f;
            }
        }
        BSFaceGenUtils::AttachHeadHelper(pNPC,spfaceNode,temp,temp);
        if (spfaceNode->m_pkParent)
        {
            pNPC->ScaleFaceBones(temp->Get3D(),true);
            NiUpdateData kupdate;
            temp->Get3D()->Update(kupdate);
            pNPC->BakeChargenMorphs(spFaceNode,spfaceNode,0);
        }
        temp->Set3D(0,true);
        BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::Destroy(temp->GetHandle());
    }
    BSFaceGenUtils::AttachHeadHelper(pNPC,spFaceNode,apRef,actor);
    BSVisit_TraverseScenegraphAVObjects_lambda_b137e7bb(apRef->Get3D(),EmptyAttachVisitor());
    pNPC->ScaleSkinBones(apRef->GetHandle(),apRef->TESObjectREFR::Get3D(),0);
    if (actor->TestMoreFlag(5)) pNPC->ScaleFaceBones(apRef->Get3D(false),true);
    if (!pNPC->TestActorBaseFlag(5)) actor->SetFaceGenGeomHandle(hFaceGenGeom);
    apRef->OnHeadInitialized();
    if (bUpdateBodyTint)
    {
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer(hActor,spref);
        UpdateBodyTintHelper(pNPC,spref->Get3D());
    }
    else BSShaderUtil_ClearRenderPasses(spFaceNode);
}
}   // namespace ns_BSFaceGenPendingHeadData_Attach_TESObjectREFR

// @f4 0x14067b260  shared/facegen/BSFaceGenManager.cpp:1469
namespace ns_BSFaceGenPendingHeadData_PostProcess {
// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; a null or stale handle gives nothing, and a stale one is cleared.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

class TESNPC;



// A model resource handle.  src: PC_PDB_2019 BSResource::RHandleType (one pointer)
struct Unknown_ModelHandle {
    void* pEntry;
};

// Head data waiting for its face model to load.  src: PC_PDB_2019 BSFaceGenPendingHeadData (layout)
class BSFaceGenPendingHeadData : public QueuedFile {
public:
    virtual void PostProcess();

    // src: f4decomp_symbols.json (BSFaceGenPendingHeadData::Attach)
    void Attach(TESObjectREFR* apActor);

    TESNPC* pNPC;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActor;
    Unknown_ModelHandle hFaceGenGeom;
    NiPointer<BSFaceGenNiNode> spFaceNode;
    bool bChargen;
    bool bPrepareForShaders;
    bool bCreated;
    bool bCustomizationPending;
    bool bForceBake;
    bool bUpdateBodyTint;
};

// Attaches the loaded head to the actor the handle points at.
// src: PC_PDB_2019 0x14067b260
void BSFaceGenPendingHeadData::PostProcess()
{
    NiPointer<TESObjectREFR> spactor;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hActor, spactor);
    Attach(spactor);
}
}   // namespace ns_BSFaceGenPendingHeadData_PostProcess

// @f4 0x14067b2d0  shared/facegen/BSFaceGenManager.cpp:1333
namespace ns_BSFaceGenPendingHeadData_UpdateLoadState {
struct Inner {
    void** vtbl;
    long refCount;

    void DecRef()
    {
        if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3ff) == 0)
        {
            ((void(*)(Inner*))vtbl[1])(this);
        }
    }
};

struct TESObjectREFR {
    uint8_t pad00[0x20];
    Inner inner;
};

struct SmartPtr {
    TESObjectREFR* ptr;

    SmartPtr() : ptr(nullptr) {}
    ~SmartPtr()
    {
        if (ptr != nullptr)
        {
            ptr->inner.DecRef();
        }
    }
};

struct TESRace {
    uint8_t pad0[0x1a0];
    uint32_t Data_iFlags;

    bool GetFlag1() const { return ((Data_iFlags >> 1) & 1) != 0; }
};

struct TESNPC {
    uint8_t pad0[0x1b8];
    TESRace* sub;
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* a, SmartPtr* b);
void CreateHeadHelper(TESNPC* a, void* b, void* c, uint8_t d, uint8_t e, void* f);

struct BSFaceGenPendingHeadData {
    uint8_t pad0[0x60];
    TESNPC* pNPC;
    uint64_t unk68;
    uint64_t hFaceGenGeom;
    uint64_t spFaceNode;
    uint8_t bChargen;
    uint8_t bPrepareForShaders;
    uint8_t bCreated;
    uint8_t bCustomizationPending;

    bool BSFaceGenPendingHeadData_UpdateLoadState();
};

bool BSFaceGenPendingHeadData::BSFaceGenPendingHeadData_UpdateLoadState()
{
    if (bCreated == 0)
    {
        if (pNPC->sub->GetFlag1())
        {
            SmartPtr spref;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&unk68, &spref);
            CreateHeadHelper(pNPC, &spFaceNode, &hFaceGenGeom, bChargen, bPrepareForShaders, this);
        }
        bCreated = 1;
    }
    return bCustomizationPending == 0;
}
}   // namespace ns_BSFaceGenPendingHeadData_UpdateLoadState

// @f4 0x14067b3a0  shared/facegen/BSFaceGenManager.cpp:1241
namespace ns_BSFaceGenPendingHeadData_DoOnQueueMe {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void DecRefCount()
	{
		if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
		{
			DeleteThis();
		}
	}

	volatile long m_uiRefCount;
};


class TESNPC : public TESForm
{
public:
	bool GetFaceGenGeomFileName(char* apFileName) const;
};

class TESObjectREFR : public TESForm, public NiRefObject
{
public:
	unsigned char pad30[0xe0 - 0x30];
	TESForm* pObjectReference;
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* apObject = 0) : m_pObject(apObject) {}
	NiPointer(NiPointer&& arPointer) : m_pObject(arPointer.m_pObject) { arPointer.m_pObject = 0; }
	~NiPointer()
	{
		if (m_pObject)
		{
			m_pObject->DecRefCount();
		}
	}
	T* operator->() const { return m_pObject; }

	T* m_pObject;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	unsigned int iHandle;
};

template <class T, class HANDLE = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	HANDLE Handle;
};


template <class T, class MANAGER>
class BSPointerHandleManagerInterface
{
public:
	static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// Looks up a reference handle into a smart pointer (empty if the handle is stale).
struct RefLookup
{
	explicit RefLookup(BSPointerHandle<TESObjectREFR>& arHandle)
	{
		BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arHandle, spRef);
	}

	NiPointer<TESObjectREFR> spRef;
};

struct RefPointer
{
	RefPointer(RefLookup&& arLookup) : spRef(static_cast<NiPointer<TESObjectREFR>&&>(arLookup.spRef)) {}

	TESObjectREFR* operator->() const { return spRef.m_pObject; }

	NiPointer<TESObjectREFR> spRef;
};

enum IO_TASK_PRIORITY
{
};

class QueuedFile
{
public:
	virtual ~QueuedFile();
	virtual void DoOnQueueMe();

	unsigned char pad08[0xf - 8];
	unsigned char ePriority;
	unsigned char pad10[0x60 - 0x10];
};

namespace BSResource
{
	enum ErrorCode
	{
	};

	template <class EntryT, class DB>
	class RHandleType
	{
	public:
		EntryT* pEntry;
	};

	template <class T, class CArgs>
	class Entry;

	template <class Traits>
	class EntryDB;

	template <class Traits, class DB>
	struct EntryDBTraits
	{
		struct CArgs;
	};
}


namespace BSModelDB
{
	struct DBTraits
	{
		struct ArgsType
		{
			ArgsType() : uiUnk00(0), uiUnk04(3), bUnk08(false), bUnk09(true), bUnk0A(false), bUnk0B(true), bUnk0C(false), bUnk0D(true) {}

			unsigned int uiUnk00;
			unsigned int uiUnk04;
			bool bUnk08 : 1;
			bool bUnk09 : 1;
			bool bUnk0A : 1;
			bool bUnk0B : 1;
			bool bUnk0C : 1;
			bool bUnk0D : 1;
		};
	};

	typedef BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>, BSResource::EntryDB<DBTraits> > HandleType;

	BSResource::ErrorCode Request(const char* apFileName, HandleType& arHandle, const DBTraits::ArgsType& arArgs, unsigned int auiPriority);
}

class BSFaceGenManager
{
public:
	void QueueHeadParts(TESNPC* apNPC, IO_TASK_PRIORITY aePriority, QueuedFile* apQueuedFile);
	static bool CheckNPCUsesPreCalcFace(TESNPC* apNPC);
};

// The face-gen manager singleton and the "use precalculated faces" setting (no symbols yet).
extern BSFaceGenManager* BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;
extern bool BSFaceGenManager_bUseFaceGenPreprocessedHeads_uValue_str;


class BSFaceGenPendingHeadData : public QueuedFile
{
public:
	virtual void DoOnQueueMe();

	TESNPC* pNPC;
	BSPointerHandle<TESObjectREFR> hActor;
	BSModelDB::HandleType hFaceGenGeom;
	NiPointer<BSFaceGenNiNode> spFaceNode;
	bool bChargen;
	bool bPrepareForShaders;
	bool bCreated;
	bool bCustomizationPending;
	bool bForceBake;
	bool bUpdateBodyTint;
};

// src: PC_PDB_2019 0x14067b3a0
void BSFaceGenPendingHeadData::DoOnQueueMe()
{
	RefPointer spref((RefLookup(hActor)));
	if (!pNPC)
	{
		pNPC = static_cast<TESNPC*>(spref->pObjectReference);
	}
	if (pNPC)
	{
		BSTSingletonSDMBase_pinstanceS_BSFaceGenManager->QueueHeadParts(pNPC, static_cast<IO_TASK_PRIORITY>(ePriority), this);
		char filename[260];
		if (BSFaceGenManager_bUseFaceGenPreprocessedHeads_uValue_str && BSFaceGenManager::CheckNPCUsesPreCalcFace(pNPC) && pNPC->GetFaceGenGeomFileName(filename))
		{
			BSModelDB::DBTraits::ArgsType args;
			BSModelDB::Request(filename, hFaceGenGeom, args, ePriority);
		}
		else
		{
			bForceBake = true;
		}
	}
}
}   // namespace ns_BSFaceGenPendingHeadData_DoOnQueueMe

// @f4 0x14067c090  bscore/BSTArray.inl:219
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_AppendTo_TESNPC {
// src: PC_PDB_2019 0x14067c090
#define BSTARRAY_SPECIAL_MEMBERS

class TESNPC;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U, class A>
    bool AppendTo(BSTArray<U, A>& arDestArray) const;

    __forceinline bool Reserve(unsigned int auiCount)
    {
        if (this->capacity < auiCount)
            return SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, auiCount, sizeof(T));
        return true;
    }

    __forceinline unsigned int Grow()
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        return AddUninitialized(kFunctor, this->capacity, sizeof(T));
    }

    __forceinline void Add(const T& arValue)
    {
        unsigned int uiIndex = Grow();
        if (uiIndex != 0xffffffff)
            new (static_cast<T*>(this->Allocator::data) + uiIndex) T(arValue);
    }

    __forceinline const T* begin() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data);
    }
    __forceinline const T* end() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data) + size;
    }
};

template <class T, class Allocator>
template <class U, class A>
bool BSTArray<T, Allocator>::AppendTo(BSTArray<U, A>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.Reserve(size + arDestArray.size)) {
        bResult = true;
        for (BSTArrayConstIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
            arDestArray.Add(*it);
    }
    return bResult;
}

template bool BSTArray<TESNPC*, BSTArrayHeapAllocator>::AppendTo<TESNPC*, BSTArrayHeapAllocator>(
    BSTArray<TESNPC*, BSTArrayHeapAllocator>&) const;
}   // namespace ns_BSTArray_AppendTo_TESNPC
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14067d160
namespace ns_BSFaceGenUtils_FaceGenData_dtor {
class NiTexture;


// src: PC_PDB_2019 (NiTexture)
class NiTexture : public NiRefObject
{
};

namespace BSTextureDB
{
    struct DBTraits;
}

namespace BSResource
{
    struct EntryBase
    {
    };

    // src: PC_PDB_2019 (BSResource::EntryDBBaseUtil::ReleaseEntryAction)
    class EntryDBBaseUtil
    {
    public:
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class Traits>
    class EntryDB;

    template <class Traits, class DB>
    class EntryDBTraits
    {
    public:
        struct CArgs;
    };

    // src: PC_PDB_2019 (BSResource::Entry<T, Args>)
    template <class T, class Args>
    class Entry : public EntryBase
    {
    };

    // src: PC_PDB_2019 (BSResource::EntryQueue<E>::Push)
    template <class E>
    class EntryQueue
    {
    public:
        void Push(E* apEntry);

        char cQueueData[0x18];
    };

    typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs> TextureEntry;

    // The texture database: entries released while in use wait in one of 64 queues.
    // src: PC_PDB_2019 (BSResource::EntryDB<BSTextureDB::DBTraits>); queue offsets from the game code
    template <>
    class EntryDB<BSTextureDB::DBTraits>
    {
    public:
        char cDBData[0x22700];
        EntryQueue<TextureEntry> kReleaseQueues[64];   // 0x22700
        volatile unsigned int uiCurrentQueue;                   // 0x22d00
    };
}

extern BSResource::EntryDB<BSTextureDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSTextureDB;   // the texture database

// A counted handle to a texture database entry.
class TextureDBHandle
{
public:
    ~TextureDBHandle()
    {
        BSResource::TextureEntry* pEntry = pTextureEntry;
        if (pEntry)
        {
            BSResource::EntryDB<BSTextureDB::DBTraits>* pDB = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
            if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pEntry))
                { unsigned int uiQueue = pDB->uiCurrentQueue + 63; pDB->kReleaseQueues[uiQueue & 63].Push(pEntry); }
        }
    }

    BSResource::TextureEntry* pTextureEntry;
};

namespace BSFaceGenUtils
{
    // src: PC_PDB_2019 (BSFaceGenUtils::FaceGenData)
    class FaceGenData
    {
    public:
        ~FaceGenData();

        void* pUnknown00;
        NiPointer<NiTexture> spTextures[4];   // 0x08
        TextureDBHandle kTextureHandle;       // 0x28
    };

    // src: PC_PDB_2019 (BSFaceGenUtils::FaceGenData::~FaceGenData)
    FaceGenData::~FaceGenData()
    {
    }
}
}   // namespace ns_BSFaceGenUtils_FaceGenData_dtor

// @f4 0x14067dbc0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSFaceGenDB {
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R> class BSTSmartPointer { public: T* pObject; };

namespace BSFaceGenDB { namespace TRI { struct DBTraits {}; class TriData; } }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
typedef Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSFaceGenDB::TRI::DBTraits, EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSFaceGenDB::TRI::DBTraits> > TargetHandle;
template <>
class EntryDB<BSFaceGenDB::TRI::DBTraits> {
public:
    uint8_t unk00[0x11700];
    EntryBucketQueue<TargetEntry, 32> ReleaseQueue;
};
}

extern "C" BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>* BSTSingletonSDMBase_pinstanceS_TRI;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_TRI;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}
}

class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk04;
    void Deallocate();
};
template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    union {
        void* pHeap;
        uint8_t aLocal[N];
    };
    __forceinline void* GetData() {
        return bLocal ? aLocal : pHeap;
    }
};
template <class DBT, uint32_t N>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        BSResource::TargetHandle hEntry;
        BSFixedString kName;
        int32_t iNextBusy;
        uint32_t unk14;
    };
};
template <class T, class AllocT>
class BSTArray : public AllocT {
public:
    uint32_t uiSize;
    void Clear(bool abDeallocate);
};
typedef BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2>::HandleEntry TargetHE;

// src: PC_PDB_2019 0x14067dbc0
template <>
void BSTArray<TargetHE, BSTSmallArrayHeapAllocator<48> >::Clear(bool abFreeMemory) {
    if (GetData()) {
        uint32_t uiCount = uiSize;
        TargetHE* pData = static_cast<TargetHE*>(GetData());
        for (uint32_t i = 0; i < uiCount; ++i) {
            pData[i].~TargetHE();
        }
        if (abFreeMemory) {
            Deallocate();
        }
        uiSize = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSFaceGenDB

// @f4 0x14067de70  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSFaceGenDB {
namespace BSFaceGenDB { namespace TRI { struct DBTraits; }}

namespace BSResource {
    struct EntryBase;
    template <class Traits> class EntryDB;
}
struct FaceGenTRIReleaseQueue {
    unsigned __int64 lock;
    BSResource::EntryBase* head;
    BSResource::EntryBase** tail;
};
void BSResource_EntryQueue_Push_TRI(FaceGenTRIReleaseQueue* queue, BSResource::EntryBase* entry);
struct FaceGenTRIReleaseState {
    unsigned char precedingState[0x11700];
    struct {
        FaceGenTRIReleaseQueue Buckets[32];
        volatile unsigned int uiStep;
        void Push(BSResource::EntryBase* apEntry, unsigned int auiStepDelay) {
            auiStepDelay += uiStep;
            auiStepDelay &= 31;
            BSResource_EntryQueue_Push_TRI(&Buckets[auiStepDelay], apEntry);
        }
    } ReleaseQueueData;
};
extern FaceGenTRIReleaseState* BSTSingletonSDMBase_pinstanceS_TRI;
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(BSResource::EntryBase* entry);

template <class DB, unsigned int Count>
class BSQueuedResourceCollection;

template <unsigned int Count>
class BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, Count> {
public:
    struct HandleEntry {
        struct HandleType {
            BSResource::EntryBase* entry;
            ~HandleType() {
                if (entry) {
                    BSResource::EntryBase* released = entry;
                    FaceGenTRIReleaseState* state = BSTSingletonSDMBase_pinstanceS_TRI;
                    if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(released))
                        state->ReleaseQueueData.Push(released, 31);
                }
            }
        } Handle;
        BSFixedString Name;
        unsigned int NextBusy;
    };
};

template <unsigned int Bytes>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned int capacity;
    union {
        unsigned char local[Bytes];
        void* heap;
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

typedef BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2>::HandleEntry FaceGenTRIHandleEntry;

template <>
// src: PC_PDB_2019 0x14067de70
void BSTArray<FaceGenTRIHandleEntry, BSTSmallArrayHeapAllocator<48> >::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    FaceGenTRIHandleEntry* items = static_cast<FaceGenTRIHandleEntry*>((capacity & 0x80000000u) ? static_cast<void*>(local) : heap);
    FaceGenTRIHandleEntry* item = items + aiStartIndex;
    if (aiCount) {
        size_t remaining = aiCount;
        do {
            item->~FaceGenTRIHandleEntry();
            ++item;
        } while (--remaining);
    }
}
}   // namespace ns_BSTArray_DestructItems_BSFaceGenDB

// @f4 0x142a53840  shared/facegen/BSFaceGenManager.cpp:89
namespace ns_init_bDebugFaceGenCriticalSection {
// src: PC_PDB_2019 0x142a53840: bDebugFaceGenCriticalSection. One definition, two functions: its dynamic initializer 0x142a53840 and its atexit
// destructor 0x142bb7330.
SettingT<INISettingCollection> bDebugFaceGenCriticalSection("bDebugFaceGenCriticalSection:Debug", false);
}   // namespace ns_init_bDebugFaceGenCriticalSection

// @f4 0x142a538a0  shared/facegen/BSFaceGenManager.cpp:88
// src: PC_PDB_2019 0x142a538a0: bDebugFaceGenMultithreading. One definition, two functions: its dynamic initializer 0x142a538a0 and its atexit
// destructor 0x142bb7370.
SettingT<INISettingCollection> bDebugFaceGenMultithreading("bDebugFaceGenMultithreading:Debug", false);

// @f4 0x142a53900  shared/facegen/BSFaceGenManager.cpp:90
namespace ns_init_bFaceGenWarnings {
// src: PC_PDB_2019 0x142a53900: bFaceGenWarnings. One definition, two functions: its dynamic initializer 0x142a53900 and its atexit
// destructor 0x142bb73b0.
SettingT<INISettingCollection> bFaceGenWarnings("bFaceGenWarnings:MESSAGES", false);
}   // namespace ns_init_bFaceGenWarnings

// @f4 0x142bb7330
// src: PC_PDB_2019 0x142a53840: bDebugFaceGenCriticalSection. One definition, two functions: its dynamic initializer 0x142a53840 and its atexit
// destructor 0x142bb7330.
SettingT<INISettingCollection> bDebugFaceGenCriticalSection("bDebugFaceGenCriticalSection:Debug", false);

// @f4 0x142bb7370
namespace ns_atexit_bDebugFaceGenMultithreading {
// src: PC_PDB_2019 0x142a538a0: bDebugFaceGenMultithreading. One definition, two functions: its dynamic initializer 0x142a538a0 and its atexit
// destructor 0x142bb7370.
SettingT<INISettingCollection> bDebugFaceGenMultithreading("bDebugFaceGenMultithreading:Debug", false);
}   // namespace ns_atexit_bDebugFaceGenMultithreading

// @f4 0x142bb73b0
// src: PC_PDB_2019 0x142a53900: bFaceGenWarnings. One definition, two functions: its dynamic initializer 0x142a53900 and its atexit
// destructor 0x142bb73b0.
SettingT<INISettingCollection> bFaceGenWarnings("bFaceGenWarnings:MESSAGES", false);
