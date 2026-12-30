// Functions of game/magic/ShaderReferenceEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include "shared/HandleManager.h"
#include "NiAVObject.h"
#include "BSSoundHandle.h"
#include "shared/ReferenceEffectController.h"
#include "NiPointer.h"
#include "BSHandleRefObject.h"
#include "types/BSEffectShaderData.h"
#include "types/NiNode.h"
#include "NiObject.h"
#include "types/BSMagicShaderParticles.h"
#include "types/TESObjectCELL.h"

// @f4 0x140c7ffb0  game/magic/ShaderReferenceEffect.cpp:91
namespace ns_ShaderReferenceEffect_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* heap);
void BSTArrayBase_ctor(BSTArrayBase* base);

struct PtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase count;
    PtrArray()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&count);
    }
};

struct BSSoundHandle {
    int32_t id;
    uint8_t flagA;
    uint8_t flagB;
    BSSoundHandle() : id(-1), flagA(0), flagB(0) {}
};

struct TailData {
    int32_t unk108;
    float scale0;
    uint64_t unk110;
    void* unk118;
    TailData() : unk108(0), scale0(1.0f), unk110(0x3f800000), unk118(0) {}
};

class EffectBase_ReferenceEffect_ctor {
public:
    EffectBase_ReferenceEffect_ctor();
    virtual ~EffectBase_ReferenceEffect_ctor();
    uint8_t unk08[0x40];
};

class BSMagicShaderParticles {
public:
    BSMagicShaderParticles();
    uint8_t unk00[0x20];
};

class NiTexture;
class TESBoundObject;
class TESEffectShader;
class NiAVObject;
class ShaderReferenceEffect : public EffectBase_ReferenceEffect_ctor {
public:
    ShaderReferenceEffect();
    virtual ~ShaderReferenceEffect();

    BSMagicShaderParticles data48;    // +0x48
    PtrArray array68;                   // +0x68
    PtrArray array80;                   // +0x80
    PtrArray array98;                   // +0x98
    PtrArray arrayB0;                   // +0xb0
    BSSoundHandle ids;
    NiTexture* spTextureShaderTexture_m_pObject;
    NiTexture* spTextureBlockOutTexture_m_pObject;
    NiTexture* spTexturePaletteTexture_m_pObject;
    TESBoundObject* pWornObject;
    TESEffectShader* pEffectData;
    BSEffectShaderData* pEffectShaderData;
    NiAVObject* spLastRootNode_m_pObject;
    TailData tail;                      // +0x108
};

ShaderReferenceEffect::ShaderReferenceEffect()
    : spTextureShaderTexture_m_pObject(0), spTextureBlockOutTexture_m_pObject(0), spTexturePaletteTexture_m_pObject(0), pWornObject(0), pEffectData(0), pEffectShaderData(0), spLastRootNode_m_pObject(0)
{
}
}   // namespace ns_ShaderReferenceEffect_ctor

// @f4 0x140c800b0  game/magic/ShaderReferenceEffect.cpp:111
namespace ns_ShaderReferenceEffect_ctor_ReferenceEffectController {
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
};
template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H {};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long uiRefCount;
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if (!(_InterlockedDecrement(&uiRefCount) & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer() throw() : pObject(0) {}
  ~NiPointer() throw() {
    if (pObject)
      pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pold = pObject;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      pObject = apObject;
      if (pold)
        pold->DecRefCount();
    }
    return *this;
  }
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T> &aHandle,
                                                                  NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.uiHandle;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut.pObject->uiRefCount) >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.pObject != 0;
}

class NiTexture : public NiRefObject {};
class NiAVObject : public NiRefObject {
public:
  char objectData[0x108 - 0x10];
  unsigned flags;
  bool GetAppCulled() const throw() { return (flags & 1) != 0; }
};

class TESObjectREFR;
struct RefMethods {
  void *methods[139];
  NiAVObject *(*Get3D)(const TESObjectREFR *, bool);
};
class TESForm {
public:
  virtual ~TESForm();
  char formData[0x20 - 8];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  NiAVObject *Get3D(bool abFirstPerson) const throw() {
    return (*reinterpret_cast<RefMethods *const *>(this))->Get3D(this, abFirstPerson);
  }
};
class PlayerCharacter : public TESObjectREFR {};
extern PlayerCharacter *pPlayer_2;

class TESEffectShader;
class TESBoundObject;

class ReferenceEffectController;
struct ControllerMethods {
  void *methods[13];
  TESEffectShader *(*GetEffectShader)(ReferenceEffectController *);
  void *methods2[28 - 14];
  bool (*GetAllowTargetRoot)(ReferenceEffectController *);
};
class ReferenceEffectController {
public:
  ControllerMethods *methods;
  TESEffectShader *GetEffectShader() throw() { return methods->GetEffectShader(this); }
  bool GetAllowTargetRoot() throw() { return methods->GetAllowTargetRoot(this); }
};

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *self) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *self) throw();
struct ArrayAllocation : BSTArrayHeapAllocator {
  ArrayAllocation() throw() { BSTArrayHeapAllocator_ctor(this); }
};
struct ArrayCount : BSTArrayBase {
  ArrayCount() throw() { BSTArrayBase_ctor(this); }
};
template <class T> struct BSTArray : ArrayAllocation, ArrayCount {};

class BSMagicShaderParticles {
public:
  BSMagicShaderParticles() throw();
  char particleState[0x20];
};

class BSSoundHandle {
public:
  BSSoundHandle() throw() : uiID(0xffffffff), bAssumeSuccess(false), uiState(0) {}
  unsigned uiID;
  bool bAssumeSuccess;
  unsigned char uiState;
};

struct TextureRequest {
  void *handle;
  NiPointer<NiTexture> *pTexture;
};

class ReferenceEffect {
public:
  ReferenceEffect(ReferenceEffectController &arController) throw();
  virtual ~ReferenceEffect();
  char effectState[0x38 - 8];
  BSPointerHandle<TESObjectREFR> hTarget;
  char effectState2[0x48 - 0x3c];
};

class ShaderReferenceEffect : public ReferenceEffect {
public:
  ShaderReferenceEffect(ReferenceEffectController &arController);

  BSMagicShaderParticles Particles;
  BSTArray<TextureRequest> TextureRequestA;
  BSTArray<NiPointer<NiAVObject> > AddOnObjects;
  BSTArray<void *> ModelHandlesA;
  BSTArray<NiPointer<NiAVObject> > TargetArray;
  BSSoundHandle hSoundHandle;
  NiPointer<NiTexture> spTextureShaderTexture;
  NiPointer<NiTexture> spTextureBlockOutTexture;
  NiPointer<NiTexture> spTexturePaletteTexture;
  TESBoundObject *pWornObject;
  TESEffectShader *pEffectData;
  BSEffectShaderData *pEffectShaderData;
  NiPointer<NiAVObject> spLastRootNode;
  float fAlphaTimer;
  float fAddonAlpha;
  float fAddonScale;
  float fEffectShaderAge;
  unsigned uiFlags;
  unsigned uiPushCount;
};

