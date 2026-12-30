#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "BSNonReentrantSpinLock.h"
#include <intrin.h>
#include "NiPointer.h"

// src: PC_PDB_2019 0x140645c50 (function name and the locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, I0, ...) are ours; bytes no
// member names are gaps named by their offset)

class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiAlphaProperty;
class NiCloningProcess;
class NiControllerManager;
class NiCullingProcess;
class NiGeometry;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiUpdateData;
class PerformOpFunc;
namespace BSGraphics
{
    class IndexBuffer;
}
namespace BSSkin
{
    class Instance;
}
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;

// src: PDB 1.10.155 (the constructor, the size, 0x10)
class NiRTTI
{
public:
    NiRTTI(const char* pcName, const NiRTTI* pkBaseRTTI);

    const char* m_pcName;          // 00
    const NiRTTI* m_pkBaseRTTI;    // 08
};


// src: PDB 1.10.155 (base, the constructors, the destructor, virtual slots 2 to 39 (overload groups in descending
// slot order), the parameters of the used members, the static member, the size, 0x10)
// src: PDB 1.10.155 (base, the destructor, the constructor, the static member ms_RTTI, the size, 0x28, gaps named by
// their offset)
class NiObjectNET : public NiObject
{
protected:
    NiObjectNET();

public:
    virtual ~NiObjectNET();

    static const NiRTTI ms_RTTI;

    uint8_t unknown010[0x18];
};

// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slots 40 to 57, the parameters of the used
// members, the static member, the size, 0x120, gaps named by their offset)
class NiAVObject : public NiObjectNET
{
protected:
    NiAVObject();

public:
    virtual ~NiAVObject();
    virtual void UpdateControllers(NiUpdateData& arData);
    virtual void PerformOp(PerformOpFunc& arOperation);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool bAppCulled);
    virtual NiAVObject* GetObjectByName(const class BSFixedString& kName);
    virtual void SetSelectiveUpdateFlags(bool& bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool& bRigid);
    virtual void UpdateDownwardPass(NiUpdateData& arData, unsigned int uFlags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData& arData, unsigned int uFlags);
    virtual void UpdateRigidDownwardPass(NiUpdateData& arData, unsigned int uFlags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData* apData);
    virtual void UpdateTransformAndBounds(NiUpdateData& arData);
    virtual void UpdateTransforms(NiUpdateData& arData);
    virtual void PreAttachUpdate(NiNode* pEventualParent, NiUpdateData& arData);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess&);

    static const NiRTTI ms_RTTI;

    uint8_t unknown028[0xf8];
};

template <class T> class NiTNewInterface;

// src: PDB 1.10.155 (the destructor, virtual slot 0, members, GetSize, GetEffectiveSize, GetAt, the size, 0x18)
template <class T, class T0>
class NiTArray
{
public:
    virtual ~NiTArray();

    unsigned int GetSize() const { return m_usSize; }
    unsigned int GetEffectiveSize() const { return m_usESize; }
    const T& GetAt(unsigned int i) const { return m_pBase[i]; }

private:
    T* m_pBase;                 // 08
    unsigned short m_usMaxSize; // 10
    unsigned short m_usSize;    // 12
    unsigned short m_usESize;   // 14
    unsigned short m_usGrowBy;  // 16
};

// src: PDB 1.10.155 (base, the size, 0x18)
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
};

// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slots 58 to 66 (overload groups in descending
// slot order), the parameters of the used members, the members, GetArrayCount, GetChildCount, GetAt, the static
// member, the size, 0x140)
class NiNode : public NiAVObject
{
public:
    NiNode(unsigned int uiNumChildren);

    virtual ~NiNode();
    virtual void AttachChild(NiAVObject* pkChild, bool bFirstAvail);
    virtual void InsertChildAt(unsigned int i, NiAVObject* pkChild);
    virtual void DetachChild(NiAVObject* pkChild);
    virtual void DetachChild(NiAVObject* pkChild, NiPointer<NiAVObject>& aspAVObject);
    virtual void DetachChildAt(unsigned int i);
    virtual void DetachChildAt(unsigned int i, NiPointer<NiAVObject>& aspAVObject);
    virtual void SetAt(unsigned int i, NiAVObject* pkChild);
    virtual void SetAt(unsigned int i, NiAVObject* pkChild, NiPointer<NiAVObject>& aspAVObject);
    virtual void UpdateUpwardPass(NiUpdateData& arData);

    unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
    unsigned int GetChildCount() const { return m_kChildren.GetEffectiveSize(); }
    NiAVObject* GetAt(unsigned int i) const { return m_kChildren.GetAt(i); }

    static const NiRTTI ms_RTTI;

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 120
    uint8_t unknown138[0x4];
    float fMeshLODFadeAmount;   // 13c
};

// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slots 40 to 41, the static member, the
// size, 0x28)
class NiProperty : public NiObjectNET
{
public:
    NiProperty();

    virtual int Type() const = 0;
    virtual void Update(NiUpdateData& UpdateData);

    static const NiRTTI ms_RTTI;
};

// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slots 58 to 65, the members, QProperty,
// the static member, the size, 0x160; gaps named by their offset)
class BSGeometry : public NiAVObject
{
public:
    BSGeometry();

    virtual ~BSGeometry();
    virtual void UpdatePropertyControllers(NiUpdateData& UpdateData);
    virtual class BSGeometrySegmentData* GetSegmentData() const;
    virtual void SetSegmentData(BSGeometrySegmentData*);
    virtual BSGraphics::IndexBuffer* GetCustomIndexBuffer() const;
    virtual class BSCombinedTriShape* IsBSCombinedTriShape();
    virtual class BSMergeInstancedTriShape* IsBSMergeInstancedTriShape();
    virtual class BSMultiIndexTriShape* IsMultiIndexTriShape();
    virtual unsigned int GetRenderableTris(unsigned int auiLODMode);

    NiProperty* QProperty(unsigned int auiIndex) const { return spProperties[auiIndex]; }

    static const NiRTTI ms_RTTI;

    uint8_t unknown120[0x10];
    NiPointer<NiProperty> spProperties[2];              // 130
    NiPointer<BSSkin::Instance> spSkinInstance;         // 140
    void* pRendererData;                                // 148
    unsigned __int64 uiVertexDesc;                      // 150
    unsigned char ucType;                               // 158
    bool Registered;                                    // 159
    uint8_t unknown15a[0x6];
};

// src: PDB 1.10.155 (enumeration, the enumerators)
enum ENUM_LOD_MULT
{
    LOD_MULT_NONE = 0,
    LOD_MULT_OBJECTS = 1,
    LOD_MULT_ITEMS = 2,
    LOD_MULT_ACTORS = 3,
    LOD_MULT_TREES = 4,
    LOD_MULT_LANDSCAPE = 5,
    LOD_MULT_DISTANTLOD = 6,
    LOD_MULT_ACTOR_BODY_PART = 7,
    LOD_MULT_RENDEREDMENU = 8,
    LOD_MULT_INVISIBLE = 9,
    LOD_MULT_SKY_CELL = 10,
    LOD_MULT_TOTAL = 11
};

class Sky;
class NiTexture;

// src: PDB 1.10.155 (struct, the ArgsType nested struct with its constructors and their parameters and members,
// Destroy; the DataType nested type is in our words)
namespace BSModelDB
{
    // src: PDB 1.10.155 (struct DBTraits, the ArgsType nested struct)
    struct DBTraits
    {
        typedef NiPointer<NiNode> DataType;

        struct ArgsType
        {
            ArgsType();
            ArgsType(ENUM_LOD_MULT aeLODFadeMult, bool abPrepareAfterLoad, bool abFaceGenModel, unsigned int auiTextureLoadLevel,
                     bool abUseErrorMarker, bool abPerformProcess, bool abCreateFadeNode, bool abLoadTextures)
                : eLODFadeMult(aeLODFadeMult), uiLoadLevel(auiTextureLoadLevel), bPrepareAfterLoad(abPrepareAfterLoad),
                  bFaceGenModel(abFaceGenModel), bUseErrorMarker(abUseErrorMarker), bPerformProcess(abPerformProcess),
                  bCreateFadeNode(abCreateFadeNode), bLoadTextures(abLoadTextures)
            {
            }
            ArgsType(const ArgsType& aRhs);
            ~ArgsType() {}
            const ArgsType& operator=(const ArgsType& aRhs);

            ENUM_LOD_MULT eLODFadeMult;      // 00
            unsigned int uiLoadLevel;        // 04
            bool bPrepareAfterLoad : 1;      // 08 bit 0
            bool bFaceGenModel : 1;          // 08 bit 1
            bool bUseErrorMarker : 1;        // 08 bit 2
            bool bPerformProcess : 1;        // 08 bit 3
            bool bCreateFadeNode : 1;        // 08 bit 4
            bool bLoadTextures : 1;          // 08 bit 5
            uint8_t unknown009[0x3];
        };

        static void Destroy(NiPointer<NiNode>&);
    };
}

// src: PDB 1.10.155 (the bases, the destructor, the constructor, virtual slots 1 to 2, the member, InitSkyObj
// with its parameter, the size, 0x10)
class SkyObject
{
public:
    SkyObject();

    virtual ~SkyObject();
    virtual NiNode* GetRoot() const;
    virtual void Update(Sky*, float);

    void InitSkyObj(NiNode* apSkyRoot);

    NiPointer<NiNode> spRoot;   // 08
};

