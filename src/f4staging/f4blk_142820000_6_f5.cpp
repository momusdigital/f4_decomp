// src/f4staging/f4blk_142820000_6_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "BSNonReentrantSpinLock.h"

// @f4 0x142826350
namespace f4m_142826350 {
// Copies the wetness control values from the root material named by a shader property when they are still at
// their unset value, then lets this material receive the root values it uses.
// src: PC_PDB_2019 0x142826350


namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (class and members)
class NiColor
{
public:
    float r;
    float g;
    float b;
};

class NiTexture;
class BSTextureSet;
class NiStream;

// src: PDB 1.10.155 (class and member)
struct BSIntrusiveRefCounted
{
    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (class template and member)
template <class T>
class NiPointer
{
public:
    NiPointer();
    NiPointer(T* apObject);
    NiPointer(const NiPointer<T>& arPtr);
    ~NiPointer();
    NiPointer<T>& operator=(const NiPointer<T>& arPtr);

    T* m_pObject;
};

namespace BSTextureDB
{
    // src: PDB 1.10.155 (struct and nested ArgsType and members)
    struct DBTraits
    {
        struct ArgsType
        {
            unsigned int uiLoadLevel;
            bool bIsCubeMap;
            bool bReplicateCubeMap;
            bool bIsDDX;
            bool bIsSRGB;
            bool AllowDegrade;
            uint8_t unknown009[3];
        };
    };
}

namespace BSMaterialDB
{
    // src: PDB 1.10.155 (struct and nested ArgsType and member)
    struct DBTraits
    {
        struct ArgsType
        {
            bool IsEffectMaterial;
        };
    };
}

class BSShaderData;
class BSShaderProperty;

namespace BSResource
{
    template <class TTraits> class EntryDB;
    template <class TEntry, class TEntryDB> class RHandleType;

    // src: PDB 1.10.155 (enumeration and enumerators)
    enum ErrorCode
    {
        EC_NONE = 0,
        EC_NOT_EXIST = 1,
        EC_INVALID_PATH = 2,
        EC_FILE_ERROR = 3,
        EC_INVALID_TYPE = 4,
        EC_MEMORY_ERROR = 5,
        EC_BUSY = 6,
        EC_INVALID_PARAM = 7,
        EC_UNSUPPORTED = 8
    };

    class Location;

    // src: PDB 1.10.155 (struct and members)
    struct EntryBase
    {
        uint8_t unknown000[0x18];
    };

    // src: PDB 1.10.155 (struct, members and the release action)
    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);

        Location* pRootLocation;
        unsigned int ResourcePriorityBase;
        bool bAllowDeadLoadSkipping;
        uint8_t unknown00d[3];
    };