// src: PC_PDB_2019 0x140c800b0
ShaderReferenceEffect::ShaderReferenceEffect(ReferenceEffectController &arController)
    : ReferenceEffect(arController), pWornObject(0), pEffectData(0), pEffectShaderData(0),
      fAlphaTimer(0.0f), fAddonAlpha(1.0f), fAddonScale(1.0f), fEffectShaderAge(0.0f), uiFlags(0), uiPushCount(0) {
  pEffectData = arController.GetEffectShader();
  NiPointer<TESObjectREFR> sptarget;
  BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
  NiAVObject *p3D;
  if (sptarget.pObject == pPlayer_2 && (p3D = pPlayer_2->Get3D(false)) != 0 && !p3D->GetAppCulled())
    uiFlags |= 1;
  else
    uiFlags &= ~1u;
  if (!arController.GetAllowTargetRoot())
    uiFlags |= 0x40;
}
}   // namespace ns_ShaderReferenceEffect_ctor_ReferenceEffectController

// @f4 0x140c80900  game/magic/ShaderReferenceEffect.cpp:649
namespace ns_ShaderReferenceEffect_UpdatePosition {
class NiNode;
class NiRTTI;
class TESObjectCELL;
class TESBoundObject;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        long lNewCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (lNewCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// src: RTTI (NiObject)
class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

// src: RTTI (NiAVObject)
class NiAVObject : public NiObject {
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        long lNewCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if ((lNewCount & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

// src: RTTI (BaseFormComponent)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFile;

// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESForm : public BaseFormComponent {
public:
    TESFile** pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t iInGameFormFlags;
    uint8_t cFormType;
};

// A placed reference; only the members used here are named.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void Unk001(); virtual void Unk002(); virtual void Unk003(); virtual void Unk004();
    virtual void Unk005(); virtual void Unk006(); virtual void Unk007(); virtual void Unk008();
    virtual void Unk009(); virtual void Unk00A(); virtual void Unk00B(); virtual void Unk00C();
    virtual void Unk00D(); virtual void Unk00E(); virtual void Unk00F(); virtual void Unk010();
    virtual void Unk011(); virtual void Unk012(); virtual void Unk013(); virtual void Unk014();
    virtual void Unk015(); virtual void Unk016(); virtual void Unk017(); virtual void Unk018();
    virtual void Unk019(); virtual void Unk01A(); virtual void Unk01B(); virtual void Unk01C();
    virtual void Unk01D(); virtual void Unk01E(); virtual void Unk01F(); virtual void Unk020();
    virtual void Unk021(); virtual void Unk022(); virtual void Unk023(); virtual void Unk024();
    virtual void Unk025(); virtual void Unk026(); virtual void Unk027(); virtual void Unk028();
    virtual void Unk029(); virtual void Unk02A(); virtual void Unk02B(); virtual void Unk02C();
    virtual void Unk02D(); virtual void Unk02E(); virtual void Unk02F(); virtual void Unk030();
    virtual void Unk031(); virtual void Unk032(); virtual void Unk033(); virtual void Unk034();
    virtual void Unk035(); virtual void Unk036(); virtual void Unk037(); virtual void Unk038();
    virtual void Unk039(); virtual void Unk03A(); virtual void Unk03B(); virtual void Unk03C();
    virtual void Unk03D(); virtual void Unk03E(); virtual void Unk03F(); virtual void Unk040();
    virtual void Unk041(); virtual void Unk042(); virtual void Unk043(); virtual void Unk044();
    virtual void Unk045(); virtual void Unk046(); virtual void Unk047(); virtual void Unk048();
    virtual void Unk049(); virtual void Unk04A(); virtual void Unk04B(); virtual void Unk04C();
    virtual void Unk04D(); virtual void Unk04E(); virtual void Unk04F(); virtual void Unk050();
    virtual void Unk051(); virtual void Unk052(); virtual void Unk053(); virtual void Unk054();
    virtual void Unk055(); virtual void Unk056(); virtual void Unk057(); virtual void Unk058();
    virtual void Unk059(); virtual void Unk05A(); virtual void Unk05B(); virtual void Unk05C();
    virtual void Unk05D(); virtual void Unk05E(); virtual void Unk05F(); virtual void Unk060();
    virtual void Unk061(); virtual void Unk062(); virtual void Unk063(); virtual void Unk064();
    virtual void Unk065(); virtual void Unk066(); virtual void Unk067(); virtual void Unk068();
    virtual void Unk069(); virtual void Unk06A(); virtual void Unk06B(); virtual void Unk06C();
    virtual void Unk06D(); virtual void Unk06E(); virtual void Unk06F(); virtual void Unk070();
    virtual void Unk071(); virtual void Unk072(); virtual void Unk073(); virtual void Unk074();
    virtual void Unk075(); virtual void Unk076(); virtual void Unk077(); virtual void Unk078();
    virtual void Unk079(); virtual void Unk07A(); virtual void Unk07B(); virtual void Unk07C();
    virtual void Unk07D(); virtual void Unk07E(); virtual void Unk07F(); virtual void Unk080();
    virtual void Unk081(); virtual void Unk082(); virtual void Unk083(); virtual void Unk084();
    virtual void Unk085(); virtual void Unk086(); virtual void Unk087(); virtual void Unk088();
    virtual void Unk089(); virtual void Unk08A(); virtual void Unk08B(); virtual void Unk08C();
    virtual void Unk08D();

    virtual bool Unk08E();

    // Fields of the other bases, not used here.
    uint64_t unk30; uint64_t pMaterialsA; uint64_t pAddonsA; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    uint64_t unk90; uint64_t unk98; uint64_t unka0; uint64_t unka8; uint64_t unkb0;
    TESObjectCELL* pParentCell;  // +0xb8
};

// src: PC_PDB_2019 TESObjectCELL
class TESObjectCELL {
public:
    // src: PC_PDB_2019 0x1403e0090
    void AttachReference3D(TESObjectREFR* apRef, bool abQueueAttach, bool abSkipUpdateTree);
};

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
    BSUntypedPointerHandle() : iBits(0) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
};

// The player.
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};
// Points the smart pointer at the handle's object; a stale handle is cleared.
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
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// src: PC_PDB_2019 TESEffectShader
class TESEffectShader {
public:
    // src: PC_PDB_2019 0x140311cc0
    void StopEffectShader(NiAVObject* apObj, BSEffectShaderData* apShaderData);
    // src: PC_PDB_2019 0x140311af0
    unsigned int StartEffectShader(NiAVObject* apObj, BSEffectShaderData* apShaderData, bool abFirstPerson);

    // Fields before +0xf4 are not used here.
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t cModel_pData;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t Data_pAmbientSound;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint32_t Data_fFillTextureVScale;
    uint8_t ucParticleFlags;  // +0xf4
};

// Particles spawned over an object's geometry.  src: PC_PDB_2019 BSMagicShaderParticles
class BSMagicShaderParticles {
public:
    // src: PC_PDB_2019 0x1401cc960
    void Remove();
    // src: PC_PDB_2019 0x1401cc790
    void Apply(NiNode* apNode, unsigned int auiFlags);