// src: PDB 1.10.155 (base, the static member, the members, the destructor, the constructor, Init, the size,
// 0x518; gaps named by their offset)
class Clouds : public SkyObject
{
public:
    Clouds();

    virtual ~Clouds();

    void Init(NiNode* apSkyRoot);

    void SetNumLayers(int aiNumLayers)
    {
        if (aiNumLayers > MAX_LAYERS) aiNumLayers = MAX_LAYERS;
        usNumLayers = static_cast<unsigned short>(aiNumLayers);
    }

    static const int MAX_LAYERS = 32;

    NiPointer<BSGeometry> spClouds[32];   // 10
    uint8_t unknown110[0x400];
    unsigned short usNumLayers;           // 510
    bool bForceUpdate;                    // 512
    uint8_t unknown513[0x5];
};

namespace BSResource
{
    // src: PDB 1.10.155 (enumeration, the enumerators)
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

    // src: PDB 1.10.155 (struct, the size, 0x18, gaps named by their offset)
    struct EntryBase
    {
        uint8_t unknown000[0x18];
    };

    // src: PDB 1.10.155 (struct, the members, ReleaseEntryAction with its parameter, the size, 0x10)
    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);

        Location* pRootLocation;              // 00
        unsigned int ResourcePriorityBase;    // 08
        bool bAllowDeadLoadSkipping;          // 0c
        uint8_t unknown00d[0x3];
    };

    template <class T, class T0> class Entry;

    // src: PDB 1.10.155 (struct template, the CArgs nested struct with its members)
    template <class TDBTraits, class TDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
            typename TDBTraits::ArgsType UserArgs;   // 00
            uint8_t unknown00c[0x4];
            uint8_t unknown010[0x8];
        };

        typedef Entry<typename TDBTraits::DataType, CArgs> EntryType;
    };

    // src: PDB 1.10.155 (base, the members, the size, 0x30)
    template <class T, class T0>
    class Entry : public EntryBase
    {
    public:
        Entry* pNext;          // 18
        T Data;                // 20
        unsigned int UserFlags;   // 28
    };

    // src: PDB 1.10.155 (struct, the members, Push with its parameter, the size, 0x18)
    template <class TEntry>
    class EntryQueue
    {
    public:
        void Push(TEntry* apEntry);

        BSNonReentrantSpinLock Lock;   // 00
        uint8_t unknown004[0x4];
        TEntry* pHead;                 // 08
        TEntry** ppTail;               // 10
    };

    // src: PDB 1.10.155 (struct, the members, Push and PushAbsolute with their parameters, the size, 0x3008
    // for 512 buckets)
    template <class TEntry, unsigned int BucketCount>
    class EntryBucketQueue
    {
    public:
        void Push(TEntry* apEntry, unsigned int auiStepDelay)
        {
            PushAbsolute(apEntry, uiStep + auiStepDelay);
        }
        void PushAbsolute(TEntry* apEntry, unsigned int auiBucket)
        {
            Buckets[auiBucket % BucketCount].Push(apEntry);
        }
        unsigned int UpdateStep();

        EntryQueue<TEntry> Buckets[BucketCount];   // 00
        volatile unsigned int uiStep;              // 3000 for 512 buckets
    };

    template <class TTraits>
    class EntryDB;

    // pinstanceS of this EntryDB's singleton (src: PDB 1.10.155), a global with no shared-map name, read at
    // its use through its placeholder
    extern EntryDB<BSModelDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSModelDB;
}

// src: PDB 1.10.155 (struct template)
template <class T> struct BSTSingletonSDMOpStaticBuffer
{
};

// src: PDB 1.10.155 (class template, QInstance returning the instance, InitSDM and KillSDM declared only;
// the one instance's singleton pointer is read inside QInstance through its placeholder)
template <class T, class TOp>
class BSTSingletonSDM
{
public:
    static T& QInstance() { return *BSResource::BSTSingletonSDMBase_pinstanceS_BSModelDB; }
    static void InitSDM();
    static void KillSDM();
};

namespace BSResource
{
    // src: PDB 1.10.155 (struct, the base, Release with its parameter, the member, the size, 0x8b680; gaps
    // named by their offset)
    template <class TTraits>
    struct EntryDBBase : protected EntryDBBaseUtil
    {
        void Release(typename TTraits::EntryType* apEntry)
        {
            if (EntryDBBaseUtil::ReleaseEntryAction(apEntry))
            {
                ReleaseQueue.Push(apEntry, 511);
            }
        }

        uint8_t unknown010[0x88600 - 0x10];
        EntryBucketQueue<typename TTraits::EntryType, 512> ReleaseQueue;   // 88600
        uint8_t unknown8b608[0x78];
    };

    // src: PDB 1.10.155 (class, virtual slots 0 to 5, the nested class NotifyLoadDone; the gap to the next
    // base of EntryDB at 0x100 named by its offset)
    class IEntryDB
    {
    public:
        class NotifyLoadDone;

