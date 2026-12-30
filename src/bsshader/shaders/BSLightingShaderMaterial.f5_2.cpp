// Functions of bsshader/shaders/BSLightingShaderMaterial in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "BSNonReentrantSpinLock.h"
#include "shared/NiColor.h"
#include "BSFixedString.h"
#include "NiPointer.h"
#include "NiObjectNET.h"
#include "types/NiStream.h"
#include "types/BSShaderData.h"
#include "types/BSShaderProperty.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSEffectShaderData.h"
#include "types/BSFadeNode.h"
#include "types/BSGeometry.h"
#include "types/BSLines.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSRenderPass.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/BSTriShape.h"
#include "types/NiCloningProcess.h"
#include "types/NiControllerManager.h"
#include "types/NiGeometry.h"
#include "types/NiNode.h"
#include "types/NiObjectGroup.h"
#include "types/NiParticleSystem.h"
#include "types/NiParticles.h"
#include "types/NiRTTI.h"
#include "types/NiSwitchNode.h"
#include "types/NiTriBasedGeom.h"
#include "types/NiTriShape.h"
#include "types/NiTriStrips.h"
#include "types/NiUpdateData.h"
#include "types/bhkNPCollisionObject.h"
#include "types/NiProperty.h"
#include "types/NiShadeProperty.h"
#include "types/BSShaderMaterial.h"
#include "types/BSLightingShaderMaterialEnvmap.h"
#include "types/BSLightingShaderMaterialBase.h"

// @f4 0x142826350  bsshader/shaders/BSLightingShaderMaterial.cpp:292
// Copies the wetness control values from the root material named by a shader property when they are still at
// their unset value, then lets this material receive the root values it uses.
// src: PC_PDB_2019 0x142826350


namespace BSStringPool
{
    class Entry;
}


class NiTexture;
class BSTextureSet;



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
            extern T* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
            return *BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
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


class BSShaderAccumulator;
class NiLight;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNiCollisionObject;
class bhkRigidBody;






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