    uint64_t spProtoSystem_pEntry;
    uint64_t spParticlesRoot_m_pObject;
    bool bApplied;  // +0x10
    uint64_t pFilter;
};

// A temporary effect attached to a reference.  src: RTTI (ReferenceEffect)
class ReferenceEffectController;
class ReferenceEffect : public NiObject {
public:
    virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode(); virtual void IsGeometry();
    virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape();
    virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom(); virtual void IsLight();
    virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject(); virtual void CreateClone(); virtual void LoadBinary(); virtual void LinkObject();
    virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual(); virtual void ProcessClone();
    virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI(); virtual void GetBlockAllocationSize();
    virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager(); virtual void Initialize();
    virtual void Attach(); virtual void Detach(); virtual void Update(); virtual void Get3D();
    virtual void GetManagerHandlesSaveLoad(); virtual void GetClearWhenCellIsUnloaded(); virtual void GetType(); virtual void SaveGame();
    virtual void LoadGame(); virtual void FinishLoadGame(); virtual void IsInterfaceEffect(); virtual void SetInterfaceEffect();
    virtual void GetStackable(); virtual void GetStackableMatch(); virtual void Push(); virtual void Pop();
    virtual void HandleDeferredDeleteImpl(); virtual void Init(); virtual void Suspend(); virtual void Resume();
    virtual void Update3D(); virtual void ClearTarget(); virtual void UpdateParentCell();
    virtual void UpdatePosition();
    virtual NiAVObject* GetAttachRoot();

    float fLifetime;  // +0x10
    TESObjectCELL* pCell;  // +0x18
    float fAge;  // +0x20
    bool bInitialized;  // +0x24
    uint32_t uiEffectID;  // +0x28
    ReferenceEffectController* pController;  // +0x30
    BSPointerHandle<TESObjectREFR> hTarget;  // +0x38
    BSPointerHandle<TESObjectREFR> hAimAtTarget;  // +0x3c
    bool bFinished;  // +0x40
    bool bOwnController;  // +0x41
};

// PDB layout of ShaderReferenceEffect (members used here).
class ShaderReferenceEffect : public ReferenceEffect {
public:
    void UpdatePosition();

    BSMagicShaderParticles Particles;  // +0x48
    // +0x68..+0xe8: texture requests, add-on objects, model handles, target array, sound handle, textures (unused here).
    uint64_t TextureRequestA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t AddOnObjects_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t ModelHandlesA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t TargetArray_pBuffer;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t spTextureShaderTexture_m_pObject;
    uint64_t spTextureBlockOutTexture_m_pObject;
    uint64_t spTexturePaletteTexture_m_pObject;
    TESBoundObject* pWornObject;  // +0xe8
    TESEffectShader* pEffectData;  // +0xf0
    BSEffectShaderData* pEffectShaderData;  // +0xf8
    NiPointer<NiAVObject> spLastRootNode;  // +0x100
    float fAlphaTimer;  // +0x108
    float fAddonAlpha;  // +0x10c
    float fAddonScale;  // +0x110
    float fEffectShaderAge;  // +0x114
    uint32_t uiFlags;  // +0x118
    uint32_t uiPushCount;  // +0x11c
};

// Moves the shader to the target's current 3D when its root has changed or a refresh was asked for.
// src: PC_PDB_2019 0x140c80900
void ShaderReferenceEffect::UpdatePosition()
{
    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
    NiAVObject* pRoot = GetAttachRoot();
    const bool bRootChanged = spLastRootNode != pRoot;
    if (!bRootChanged && !((uint8_t)(uiFlags >> 2) & 1)) {
        return;
    }
    if (!bFinished && spLastRootNode && pEffectData && pEffectShaderData && !uiPushCount) {
        pEffectData->StopEffectShader(spLastRootNode, pEffectShaderData);
        pEffectData->StartEffectShader(pRoot, pEffectShaderData, false);
    }
    uiFlags &= ~4;
    if (bRootChanged && spLastRootNode) {
        if (sptarget && sptarget == TESObjectREFR_pPlayerRefr && sptarget->Unk08E()) {
            uiFlags |= 1;
        } else {
            uiFlags &= ~1;
        }
        if (Particles.bApplied && pRoot) {
            Particles.Remove();
            Particles.Apply(pRoot->IsNode(), pEffectData->ucParticleFlags);
            if (sptarget && sptarget->pParentCell) {
                sptarget->pParentCell->AttachReference3D(sptarget, false, true);
            }
        }
    }
    spLastRootNode = pRoot;
}
}   // namespace ns_ShaderReferenceEffect_UpdatePosition

// @f4 0x140c80d20  game/magic/ShaderReferenceEffect.cpp:347
namespace ns_ShaderReferenceEffect_Update3D {
// addr: 0x140c80d20


struct Handle
{
    Handle() : handle(0) {}
    Handle(const Handle& o) : handle(o.handle) {}
    const uint32_t* Get() const { return &handle; }
    uint32_t handle;
};

struct NiRefObject
{
    virtual void v0();
    virtual void DeleteThis() throw();
    volatile long count;
};


class TESObjectREFR
{
public:
    virtual void v000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v005();
    virtual void v006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void v050();
    virtual void v051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void v076();
    virtual void v077();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void v112();
    virtual void v113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void v139();
    virtual NiObject* Get3D() throw();
    char pad08[8];
    uint32_t formFlags;
    char pad14[0x20 - 0x14];
    NiRefObject handleRefObject;
    bool IsDeleted() const { return (formFlags >> 11) & 1; }
    bool IsDisabled() const { return (formFlags >> 5) & 1; }
};

struct SmartPtr
{
    TESObjectREFR* ptr;
};

struct RefPtr
{
    TESObjectREFR* ptr;
    ~RefPtr() throw()
    {
        if (ptr)
        {
            NiRefObject* o = &ptr->handleRefObject;
            if (((_InterlockedExchangeAdd(&o->count, -1) - 1) & 0x3ff) == 0)
                o->DeleteThis();
        }
    }
    operator TESObjectREFR*() const { return ptr; }
    TESObjectREFR* operator->() const { return ptr; }
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const uint32_t* handle, SmartPtr& smartPtr) throw();


class BSMagicShaderParticles
{
public:
    void BSMagicShaderParticles_Update3D(NiNode& node) throw();
};

class TESEffectShader
{
public:
    uint32_t TESEffectShader_StartEffectShader(NiAVObject* target, BSEffectShaderData* data, bool flag) throw();
};

class ShaderReferenceEffect
{
public:
    virtual void e000();
    virtual void e001();
    virtual void e002();
    virtual void e003();
    virtual void e004();
    virtual void e005();
    virtual void e006();
    virtual void e007();
    virtual void e008();
    virtual void e009();
    virtual void e010();
    virtual void e011();
    virtual void e012();
    virtual void e013();
    virtual void e014();
    virtual void e015();
    virtual void e016();
    virtual void e017();
    virtual void e018();
    virtual void e019();
    virtual void e020();
    virtual void e021();
    virtual void e022();
    virtual void e023();
    virtual void e024();
    virtual void e025();
    virtual void e026();
    virtual void e027();
    virtual void e028();
    virtual void e029();
    virtual void e030();
    virtual void e031();
    virtual void e032();
    virtual void e033();
    virtual void e034();
    virtual void e035();
    virtual void e036();
    virtual void e037();
    virtual void e038();
    virtual void e039();
    virtual void e040();
    virtual void e041();
    virtual void e042();
    virtual void e043();
    virtual void e044();
    virtual void e045();
    virtual void e046();
    virtual void e047();
    virtual void e048();
    virtual void e049();
    virtual void e050();
    virtual void e051();
    virtual void e052();
    virtual void e053();
    virtual void e054();
    virtual void e055();
    virtual void e056();
    virtual void e057();
    virtual void e058();
    virtual void e059();
    virtual void e060();
    virtual void e061();
    virtual void e062();
    virtual void e063();
    virtual void e064();
    virtual NiAVObject* GetAttachRoot() throw();
    char pad08[0x38 - 0x08];
    Handle target;
    char pad3C[0x48 - 0x3c];
    BSMagicShaderParticles Particles;
    char pad49[0x58 - 0x49];
    bool bParticles;
    char pad59[0xf0 - 0x59];
    TESEffectShader* pEffectShader;
    BSEffectShaderData* pEffectShaderData;