        virtual ~IEntryDB();
        virtual void CancelLoads() = 0;
        virtual void FlushReleases() = 0;
        virtual bool DoLoadIfSameOrBetter(unsigned int) = 0;
        virtual void DoMergeLoadsFromTo(unsigned int, unsigned int) = 0;
        virtual unsigned int UserFlush(NotifyLoadDone*, unsigned int) = 0;

        uint8_t unknown008[0xf8];
    };

    // src: PDB 1.10.155 (class, the bases, the size, 0x8b800; the gap between the bases named by its offset)
    template <class TTraits>
    class EntryDB : public IEntryDB, public EntryDBBase<EntryDBTraits<TTraits, EntryDB<TTraits> > >,
        public ::BSTSingletonSDM<EntryDB<TTraits>, ::BSTSingletonSDMOpStaticBuffer<EntryDB<TTraits> > >
    {
    };

    // src: PDB 1.10.155 (class, the member, the constructors, the destructor, Release and Acquire with their
    // parameters, GetPtr, the dereference, the comparison)
    template <class TEntry, class TEntryDB>
    class RHandleType
    {
    public:
        RHandleType() : pEntry(0) {}
        RHandleType(const RHandleType& arOther);
        RHandleType(TEntry* apEntry);
        RHandleType(RHandleType&& arOther);
        ~RHandleType()
        {
            Release(pEntry);
        }

        RHandleType& operator=(const RHandleType& arOther);
        RHandleType& operator=(TEntry* apEntry);
        RHandleType& operator=(RHandleType&& arOther);

        TEntry* GetPtr() const { return pEntry; }
        TEntry& operator*() const { return *pEntry; }
        TEntry* operator->() const { return pEntry; }
        bool operator!() const { return pEntry == 0; }
        bool operator==(TEntry* apEntry) const;
        bool operator==(const RHandleType& arOther) const;
        bool operator!=(TEntry* apEntry) const;
        bool operator!=(const RHandleType& arOther) const;

        TEntry* pEntry;   // 00

    private:
        static void Release(TEntry* apEntry)
        {
            if (apEntry) TEntryDB::QInstance().Release(apEntry);
        }
        static TEntry* Acquire(TEntry* const& arEntry);
    };
}

namespace BSModelDB
{
    // src: PC_PDB_2019 0x141c8df60 (parameters)
    BSResource::ErrorCode Demand(const char* apNameText,
                                 BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,
                                     BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,
                                     BSResource::EntryDB<BSModelDB::DBTraits> >& arResult,
                                 const BSModelDB::DBTraits::ArgsType& arArgs);
}

// BSSkyShaderProperty::uiCurrentCloudLayer (src: PDB 1.10.155), a static member with no shared-map name,
// written through its placeholder
extern unsigned int BSSkyShaderProperty_uiCurrentCloudLayer;
// BSSkyShaderProperty::ms_RTTI (src: PDB 1.10.155), a static member with no shared-map name, read through
// its placeholder
extern const NiRTTI BSSkyShaderProperty_ms_RTTI;

// src: PC_PDB_2019 0x140645c50
void Clouds::Init(NiNode* apSkyRoot)
{
    InitSkyObj(apSkyRoot);
    BSSkyShaderProperty_uiCurrentCloudLayer = 0;

    BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,
        BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BSModelDB::DBTraits> > handle;

    if (BSModelDB::Demand("Meshes\\Sky\\Clouds.nif", handle,
                          BSModelDB::DBTraits::ArgsType(LOD_MULT_NONE, true, false, 0, true, true, false, true)) == BSResource::EC_NONE)
    {
        NiNode* pkCloudsRoot = handle->Data;  // Q14: the clouds root, kept for the bytes (the PDB lists no such local; written as handle->Data in both uses the target DIFFERS)
        apSkyRoot->AttachChild(spRoot, true);

        unsigned int uiArrayCount = pkCloudsRoot->GetArrayCount();  // Q14: the child count, kept for the bytes (the PDB lists no such local; read in the loop condition the target DIFFERS)
        unsigned int uiNumLayers = 0;
        for (unsigned int uiChild = 0; uiChild < uiArrayCount; ++uiChild)
        {
            NiAVObject* pkChild = pkCloudsRoot->GetAt(uiChild);
            BSGeometry* pkGeometry = pkChild ? pkChild->IsGeometry() : 0;
            if (pkGeometry && pkGeometry->QProperty(1) && pkGeometry->QProperty(1)->GetRTTI() == &BSSkyShaderProperty_ms_RTTI)
            {
                spClouds[uiNumLayers] = pkGeometry;
                spRoot->AttachChild(spClouds[uiNumLayers], true);
                if (++uiNumLayers >= MAX_LAYERS) break;
            }
        }
        SetNumLayers(uiNumLayers);
    }
}