    // src: PDB 1.10.155 (struct template and nested CArgs with members)
    template <class TDBTraits, class TEntryDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
            typename TDBTraits::ArgsType UserArgs;
            BSFixedString NameText;
        };
    };

    // src: PDB 1.10.155 (class template, base and members)
    template <class T, class TCArgs>
    class Entry : public EntryBase
    {
    public:
        Entry<T, TCArgs>* pNext;
        T Data;
        unsigned int UserFlags;
        uint8_t unknown02c[4];
    };

    // src: PDB 1.10.155 (struct template, members and Push)
    template <class TEntry>
    class EntryQueue
    {
    public:
        void Push(TEntry* apEntry);

        BSNonReentrantSpinLock Lock;
        TEntry* pHead;
        TEntry** ppTail;
    };

    // src: PDB 1.10.155 (struct template, members and Push)
    template <class TEntry, unsigned int BucketCount>
    struct EntryBucketQueue
    {
        void PushAbsolute(TEntry* apEntry, unsigned int auiBucket)
        {
            Buckets[auiBucket % BucketCount].Push(apEntry);
        }

        void Push(TEntry* apEntry, unsigned int auiStepDelay)
        {
            PushAbsolute(apEntry, uiStep + auiStepDelay);
        }

        EntryQueue<TEntry> Buckets[BucketCount];
        volatile unsigned int uiStep;
    };

    typedef Entry<BSShaderData*, EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits> >::CArgs> MaterialEntry;
    typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs> TextureEntry;

    // src: PDB 1.10.155 (class, virtual slots 0 to 5, the size 0xd0)
    class IEntryDB
    {
    public:
        struct NotifyLoadDone;

        virtual ~IEntryDB();
        virtual void CancelLoads() = 0;
        virtual void FlushReleases() = 0;
        virtual bool DoLoadIfSameOrBetter(unsigned int) = 0;
        virtual void DoMergeLoadsFromTo(unsigned int, unsigned int) = 0;
        virtual unsigned int UserFlush(NotifyLoadDone*, unsigned int) = 0;

        uint8_t unknown008[0xc8];
    };

    // src: PDB 1.10.155 (struct template, bases, member ReleaseQueue and Release)
    template <class TTraits>
    struct EntryDBBase : protected EntryDBBaseUtil
    {
        void Release(MaterialEntry* apEntry)
        {
            if (ReleaseEntryAction(apEntry))
            {
                ReleaseQueue.Push(apEntry, 31);
            }
        }

        __declspec(align(128)) uint8_t unknown080[0x80];
        uint8_t unknown100[0x100500];
        EntryBucketQueue<MaterialEntry, 32> ReleaseQueue;
        uint8_t unknown100908[0x78];
    };

    // src: PDB 1.10.155 (struct template and QInstance)
    template <class T, class TOp>
    struct BSTSingletonSDM
    {
        static T& QInstance()
        {
            // the function-local static pinstanceS of BSTSingletonSDMBase<...>::QInstancePtr for this EntryDB (src: PDB 1.10.155); the shared map names no symbol there
            extern T* DAT_1458cf070;
            return *DAT_1458cf070;
        }
    };

    struct BSTSingletonSDMOpStaticBuffer;

    // src: PDB 1.10.155 (class template, bases and the virtual overrides)
    template <class TDBTraits>
    class EntryDB : public IEntryDB, public EntryDBBase<EntryDBTraits<TDBTraits, EntryDB<TDBTraits> > >,
                    public BSTSingletonSDM<EntryDB<TDBTraits>, BSTSingletonSDMOpStaticBuffer>
    {
    public:
        virtual void CancelLoads();
        virtual void FlushReleases();
        virtual bool DoLoadIfSameOrBetter(unsigned int aPriority);
        virtual void DoMergeLoadsFromTo(unsigned int auiFrom, unsigned int auiTo);
        virtual unsigned int UserFlush(IEntryDB::NotifyLoadDone* apNotify, unsigned int aMaxPriority);
    };

    typedef RHandleType<MaterialEntry, EntryDB<BSMaterialDB::DBTraits> > MaterialHandle;
    typedef RHandleType<TextureEntry, EntryDB<BSTextureDB::DBTraits> > TextureHandle;

    // src: PDB 1.10.155 (class template, member, the constructors, the destructor and the dereference)
    template <class TEntry, class TEntryDB>
    class RHandleType
    {
    public:
        RHandleType() : pEntry(0) {}
        ~RHandleType() { Release(pEntry); }

        TEntry* operator->() const { return pEntry; }

        TEntry* pEntry;

    private:
        static void Release(TEntry* apEntry)
        {
            if (apEntry)
            {
                TEntryDB::QInstance().Release(apEntry);
            }
        }
    };
}

namespace BSMaterialDB
{
    // src: PC_PDB_2019 0x141c9cfd0
    BSResource::ErrorCode Demand(const char* apNameText, BSResource::MaterialHandle& arResult, bool abForceReload);
}

// src: PDB 1.10.155 (class, base, members at their offsets, the size 0x1e0)
class BSShaderData : public BSIntrusiveRefCounted
{
public:
    uint8_t unknown004[0x38];
    float fWetnessControl_SpecScale_ShaderDataEntry;
    float fWetnessControl_SpecPowerScale_ShaderDataEntry;
    float fWetnessControl_SpecMin_ShaderDataEntry;
    float fWetnessControl_EnvMapScale_ShaderDataEntry;
    float fWetnessControl_FresnelPower_ShaderDataEntry;
    float fWetnessControl_Metalness_ShaderDataEntry;
    uint8_t unknown054[0x18c];
};

class BSDynamicTriShape;
class BSEffectShaderData;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSRenderPass;
class BSSegmentedTriShape;
class BSShaderAccumulator;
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
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiUpdateData;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;

// src: PDB 1.10.155 (class, base and virtual slots 2 to 39)
// src: PDB 1.10.155 (class, base, enumeration CopyType, the size 0x28)
class NiObjectNET : public NiObject
{
public:
    enum CopyType
    {
        COPY_NONE = 0,
        COPY_EXACT = 1,
        COPY_UNIQUE = 2
    };

    virtual ~NiObjectNET();

    static const NiRTTI ms_RTTI;
    static NiObjectNET::CopyType ms_eCopyType;
    static char ms_cAppendCharacter;

    uint8_t unknown010[0x18];
};

// src: PDB 1.10.155 (class, base and virtual slots 40 to 41)
class NiProperty : public NiObjectNET
{
public:
    virtual int Type() const = 0;
    virtual void Update(NiUpdateData& UpdateData);