    void ShaderReferenceEffect_Update3D();
};

// src: public symbol name, PC_PDB_2019 0x140c80d20
void ShaderReferenceEffect::ShaderReferenceEffect_Update3D()
{
    if (!pEffectShader || !pEffectShaderData)
        return;

    SmartPtr resolved;
    resolved.ptr = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(Handle(target).Get(), resolved);
    RefPtr sptarget;
    sptarget.ptr = resolved.ptr;

    if (sptarget && !sptarget->IsDeleted() && !sptarget->IsDisabled())
        pEffectShader->TESEffectShader_StartEffectShader(GetAttachRoot(), pEffectShaderData, false);

    if (bParticles)
        Particles.BSMagicShaderParticles_Update3D(*sptarget->Get3D()->IsNode());
}
}   // namespace ns_ShaderReferenceEffect_Update3D

// @f4 0x140c80e10  game/magic/ShaderReferenceEffect.cpp:690
namespace ns_ShaderReferenceEffect_ClearTarget {
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern unsigned hPlayer_2;
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
  BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other)
      : uiHandle(other.uiHandle) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};


class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long uiRefCount;
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if (!(_InterlockedDecrement(&uiRefCount) & 0x3ff))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer() : pObject(0) {}
  ~NiPointer() throw() {
    if (pObject)
      pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pold = pObject;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      pObject = apObject;
      if (pold)
        pold->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.uiHandle;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut.pObject->uiRefCount) >>
         11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.pObject != 0;
}


class TESObjectREFR;
class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  virtual void GetFormComponentType();
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void Unk05();
  virtual void Unk06();
  virtual void InitializeData();
  virtual void ClearData();
  virtual void Load();
  virtual void LoadPartial();
  virtual void LoadEdit();
  virtual void CreateDuplicateForm();
  virtual void AddChange();
  virtual void RemoveChange();
  virtual void FindInFileFast();
  virtual void CheckSaveGame();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void InitLoadGame();
  virtual void FinishLoadGame();
  virtual void Revert();
  virtual void InitItemImpl();
  virtual void GetRevertFile();
  virtual void GetDescriptionOwnerFile();
  virtual void GetSavedFormType();
  virtual void GetFormDetailedString();
  virtual void GetKnown();
  virtual void GetRandomAnim();
  virtual void GetPlayable();
  virtual void IsHeadingMarker();
  virtual void IsHeadtrackMarker();
  virtual void GetDangerous();
  virtual void QHasCurrents();
  virtual void GetObstacle();
  virtual void QIsLODLandObject();
  virtual void GetOnLocalMap();
  virtual void GetMustUpdate();
  virtual void SetOnLocalMap();
  virtual void GetIgnoredBySandbox();
  virtual void SetDelete();
  virtual void SetAltered();
  virtual void SaveObjectBound();
  virtual void LoadObjectBound();
  virtual void SavePreviewTransform();
  virtual void LoadPreviewTransform();
  virtual void IsBoundObject();
  virtual void IsObject();
  virtual void IsMagicItem();
  virtual void IsWater();
  virtual void Unk32();
  virtual void Unk33();
  virtual void GetRefCount();
  virtual void GetTextForParsedSubTag();
  virtual void Copy();
  virtual void BelongsInGroup();
  virtual void CreateGroupData();
  virtual void GetFormEditorIDLength();
  virtual void GetFormEditorID();
  virtual void SetFormEditorID();
  virtual void IsParentForm();
  virtual void IsParentFormTree();
  virtual void IsFormTypeChild();
  virtual void LoopingActivate();
  virtual void Activate();
  virtual void SetFormID();
  virtual void GetObjectTypeName();
  virtual void QAvailableInGame();
  virtual void GetObjectTemplate();
  virtual void GetPreviewTransform();
  virtual void GetSoundTagComponent();
  virtual void GetFilledSlots();
  virtual void GetFilledSlotsImpl();
  virtual void GetDesirability();
  virtual void Predestroy();
  virtual void PreModelLoaderQueueing();
  virtual void Unk4c();
  virtual void Unk4d();
  virtual void IsTalking();
  virtual void ForceEditorLocation();
  virtual void Update3DPosition();
  virtual void UpdateSoundCallBack();
  virtual void SetDialoguewithPlayer();
  virtual void AddDynamicIdleCRC();
  virtual void GetPreviousDynamicIdleCRCS();
  virtual void GetFullLODRef();
  virtual void SetFullLODRef();
  virtual void GetSequencer();
  virtual void QCanUpdateSync();
  virtual void GetAllowPromoteToPersistent();
  virtual void DoesFloat();
  virtual void CheckForCurrentAliasPackage();
  virtual void GetCurrentScene();
  virtual void SetCurrentScene();
  virtual void UpdateInDialogue();
  virtual void GetExclusiveBranch();
  virtual void SetExclusiveBranch();
  virtual void StopCurrentDialogue();
  virtual void FadeCurrentDialogue();
  virtual void PauseCurrentDialogue();
  virtual void ResumeCurrentDialogue();
  virtual void SetActorCause();
  virtual void GetActorCause();
  virtual void GetActorWidthOrRefDiameter();
  virtual void GetActorHeightOrRefBound();
  virtual void GetStartingAngle();
  virtual void GetStartingLocation();
  virtual void SetStartingPosition();
  virtual void UpdateRefLight();
  virtual void RemoveItem();
  virtual void AddWornOutfitImpl();
  virtual void AddWornItem();
  virtual void Unk70();
  virtual void Unk71();
  virtual void SetEquipStateLocked();
  virtual void SendContainerChangedEvent();
  virtual void UnequipArmorFromSlot();
  virtual void RemoveAllObjectsWorn();
  virtual void PostRemoveWornObject();
  virtual void Set3DUpdateFlag();
  virtual void ClearAll3DUpdateFlags();
  virtual void AdjustItemWeight();
  virtual void AddObjecttoContainer();
  virtual void GetLookingAtLocation();
  virtual void GetMagicCaster();
  virtual void GetMagicTarget();
  virtual void IsChild();
  virtual void GetTemplateActorBase();
  virtual void SetTemplateActorBase();
  virtual void GetFaceNodeSkinned();
  virtual void GetFaceNode();
  virtual void ClampToGround();
  virtual void DetachHavok();
  virtual void InitHavok();
  virtual void Load3D();
  virtual void Release3DRelatedData();
  virtual void Set3D();
  virtual void ShouldBackgroundClone();
  virtual void IsReadyForAttach();
  virtual NiAVObject *Get3D() const;
  virtual NiAVObject *Get3D(bool abFirstPerson) const;
  TESFileArray* sourceFiles;
  unsigned formFlags;
  unsigned formID;
  char formState[8];
  bool IsDisabled() const { return ((formFlags >> 11) & 1) != 0; }
  bool IsDeleted() const { return ((formFlags >> 5) & 1) != 0; }
};
class TESObjectCELL {
public:
  void AttachReference3D(TESObjectREFR *apRef, bool abOnTop,
                         bool abQueueAttach) throw();
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
};
class PlayerCharacter : public TESObjectREFR {};
extern PlayerCharacter *pPlayer_2;

class BSEffectShaderData {
public:
  volatile long uiRefCount;
};
class TESEffectShader {
public:
  void StopEffectShader(NiAVObject *apObject,
                        BSEffectShaderData *apEffectShaderData) throw();
};
class BSMagicShaderParticles {
public:
  char particleState[0x10];
  bool bEnabled;
  char particleState2[0x20 - 0x11];
  void Remove() throw();
};
extern void *BSEffectShaderData_scalar_deleting_dtor(BSEffectShaderData *self, unsigned int) throw();
extern bool BSSoundHandle_IsValid(const BSSoundHandle *) throw();
extern bool BSSoundHandle_Stop(BSSoundHandle *) throw();

class ReferenceEffect {
public:
  virtual ~ReferenceEffect();
  virtual void DeleteThis();
  virtual void GetRTTI();
  virtual void Unk03();
  virtual void Unk04();
  virtual void IsSwitchNode();
  virtual void IsFadeNode();
  virtual void IsMultiBoundNode();
  virtual void IsGeometry();
  virtual void IsTriStrips();
  virtual void IsTriShape();
  virtual void IsDynamicTriShape();
  virtual void IsSegmentedTriShape();
  virtual void IsSubIndexTriShape();
  virtual void IsNiGeometry();
  virtual void IsNiTriBasedGeom();
  virtual void IsNiTriShape();
  virtual void IsParticlesGeom();
  virtual void IsParticleSystem();
  virtual void IsLinesGeom();
  virtual void IsLight();
  virtual void IsBhkNiCollisionObject();
  virtual void IsBhkBlendCollisionObject();
  virtual void IsBhkRigidBody();
  virtual void IsBhkLimitedHingeConstraint();
  virtual void IsbhkNPCollisionObject();
  virtual void CreateClone();
  virtual void LoadBinary();
  virtual void LinkObject();
  virtual void RegisterStreamables();
  virtual void SaveBinary();
  virtual void IsEqual();
  virtual void ProcessClone();
  virtual void PostLinkObject();
  virtual void StreamCanSkip();
  virtual void GetStreamableRTTI();
  virtual void GetBlockAllocationSize();
  virtual void GetGroup();
  virtual void SetGroup();
  virtual void IsNiControllerManager();
  virtual void Initialize();
  virtual void Attach();
  virtual void Detach();
  virtual void Update();
  virtual void Get3D();
  virtual void GetManagerHandlesSaveLoad();
  virtual void GetClearWhenCellIsUnloaded();
  virtual void GetType();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void FinishLoadGame();
  virtual void IsInterfaceEffect();
  virtual void SetInterfaceEffect();
  virtual void GetStackable();
  virtual void GetStackableMatch();
  virtual void Push();
  virtual void Pop();
  virtual void HandleDeferredDeleteImpl();
  virtual void Init();
  virtual void Suspend();
  virtual void Resume();
  virtual void Update3D();
  virtual void ClearTarget();
  virtual void UpdateParentCell();
  virtual void UpdatePosition();
  virtual NiAVObject *GetAttachRoot();
  char tempEffectState[0x38 - 8];
  BSPointerHandle<TESObjectREFR> hTarget;
  char effectState[0x48 - 0x3c];
};
class ShaderReferenceEffect : public ReferenceEffect {
public:
  BSMagicShaderParticles Particles;
  char textureAndAddOns[0xc8 - 0x68];
  BSSoundHandle hSoundHandle;
  char textures[0xf0 - 0xd4];
  TESEffectShader *pEffectData;
  BSEffectShaderData *pEffectShaderData;
  NiPointer<NiAVObject> spLastRootNode;

  virtual void ClearTarget();
};

// src: PC_PDB_2019 0x140c80e10
void ShaderReferenceEffect::ClearTarget() {
  if (BSSoundHandle_IsValid(&hSoundHandle))
    BSSoundHandle_Stop(&hSoundHandle);
  if (hTarget.uiHandle == hPlayer_2) {
    NiAVObject *p = pPlayer_2->Get3D(true);
    if (p)
      pEffectData->StopEffectShader(p, pEffectShaderData);
    p = pPlayer_2->Get3D(false);
    if (p)
      pEffectData->StopEffectShader(p, pEffectShaderData);
  } else {
    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
    if (sptarget) {
      NiAVObject *root = sptarget->Get3D();
      if (!root)
        root = GetAttachRoot();
      if (root)
        pEffectData->StopEffectShader(root, pEffectShaderData);
    }
  }
  unsigned uiCount = _InterlockedDecrement(&pEffectShaderData->uiRefCount);
  if (uiCount == 0)
    if (pEffectShaderData)
      BSEffectShaderData_scalar_deleting_dtor(pEffectShaderData, 1);
  pEffectShaderData = 0;
  hTarget = BSPointerHandle<TESObjectREFR>();
}
}   // namespace ns_ShaderReferenceEffect_ClearTarget

// @f4 0x140c81400  game/magic/ShaderReferenceEffect.cpp:814
namespace ns_ShaderReferenceEffect_GetStackableMatch {
class NiTexture;
class TESObjectREFR;
class TESEffectShader;



namespace BSTextureDB { struct DBTraits; }
namespace BSModelDB { struct DBTraits; }

namespace BSResource {
struct EntryBase;
struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* entry);
};

template <class T, class Args> class Entry;
template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits { struct CArgs; };

template <class E> class EntryQueue {
public:
    void Push(E* entry);

private:
    long lock;
    E* head;
    E** tail;
};

typedef EntryDB<BSTextureDB::DBTraits> TextureDB;
typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, TextureDB>::CArgs> TextureEntry;
typedef EntryDB<BSModelDB::DBTraits> ModelDB;
typedef Entry<NiPointer<NiNode>, EntryDBTraits<BSModelDB::DBTraits, ModelDB>::CArgs> ModelEntry;

template <> class EntryDB<BSTextureDB::DBTraits> {
public:
    enum { kReleaseQueueCount = 64 };
    void Release(TextureEntry* entry) {
        if (EntryDBBaseUtil::ReleaseEntryAction(reinterpret_cast<EntryBase*>(entry))) {
            const unsigned int previous = readQueue + kReleaseQueueCount - 1;
            releaseQueues[previous % kReleaseQueueCount].Push(entry);
        }
    }

private:
    unsigned char stateBeforeReleaseQueues[0x22700];
    EntryQueue<TextureEntry> releaseQueues[kReleaseQueueCount];
    unsigned int readQueue;
};
}