    static const NiRTTI ms_RTTI;
};

// src: PDB 1.10.155 (class, base, virtual slot 42 and the Type override)
class NiShadeProperty : public NiProperty
{
public:
    virtual bool SetupGeometry(BSGeometry*);
    virtual int Type() const;

    static const NiRTTI ms_RTTI;
    static NiPointer<NiShadeProperty> ms_spDefault;
};

class BSShaderMaterial;

// src: PDB 1.10.155 (class, base, nested RenderPassArray, virtual slots 43 to 63, members at their offsets, the size 0x70)
class BSShaderProperty : public NiShadeProperty
{
public:
    class ForEachVisitor;

    // src: PDB 1.10.155 (class and member)
    class RenderPassArray
    {
    public:
        BSRenderPass* pPassList;
    };

    virtual ~BSShaderProperty();
    virtual BSShaderProperty::RenderPassArray* GetRenderPasses(BSGeometry*, unsigned int, BSShaderAccumulator*) = 0;
    virtual BSShaderProperty::RenderPassArray* GetRenderPasses_ShadowMapOrMask(BSGeometry*, unsigned int, BSShaderAccumulator*);
    virtual BSShaderProperty::RenderPassArray* GetRenderPasses_LocalMap(BSGeometry*, unsigned int, BSShaderAccumulator*);
    virtual BSRenderPass* CreateVatsMaskRenderPass(BSGeometry*);
    virtual unsigned short GetNumberofPasses(BSGeometry* apGeom);
    virtual BSRenderPass* GetRenderDepthPass(BSGeometry*);
    virtual bool CanMerge(const BSShaderProperty*) const;
    virtual void SetMaterialAlpha(float);
    virtual float QMaterialAlpha() const;
    virtual const BSFixedString& GetRootName() const;
    virtual int ForEachTexture(BSShaderProperty::ForEachVisitor&);
    virtual int QShader() const;
    virtual void ClearUnusedMaterialValues();
    virtual BSShaderProperty* ClarifyShader(BSGeometry*, bool, bool);
    virtual NiTexture* GetBaseTexture() const;
    virtual BSShaderProperty::RenderPassArray* GetWaterFogPassList(BSGeometry*);
    virtual bool AcceptsEffectData() const;
    virtual void PrecacheTextures();
    virtual unsigned int DetermineUtilityShaderDecl() const;
    virtual unsigned int GetMaterialType() const;
    virtual void DoClearRenderPasses();

    static const NiRTTI ms_RTTI;
    static BSFadeNode* pIsolateFadeNode;
    static float fDepthBiasUnit;
    static const int CLEAR_RENDER_PASS_STATE;

    float fAlpha;
    int iLastRenderPassState;
    unsigned __int64 ulFlags;
    BSShaderProperty::RenderPassArray kRenderPassList;
    BSShaderProperty::RenderPassArray kDebugRenderPassList;
    BSFadeNode* pFadeNode;
    BSEffectShaderData* pEffectData;
    BSShaderMaterial* pMaterial;
    unsigned int uiLastAccumTime;
    float fLODFade;
    BSNonReentrantSpinLock ClearRenderPassesLock;
};

namespace BSGraphics
{
    // src: PDB 1.10.155 (enumeration and enumerators)
    enum TextureAddressMode
    {
        TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T = 0,
        TEXTURE_ADDRESS_MODE_CLAMP_S_WRAP_T = 1,
        TEXTURE_ADDRESS_MODE_WRAP_S_CLAMP_T = 2,
        TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T = 3,
        TEXTURE_ADDRESS_MODE_COUNT = 4,
        TEXTURE_ADDRESS_MODE_DEFAULT = 0
    };
}

class BSLightingShaderMaterialEnvmap;

// src: PDB 1.10.155 (class, base, virtual slots 0 to 8, the size 0x38)
class BSShaderMaterial : public BSIntrusiveRefCounted
{
public:
    virtual ~BSShaderMaterial();
    virtual BSShaderMaterial* Create() const;
    virtual void CopyMembers(const BSShaderMaterial* apSource);
    virtual unsigned int ComputeCRC32(unsigned int auiUnique, bool) const;
    virtual BSShaderMaterial* GetDefault() const;
    virtual unsigned int GetFeature() const;
    virtual unsigned int GetType() const;
    virtual void ReceiveValuesFromRootMaterial(BSShaderProperty* apProp);
    virtual bool DoIsCopy(const BSShaderMaterial* apSource) const;

    static BSShaderMaterial* pDefault;

    uint8_t unknown00c[0x2c];
};

// src: PDB 1.10.155 (class, base, virtual slot 17 and the ReceiveValuesFromRootMaterial override, members at their offsets, the size 0xc0)
class BSLightingShaderMaterialBase : public BSShaderMaterial
{
public:
    virtual void ReceiveValuesFromRootMaterial(BSShaderProperty* apShaderProp);

    virtual ~BSLightingShaderMaterialBase();
    virtual const BSLightingShaderMaterialEnvmap* IsLightingShaderMaterialEnvmap() const;
    virtual void ClearTextures();
    virtual unsigned int GetTextures(NiTexture** apTextures, unsigned int auiArraySize) const;
    virtual void SaveBinary(NiStream& kStream);
    virtual void LoadBinary(NiStream& kStream);
    virtual void OnPrefetchTextures(BSResource::TextureHandle* apOutHandles, const BSTextureSet* apTextureSet) const;
    virtual void OnLoadTextureSet(const BSTextureSet* apTextureSet);
    virtual void OnLoadTextureSet(const BSTextureSet* apTextureSet, BSResource::TextureHandle* apInHandles);
    virtual void DoReceiveValuesFromRootMaterial(const BSShaderData& arRootData);

    static BSLightingShaderMaterialBase* pLightingDefault;

    NiColor kSpecularColor;
    NiPointer<NiTexture> spDiffuseTexture;
    NiPointer<NiTexture> spNormalTexture;
    NiPointer<NiTexture> spRimSoftLightingTexture;
    NiPointer<NiTexture> spSmoothnessSpecMaskTexture;
    NiPointer<NiTexture> spLookupTexture;
    BSGraphics::TextureAddressMode eTextureClampMode;
    NiPointer<BSTextureSet> spTextureSet;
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
    BSNonReentrantSpinLock LoadTextureSetLock;
};

// src: PC_PDB_2019 0x142826350
void BSLightingShaderMaterialBase::ReceiveValuesFromRootMaterial(BSShaderProperty* apShaderProp)
{
    if (apShaderProp->GetRootName().QLength() != 0)
    {
        BSResource::MaterialHandle hmaterial;
        if (BSMaterialDB::Demand(apShaderProp->GetRootName().QString(), hmaterial, false) == BSResource::EC_NONE)
        {
            BSShaderData* pData = hmaterial->Data; // Q14: the root shader data, kept for the bytes (the PDB lists no such local)
            bool bUnset = fWetnessControl_SpecScale > -1.0f ? fWetnessControl_SpecScale - (-1.0f) < 0.001f : (-1.0f) - fWetnessControl_SpecScale < 0.001f; // Q14: whether the wetness value is still unset, kept for the bytes (the PDB lists no such local)
            if (bUnset)
                fWetnessControl_SpecScale = pData->fWetnessControl_SpecScale_ShaderDataEntry;
            bUnset = fWetnessControl_SpecPowerScale > -1.0f ? fWetnessControl_SpecPowerScale - (-1.0f) < 0.001f : (-1.0f) - fWetnessControl_SpecPowerScale < 0.001f;
            if (bUnset)
                fWetnessControl_SpecPowerScale = pData->fWetnessControl_SpecPowerScale_ShaderDataEntry;
            bUnset = fWetnessControl_SpecMin > -1.0f ? fWetnessControl_SpecMin - (-1.0f) < 0.001f : (-1.0f) - fWetnessControl_SpecMin < 0.001f;
            if (bUnset)
                fWetnessControl_SpecMin = pData->fWetnessControl_SpecMin_ShaderDataEntry;
            bUnset = fWetnessControl_EnvMapScale > -1.0f ? fWetnessControl_EnvMapScale - (-1.0f) < 0.001f : (-1.0f) - fWetnessControl_EnvMapScale < 0.001f;
            if (bUnset)
                fWetnessControl_EnvMapScale = pData->fWetnessControl_EnvMapScale_ShaderDataEntry;
            bUnset = fWetnessControl_FresnelPower > -1.0f ? fWetnessControl_FresnelPower - (-1.0f) < 0.001f : (-1.0f) - fWetnessControl_FresnelPower < 0.001f;
            if (bUnset)
                fWetnessControl_FresnelPower = pData->fWetnessControl_FresnelPower_ShaderDataEntry;
            bUnset = fWetnessControl_Metalness > -1.0f ? fWetnessControl_Metalness - (-1.0f) < 0.001f : (-1.0f) - fWetnessControl_Metalness < 0.001f;
            if (bUnset)
                fWetnessControl_Metalness = pData->fWetnessControl_Metalness_ShaderDataEntry;
            DoReceiveValuesFromRootMaterial(*pData);
        }
    }
}
}   // namespace f4m_142826350