extern BSResource::TextureDB* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

namespace BSResource {
template <class E, class DB> class RHandleType {
public:
    ~RHandleType() {
        if (entry)
            BSTSingletonSDMBase_pinstanceS_BSTextureDB->Release(entry);
    }

    void Reset() {
        E* previous = entry;
        if (previous) {
            entry = 0;
            BSTSingletonSDMBase_pinstanceS_BSTextureDB->Release(previous);
        }
    }

private:
    E* entry;
};
}

template <class First, class Second> struct BSTTuple {
    First first;
    Second second;
};

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int GetSize() const { return this->size; }
    T& operator[](unsigned int index) { return this->data[index]; }

    void Clear() {
        T* item = this->data;
        if (item) {
            for (unsigned int remaining = this->size; remaining; --remaining, ++item)
                item->~T();
            this->Deallocate();
            this->size = 0;
        }
    }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

class BSTempEffect : public NiRefObject {
public:
    enum Type { kShaderReferenceEffect = 10 };
    Type GetType() const {
        return (*reinterpret_cast<const Dispatch* const*>(this))->getType(this);
    }

private:
    struct Dispatch {
        void (*priorSlots[47])();
        Type (*getType)(const BSTempEffect*);
    };

    float lifetime;
    TESObjectCELL* cell;
    float age;
    bool initialized;
    unsigned int effectID;
};

class ReferenceEffect : public BSTempEffect {
protected:
    ReferenceEffectController* controller;
    ObjectRefHandle target;
    ObjectRefHandle aimTarget;
    uint16_t referenceFlags;
};


class TESBoundObject;
class ShaderReferenceEffect : public ReferenceEffect {
public:
    virtual bool GetStackableMatch(BSTempEffect* effect) const;

private:
    typedef BSResource::RHandleType<BSResource::TextureEntry, BSResource::TextureDB> TextureHandle;
    typedef BSResource::RHandleType<BSResource::ModelEntry, BSResource::ModelDB> ModelHandle;
    typedef BSTTuple<TextureHandle, NiPointer<NiTexture>*> TextureRequest;
    enum { kNonStackable = 1 << 6 };

    void ClearTextureRequests();

    BSMagicShaderParticles particles;
    BSTArray<TextureRequest> textureRequests;
    BSTArray<NiPointer<NiAVObject> > attachedNodes;
    BSTArray<ModelHandle> modelRequests;
    BSTArray<NiPointer<NiAVObject> > modelNodes;
    uint32_t particleHandle;
    uint16_t particleHandleFlags;
    NiPointer<NiTexture> fillTexture;
    NiPointer<NiTexture> particleTexture;
    NiPointer<NiTexture> holesTexture;
    TESBoundObject* textureState;
    TESEffectShader* effectShader;
    BSEffectShaderData* effectShaderData;
    NiPointer<NiAVObject> attachRoot;
    float shaderTimesAndScales[4];
    unsigned int shaderFlags;
};

static_assert(sizeof(ReferenceEffect) == 0x48, "Reference effect layout");
static_assert(sizeof(ShaderReferenceEffect) == 0x120, "Shader reference effect layout");

class TESEffectShader {
public:
    bool LacksMembraneShader() const { return (flags & kNoMembraneShader) == kNoMembraneShader; }
    enum { kNoMembraneShader = 1 };

private:
    unsigned char stateBeforeShaderFlags[0xe8];
    unsigned int flags;
};

class TESFileArray;

class TESForm : public BaseFormComponent {
public:
    enum FormType { kActorReference = 0x41 };
    FormType GetFormType() const { return static_cast<FormType>(formType); }

private:
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};


class TESObjectREFR : public TESForm, public BSHandleRefObject {};

class TESRace {
public:
    bool BlocksShaderStacking() const { return (flags >> 29) & 1; }

private:
    unsigned char stateBeforeFlags[0x1a0];
    uint32_t flags;
};

class Actor : public TESObjectREFR {
public:
    TESRace* GetRace() const { return race; }

private:
    unsigned char stateBeforeRace[0x418 - sizeof(TESObjectREFR)];
    TESRace* race;
};

struct SmartPtr {
    SmartPtr() : object(0) {}
    ~SmartPtr() { if (object) object->DecRefCount(); }

    TESObjectREFR* object;
};

bool ResolveHandle(const uint32_t* handle, SmartPtr& result);

// src: PC_PDB_2019 0x140c81400
bool ShaderReferenceEffect::GetStackableMatch(BSTempEffect* effect) const
{
    if (!effect || effect == this || effect->GetType() != kShaderReferenceEffect)
        return false;

    const ShaderReferenceEffect* other = static_cast<ShaderReferenceEffect*>(effect);
    const TESEffectShader* shader = other->effectShader;
    const bool hasMembrane = shader && !shader->LacksMembraneShader();
    const bool nonStackable = static_cast<unsigned char>(other->shaderFlags >> 6) & 1;
    if (nonStackable || !hasMembrane || target.value != other->target.value)
        return false;

    bool match = true;
    const ObjectRefHandle targetHandle = target;
    SmartPtr sptarget;
    ResolveHandle(&targetHandle.value, sptarget);
    const Actor* actor = sptarget.object
        ? (sptarget.object->GetFormType() == TESForm::kActorReference ? static_cast<Actor*>(sptarget.object) : 0)
        : 0;
    const TESRace* race = actor ? actor->GetRace() : 0;
    if (race && race->BlocksShaderStacking())
        match = false;
    return match;
}
}   // namespace ns_ShaderReferenceEffect_GetStackableMatch

// @f4 0x140c81520  game/magic/ShaderReferenceEffect.cpp:241
namespace ns_ShaderReferenceEffect_DetachImpl {
extern unsigned BSUntypedPointerHandle_21_5_hNull;
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
  BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other)
      : uiHandle(other.uiHandle) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};


class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long uiRefCount;
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if (!(_InterlockedDecrement(&uiRefCount) & 0x3ff))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer() : pObject(0) {}
  ~NiPointer() throw() {
    if (pObject)
      pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pold = pObject;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      pObject = apObject;
      if (pold)
        pold->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.uiHandle;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut.pObject->uiRefCount) >>
         11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.pObject != 0;
}

template <class T> class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
  BSPointerHandleSmartPointer(BSPointerHandle<T> aHandle) throw() {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aHandle,
                                                                       *this);
  }
};

class TESObjectREFR;
class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  virtual void GetFormComponentType();
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void Unk05();
  virtual void Unk06();
  virtual void InitializeData();
  virtual void ClearData();
  virtual void Load();
  virtual void LoadPartial();
  virtual void LoadEdit();
  virtual void CreateDuplicateForm();
  virtual void AddChange();
  virtual void RemoveChange();
  virtual void FindInFileFast();
  virtual void CheckSaveGame();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void InitLoadGame();
  virtual void FinishLoadGame();
  virtual void Revert();
  virtual void InitItemImpl();
  virtual void GetRevertFile();
  virtual void GetDescriptionOwnerFile();
  virtual void GetSavedFormType();
  virtual void GetFormDetailedString();
  virtual void GetKnown();
  virtual void GetRandomAnim();
  virtual void GetPlayable();
  virtual void IsHeadingMarker();
  virtual void IsHeadtrackMarker();
  virtual void GetDangerous();
  virtual void QHasCurrents();
  virtual void GetObstacle();
  virtual void QIsLODLandObject();
  virtual void GetOnLocalMap();
  virtual void GetMustUpdate();
  virtual void SetOnLocalMap();
  virtual void GetIgnoredBySandbox();
  virtual void SetDelete();
  virtual void SetAltered();
  virtual void SaveObjectBound();
  virtual void LoadObjectBound();
  virtual void SavePreviewTransform();
  virtual void LoadPreviewTransform();
  virtual void IsBoundObject();
  virtual void IsObject();
  virtual void IsMagicItem();
  virtual void IsWater();
  virtual void Unk32();
  virtual void Unk33();
  virtual void GetRefCount();
  virtual void GetTextForParsedSubTag();
  virtual void Copy();
  virtual void BelongsInGroup();
  virtual void CreateGroupData();
  virtual void GetFormEditorIDLength();
  virtual void GetFormEditorID();
  virtual void SetFormEditorID();
  virtual void IsParentForm();
  virtual void IsParentFormTree();
  virtual void IsFormTypeChild();
  virtual void LoopingActivate();
  virtual void Activate();
  virtual void SetFormID();
  virtual void GetObjectTypeName();
  virtual void QAvailableInGame();
  virtual void GetObjectTemplate();
  virtual void GetPreviewTransform();
  virtual void GetSoundTagComponent();
  virtual void GetFilledSlots();
  virtual void GetFilledSlotsImpl();
  virtual void GetDesirability();
  virtual void Predestroy();
  virtual void PreModelLoaderQueueing();
  virtual void Unk4c();
  virtual void Unk4d();
  virtual void IsTalking();
  virtual void ForceEditorLocation();
  virtual void Update3DPosition();
  virtual void UpdateSoundCallBack();
  virtual void SetDialoguewithPlayer();
  virtual void AddDynamicIdleCRC();
  virtual void GetPreviousDynamicIdleCRCS();
  virtual void GetFullLODRef();
  virtual void SetFullLODRef();
  virtual void GetSequencer();
  virtual void QCanUpdateSync();
  virtual void GetAllowPromoteToPersistent();
  virtual void DoesFloat();
  virtual void CheckForCurrentAliasPackage();
  virtual void GetCurrentScene();
  virtual void SetCurrentScene();
  virtual void UpdateInDialogue();
  virtual void GetExclusiveBranch();
  virtual void SetExclusiveBranch();
  virtual void StopCurrentDialogue();
  virtual void FadeCurrentDialogue();
  virtual void PauseCurrentDialogue();
  virtual void ResumeCurrentDialogue();
  virtual void SetActorCause();
  virtual void GetActorCause();
  virtual void GetActorWidthOrRefDiameter();
  virtual void GetActorHeightOrRefBound();
  virtual void GetStartingAngle();
  virtual void GetStartingLocation();
  virtual void SetStartingPosition();
  virtual void UpdateRefLight();
  virtual void RemoveItem();
  virtual void AddWornOutfitImpl();
  virtual void AddWornItem();
  virtual void Unk70();
  virtual void Unk71();
  virtual void SetEquipStateLocked();
  virtual void SendContainerChangedEvent();
  virtual void UnequipArmorFromSlot();
  virtual void RemoveAllObjectsWorn();
  virtual void PostRemoveWornObject();
  virtual void Set3DUpdateFlag();
  virtual void ClearAll3DUpdateFlags();
  virtual void AdjustItemWeight();
  virtual void AddObjecttoContainer();
  virtual void GetLookingAtLocation();
  virtual void GetMagicCaster();
  virtual void GetMagicTarget();
  virtual void IsChild();
  virtual void GetTemplateActorBase();
  virtual void SetTemplateActorBase();
  virtual void GetFaceNodeSkinned();
  virtual void GetFaceNode();
  virtual void ClampToGround();
  virtual void DetachHavok();
  virtual void InitHavok();
  virtual void Load3D();
  virtual void Release3DRelatedData();
  virtual void Set3D();
  virtual void ShouldBackgroundClone();
  virtual void IsReadyForAttach();
  virtual NiAVObject *Get3D(bool abFirstPerson) const;
  TESFileArray* sourceFiles;
  unsigned formFlags;
  unsigned formID;
  char formState[8];
  bool IsDisabled() const { return ((formFlags >> 11) & 1) != 0; }
  bool IsDeleted() const { return ((formFlags >> 5) & 1) != 0; }
};
class TESObjectCELL {
public:
  void AttachReference3D(TESObjectREFR *apRef, bool abOnTop,
                         bool abQueueAttach) throw();
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
};
class PlayerCharacter : public TESObjectREFR {};
extern PlayerCharacter *pPlayer_2;

class BSEffectShaderData {
public:
  volatile long uiRefCount;
};
class TESEffectShader {
public:
  void StopEffectShader(NiAVObject *apObject,
                        BSEffectShaderData *apEffectShaderData) throw();
};
class BSMagicShaderParticles {
public:
  char particleState[0x10];
  bool bEnabled;
  char particleState2[0x20 - 0x11];
  void Remove() throw();
};
extern void *BSEffectShaderData_scalar_deleting_dtor(BSEffectShaderData *self, unsigned int) throw();
extern bool BSSoundHandle_IsValid(const BSSoundHandle *) throw();
extern bool BSSoundHandle_Stop(BSSoundHandle *) throw();

class ReferenceEffect {
public:
  virtual ~ReferenceEffect();
  virtual void DeleteThis();
  virtual void GetRTTI();
  virtual void Unk03();
  virtual void Unk04();
  virtual void IsSwitchNode();
  virtual void IsFadeNode();
  virtual void IsMultiBoundNode();
  virtual void IsGeometry();
  virtual void IsTriStrips();
  virtual void IsTriShape();
  virtual void IsDynamicTriShape();
  virtual void IsSegmentedTriShape();
  virtual void IsSubIndexTriShape();
  virtual void IsNiGeometry();
  virtual void IsNiTriBasedGeom();
  virtual void IsNiTriShape();
  virtual void IsParticlesGeom();
  virtual void IsParticleSystem();
  virtual void IsLinesGeom();
  virtual void IsLight();
  virtual void IsBhkNiCollisionObject();
  virtual void IsBhkBlendCollisionObject();
  virtual void IsBhkRigidBody();
  virtual void IsBhkLimitedHingeConstraint();
  virtual void IsbhkNPCollisionObject();
  virtual void CreateClone();
  virtual void LoadBinary();
  virtual void LinkObject();
  virtual void RegisterStreamables();
  virtual void SaveBinary();
  virtual void IsEqual();
  virtual void ProcessClone();
  virtual void PostLinkObject();
  virtual void StreamCanSkip();
  virtual void GetStreamableRTTI();
  virtual void GetBlockAllocationSize();
  virtual void GetGroup();
  virtual void SetGroup();
  virtual void IsNiControllerManager();
  virtual void Initialize();
  virtual void Attach();
  virtual void Detach();
  virtual void Update();
  virtual void Get3D();
  virtual void GetManagerHandlesSaveLoad();
  virtual void GetClearWhenCellIsUnloaded();
  virtual void GetType();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void FinishLoadGame();
  virtual void IsInterfaceEffect();
  virtual void SetInterfaceEffect();
  virtual void GetStackable();
  virtual void GetStackableMatch();
  virtual void Push();
  virtual void Pop();
  virtual void HandleDeferredDeleteImpl();
  virtual void Init();
  virtual void Suspend();
  virtual void Resume();
  virtual void Update3D();
  virtual void ClearTarget();
  virtual void UpdateParentCell();
  virtual void UpdatePosition();
  virtual NiAVObject *GetAttachRoot();
  char tempEffectState[0x38 - 8];
  BSPointerHandle<TESObjectREFR> hTarget;
  char effectState[0x48 - 0x3c];
};
class ShaderReferenceEffect : public ReferenceEffect {
public:
  BSMagicShaderParticles Particles;
  char textureAndAddOns[0xc8 - 0x68];
  BSSoundHandle hSoundHandle;
  char textures[0xf0 - 0xd4];
  TESEffectShader *pEffectData;
  BSEffectShaderData *pEffectShaderData;
  NiPointer<NiAVObject> spLastRootNode;

protected:
  virtual void DetachImpl();

private:
  void ClearTextureRequests() throw();
};

// src: PC_PDB_2019 0x140c81520
void ShaderReferenceEffect::DetachImpl() {
  ClearTextureRequests();
  BSPointerHandleSmartPointer<TESObjectREFR> sptarget(hTarget);
  if (sptarget && !sptarget->IsDisabled() && !sptarget->IsDeleted()) {
    NiAVObject *root = GetAttachRoot();
    pEffectData->StopEffectShader(root, pEffectShaderData);
    if (spLastRootNode != root)
      pEffectData->StopEffectShader(spLastRootNode, pEffectShaderData);
    if (root == pPlayer_2->Get3D(false))
      pEffectData->StopEffectShader(pPlayer_2->Get3D(true),
                                    pEffectShaderData);
    else if (root == pPlayer_2->Get3D(true))
      pEffectData->StopEffectShader(pPlayer_2->Get3D(false),
                                    pEffectShaderData);
  }
  spLastRootNode = 0;
  if (Particles.bEnabled) {
    Particles.Remove();
    if (sptarget && !sptarget->IsDisabled() && !sptarget->IsDeleted() &&
        sptarget->parentCell)
      sptarget->parentCell->AttachReference3D(sptarget, false, true);
  }
  if (BSSoundHandle_IsValid(&hSoundHandle))
    BSSoundHandle_Stop(&hSoundHandle);
  if (pEffectShaderData) {
    unsigned uiCount = _InterlockedDecrement(&pEffectShaderData->uiRefCount);
    if (uiCount == 0)
      if (pEffectShaderData)
        BSEffectShaderData_scalar_deleting_dtor(pEffectShaderData, 1);
  }
  pEffectShaderData = 0;
}
}   // namespace ns_ShaderReferenceEffect_DetachImpl

// @f4 0x140c81cf0  game/magic/ShaderReferenceEffect.cpp:161
namespace ns_ShaderReferenceEffect_ClearEffectShaderData {

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
protected:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : private Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}

    bool operator==(const BSPointerHandle& other) const { return this->handle == other.handle; }
    bool operator!=(const BSPointerHandle& other) const { return this->handle != other.handle; }
};


class TESForm {
public:
    bool IsInitiallyDisabled() const { return initiallyDisabled != 0; }

protected:
    virtual ~TESForm();

private:
    uint8_t precedingFlags[8];
    unsigned int : 11;
    unsigned int initiallyDisabled : 1;
    uint8_t followingFlags[0xc];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    NiAVObject* Get3D() const
    {
        return GetVirtuals()->getCurrent3D(this);
    }

    NiAVObject* Get3D(bool firstPerson) const
    {
        return GetVirtuals()->get3D(this, firstPerson);
    }

private:
    struct ReferenceVirtuals {
        void* precedingSlots[0x458 / sizeof(void*)];
        NiAVObject* (*get3D)(const TESObjectREFR*, bool);
        NiAVObject* (*getCurrent3D)(const TESObjectREFR*);
    };

    const ReferenceVirtuals* GetVirtuals() const
    {
        return *reinterpret_cast<const ReferenceVirtuals* const*>(this);
    }
};

class PlayerCharacter : public TESObjectREFR {};

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}

    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }

    T* get() const { return object; }

private:
    T* object;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};


class NiTexture : public NiRefObject {};

class BSIntrusiveRefCounted {
public:
    long DecRef() { return _InterlockedDecrement(&refCount); }

private:
    long refCount;
};

class BSEffectShaderData : public BSIntrusiveRefCounted {
public:
    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }

private:
    uint8_t precedingTextures[0xc];
    NiPointer<NiTexture> spBaseTexture;
    NiPointer<NiTexture> spPaletteTexture;
    NiPointer<NiTexture> spBlockOutTexture;
};

class TESEffectShader {
public:
    void StopEffectShader(NiAVObject* apRoot, BSEffectShaderData* apData);
};

extern PlayerCharacter* g_playerCharacter_pPlayer_2;
extern BSPointerHandle<TESObjectREFR> g_playerHandle_hPlayer_2;
extern const BSPointerHandle<TESObjectREFR> g_invalidHandle_BSUntypedPointerHandle_21_5_hNull;

class ShaderReferenceEffect {
    static void ClearEffectShaderData(BSPointerHandle<TESObjectREFR> ahTarget,
        BSEffectShaderData* apData, TESEffectShader* apShader, NiAVObject* apAttachRoot);
};

// src: PC_PDB_2019 0x140c81cf0
void ShaderReferenceEffect::ClearEffectShaderData(BSPointerHandle<TESObjectREFR> ahTarget,
    BSEffectShaderData* apData, TESEffectShader* apShader, NiAVObject* apAttachRoot)
{
    if (apData) {
        if (apShader) {
            if (ahTarget == g_playerHandle_hPlayer_2 && g_playerCharacter_pPlayer_2) {
                NiAVObject* root = g_playerCharacter_pPlayer_2->Get3D(true);
                if (root)
                    apShader->StopEffectShader(root, apData);

                root = g_playerCharacter_pPlayer_2->Get3D(false);
                if (root)
                    apShader->StopEffectShader(root, apData);
            } else if (ahTarget != g_invalidHandle_BSUntypedPointerHandle_21_5_hNull) {
                NiPointer<TESObjectREFR> sptarget;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahTarget, sptarget);
                if (sptarget.get()) {
                    NiAVObject* root = sptarget.get()->Get3D();
                    if (!root && !sptarget.get()->IsInitiallyDisabled())
                        root = apAttachRoot;
                    if (root)
                        apShader->StopEffectShader(root, apData);
                }
            }
        }

        if (apData->DecRef() == 0)
            delete apData;
    }
}
}   // namespace ns_ShaderReferenceEffect_ClearEffectShaderData
