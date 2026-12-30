#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTEventSource.h"
#include "BSTArray_inst.h"
#include "BSSimpleList.h"
#include "TESForm.h"
#include "BaseFormComponent.h"
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "BSSpinLock.h"
#include "shared/BSStringT.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "shared/DFALL.h"
#include "shared/HandleManager.h"
#include "BSTSingletonSDM.h"
#include "types/EffectItem.h"
#include "types/MagicCaster.h"

// src: PC_PDB_2019 0x140114ad0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, I0, ...) are ours; bytes no
// member names are gaps named by their offset)

class TESObjectCELL;
class TESWorldSpace;

// src: PDB 1.10.155 (WorldToCellCoordInt and its parameter, its name)
inline int WorldToCellCoordInt(int aiVal) { return aiVal >> 12; }

// src: PC_PDB_2019 0x1400678c0 (WorldToCellCoord and its parameter); src: PDB 1.10.155 (its name)
inline int WorldToCellCoord(float afVal)
{
    float fTruncated = static_cast<float>(static_cast<int>(afVal));
    float fDifference = afVal - fTruncated;
    return WorldToCellCoordInt(static_cast<int>(fDifference >= 0.0f ? fTruncated : fTruncated - 1.0f));
}

class TESFullName : public BaseFormComponent
{
public:
    virtual unsigned int GetFullNameLength() const;
    virtual const char* GetFullName() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();

    static const unsigned int uiComponentType;

    unsigned char unknown008[0x8];
};


// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slots 7 to 9 (overload groups in descending slot order), the overrides declared, static members, the size, 0x10, gaps named by their offset)
class TESTexture : public BaseFormComponent
{
public:
    TESTexture();

    virtual ~TESTexture();
    virtual unsigned int GetMaxAllowedSize();
    virtual const char* GetAsNormalFile(BSStringT<char, -1, DynamicMemoryManagementPol>& aOutFilename) const;
    virtual const char* GetDefaultPath() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();

    static const unsigned int uiComponentType;

    unsigned char unknown008[0x8];
};

// src: PDB 1.10.155 (bases, the constructor, method GetCellFromKey, parameter names, static members, the size, 0x2d0, gaps named by their offset)
class TESWorldSpace : public TESForm, public TESFullName, public TESTexture
{
public:
    TESWorldSpace();

    TESObjectCELL* GetCellFromKey(unsigned int auiKey) const;
    TESObjectCELL* GetSkyCell();

    static const unsigned int uiTypeID;
    static BSSpinLock PersistentDataLock;
    static int iMinLowResMaxHeight;

    unsigned char unknown040[0x290];
};

// src: PDB 1.10.155 (class, the size, 0xf0, and the member at its offset)
class TESObjectCELL : public TESForm
{
public:
    unsigned char unknown020[0x20];
    unsigned short sCellFlags;  // 40
    unsigned char unknown042[0xae];
};

// src: PDB 1.10.155 (class, method GetWorldSpace, the size, 0x138)
class TES
{
public:
    TESWorldSpace* GetWorldSpace() const;
    bool IsCellLoaded(TESObjectCELL* apCell, bool abLoad);

    unsigned char unknown000[0x138];
};

// a .data pointer with no name in the shared map: the game world instance (src: PDB 1.10.155)
extern TES* tes_2;

// a string literal with no name in the shared map: the empty cell name (src: PDB 1.10.155)
extern const char str_empty[];

class BGSAddonNode;
struct BGSHotloadCompletedEvent;
class TESBoundObject;
class TESDataHandler;
class TESFile;
class TESFileCollection;
class TESForm;
class TESObjectCELL;
class TESObjectList;   // no PDB type record: the class key is not known
class TESObjectREFR;
class TESRegionDataManager;
class TESRegionList;
class TESWorldSpace;
template <int I0, int I1> class BSUntypedPointerHandle;
template <class T0> class NiPointer;
template <class T0> class NiTListItem;
template <class T0> class NiTMallocInterface;


// src: PDB 1.10.155 (class, base, the size, 0x20)
class TESObject : public TESForm
{
};

// src: PDB 1.10.155 (class, bases, the size, 0x68, gaps named by their offset)
class TESBoundObject : public TESObject
{
public:
    unsigned char unknown020[0x48];
};

// src: PDB 1.10.155 (class, base)
class BGSExplosion : public TESBoundObject
{
};

// src: PDB 1.10.155 (class, bases, method GetWorldSpace, the size, 0x110, gaps named by their offset)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESWorldSpace* GetWorldSpace() const;

    unsigned char unknown030[0xe0];
};

struct SpawnExplosionData;

// src: PDB 1.10.155 (class, base, method SpawnExplosion, the size, 0x600, gaps named by their offset)
class Explosion : public TESObjectREFR
{
public:
    static Explosion* SpawnExplosion(SpawnExplosionData& arData);

    unsigned char unknown110[0x4f0];
};

// src: PDB 1.10.155 (struct, the size, 0x10, 16-byte aligned); the four components are named x, y, z, w
struct __declspec(align(16)) NiPoint4
{
    // Q14: component-wise copy assignment; the matrix row copy goes through it, which gives the original's frame
    NiPoint4& operator=(const NiPoint4& arOther) { x = arOther.x; y = arOther.y; z = arOther.z; w = arOther.w; return *this; }

    float x;
    float y;
    float z;
    float w;
};

// src: PDB 1.10.155 (class, member, method FromEulerAnglesZYX and its parameters, the size, 0x30; the statics are the PDB's)
class NiMatrix3
{
public:
    void FromEulerAnglesZYX(float fZAngle, float fYAngle, float fXAngle);

    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (struct, members, the constructor, the size, 0x90)
class MagicItem;
struct SpawnExplosionData
{
    // Q14: the constructor clears the six optional pointers and sets the scale; the caller fills the rest
    SpawnExplosionData() : pOwnerRef(0), pExplodedRef(0), pSpawnRef(0), pSpell(0), pEffect(0), pCaster(0), fScale(1.0f) {}

    BGSExplosion* pExplosionBase;  // 00
    TESObjectCELL* pCell;          // 08
    TESObjectREFR* pOwnerRef;      // 10
    TESObjectREFR* pExplodedRef;   // 18
    TESObjectREFR* pSpawnRef;      // 20
    MagicItem* pSpell;                  // 28
    EffectItem* pEffect;                 // 30
    MagicCaster* pCaster;                 // 38
    NiPoint3 Origin;               // 40
    unsigned char unknown04c[0x4];
    NiMatrix3 Rotation;            // 50
    float fScale;                  // 80
    unsigned char unknown084[0xc];
};


// src: PDB 1.10.155 (class template, method CreateHandle and its parameter)
template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apPtr);
};

// a .data pointer with no name in the shared map: the player reference (src: PDB 1.10.155)
extern TESObjectREFR* pPlayer_2;

// the null handle (src: PDB 1.10.155)
extern const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;



// src: PDB 1.10.155 (the class template, from its instance BSTSingletonSDMBase<BSTSDMTraits<TESDataHandler, BSTSingletonSDMOpStaticBuffer<TESDataHandler> > > (the parameter names are ours), bases, the destructor, the constructors, the copy assignment, the size, 0x1, gaps named by their offset)
template <class T0>
struct BSTSingletonSDMBase : public T0, private BSTSingletonSDMOpStaticBuffer<TESDataHandler>
{
    BSTSingletonSDMBase(const BSTSingletonSDMBase<T0>&);
    BSTSingletonSDMBase();
    ~BSTSingletonSDMBase();
    const BSTSingletonSDMBase<T0>& operator=(const BSTSingletonSDMBase<T0>&);

    unsigned char unknown000[0x1];
};


// src: PDB 1.10.155 (the class template, from its instance NiTArray<TESObjectCELL*, NiTMallocInterface<TESObjectCELL*> > (the parameter names are ours), the destructor, the constructors, the copy assignment, parameter names, the size, 0x18, gaps named by their offset)
template <class T0, class T1>
class NiTArray
{
public:
    NiTArray(const NiTArray<T0, T1>&);
    NiTArray(unsigned int, unsigned int);
    NiTArray<T0, T1>& operator=(const NiTArray<T0, T1>&);

    virtual ~NiTArray();

    unsigned char unknown008[0x10];
};

// src: PDB 1.10.155 (the class template, from its instance NiTPrimitiveArray<TESObjectCELL*> (the parameter names are ours), base, the constructor, parameter names, the size, 0x18)
template <class T0>
class NiTPrimitiveArray : public NiTArray<T0, NiTMallocInterface<T0> >
{
public:
    NiTPrimitiveArray(unsigned int, unsigned int);
};

// src: PDB 1.10.155 (the class template, from its instance NiTListBase<DFALL<NiTListItem<TESForm*> >, TESForm*> (the parameter names are ours), the destructor, the constructors, the copy assignment, the members used, at their offsets, the size, 0x18, gaps named by their offset)
template <class T0, class T1>
class NiTListBase
{
public:
    NiTListBase(const NiTListBase<T0, T1>&);
    NiTListBase();
    ~NiTListBase();
    NiTListBase<T0, T1>& operator=(const NiTListBase<T0, T1>&);

    NiTListItem<T1>* m_pkHead;
    NiTListItem<T1>* m_pkTail;
    unsigned char unknown010[0x8];
};

// src: PDB 1.10.155 (the class template, from its instance NiTPointerListBase<DFALL<NiTListItem<TESForm*> >, TESForm*> (the parameter names are ours), base, the destructor, the size, 0x18)
template <class T0, class T1>
class NiTPointerListBase : public NiTListBase<T0, T1>
{
public:
    ~NiTPointerListBase();
};

// src: PDB 1.10.155 (the class template, from its instance NiTList<TESForm*> (the parameter names are ours), base, the size, 0x18)
template <class T0>
class NiTList : public NiTPointerListBase<DFALL<NiTListItem<T0> >, T0>
{
};

// src: PDB 1.10.155 (the destructor, the constructor, members at their offsets, the size, 0x30)
class TESFileCollection
{
public:
    TESFileCollection();
    ~TESFileCollection();

    BSTArray<TESFile*, BSTArrayHeapAllocator> FileA;
    BSTArray<TESFile*, BSTArrayHeapAllocator> SmallFileA;
};

// src: PDB 1.10.155 (bases, the destructor, the constructor, method CreateExplosionAtLocation, parameter names, the members used, at their offsets, static members, the size, 0x1020, gaps named by their offset)
class TESDataHandler : public BSTEventSource<BGSHotloadCompletedEvent>, public BSTSingletonSDM<TESDataHandler, BSTSingletonSDMOpStaticBuffer>
{
public:
    TESDataHandler();
    ~TESDataHandler();

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > CreateExplosionAtLocation(TESBoundObject* apObject, const NiPoint3& aLocation, const NiPoint3& aDirection, TESObjectCELL* apInterior, TESWorldSpace* apWorld);

    static const char* pMainArchiveSuffixC;
    static const char* pTexturesArchivesSuffixC;
    static const char* pGeometryPSGSuffixC;
    static const char* pGeometryCSGSuffixC;
    static const char* pCDXSuffixC;
    static const char* pVoiceArchivePreLangSuffixC;
    static const char* pVoiceArchivePostLangSuffixC;
    static bool bSaveLoad;
    static bool bPromoteReferences;
    static bool bConstructingObject;
    static bool bHotLoading;
    static NiPointer<TESObjectREFR> spBarterContainer;

    TESObjectList* pObjectList;
    BSTArray<TESForm*, BSTArrayHeapAllocator> pFormArrayA[159];
    TESRegionList* pRegionList;
    NiTPrimitiveArray<TESObjectCELL*> arrayInteriorCells;
    NiTPrimitiveArray<BGSAddonNode*> arrayAddonNodes;
    NiTList<TESForm*> listBadForms;
    unsigned int iNextID;
    TESFile* pActiveFile;
    BSSimpleList<TESFile*> listFiles;
    TESFileCollection CompiledFileCollection;
    BSTArray<unsigned int, BSTArrayHeapAllocator> ReleasedFormIDArray;
    bool bMasterSave;
    bool bBlockSave;
    bool bSaveLoadGame;
    bool bAutoSaving;
    bool bExportingPlugin;
    bool bClearingData;
    bool bHasDesiredFiles;
    bool bCheckingModels;
    bool bLoadingFiles;
    bool bDontRemoveIDs;
    unsigned char ucGameSettingsLoadState;
    TESRegionDataManager* pRegionDataManager;
};

// src: PC_PDB_2019 0x140114fe0
BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > TESDataHandler::CreateExplosionAtLocation(TESBoundObject* apObject, const NiPoint3& aLocation, const NiPoint3& aDirection, TESObjectCELL* apInterior, TESWorldSpace* apWorld)
{
    Explosion* pExplosion = 0;  // Q14: spawned explosion, kept for the bytes (the PDB lists no such local)
    if (apObject && apObject->cFormType == 0x5a)
    {
        TESObjectCELL* pCell;  // Q14: target cell, kept for the bytes (the PDB lists no such local)
        if (apWorld)
        {
            short sCellX = static_cast<short>(WorldToCellCoord(aLocation.x));  // Q14: cell column, kept for the bytes (the PDB lists no such local)
            short sCellY = static_cast<short>(WorldToCellCoord(aLocation.y));  // Q14: cell row, kept for the bytes (the PDB lists no such local)
            pCell = apWorld->GetCellFromKey((static_cast<short>(sCellX) << 16) | static_cast<unsigned short>(sCellY));
            if (!pCell || !tes_2->IsCellLoaded(pCell, false))
            {
                if (apWorld == pPlayer_2->GetWorldSpace())
                    pCell = apWorld->GetSkyCell();
            }
        }
        else
        {
            pCell = apInterior;
        }
        if (pCell && tes_2->IsCellLoaded(pCell, false))
        {
            NiMatrix3 rot;
            rot.FromEulerAnglesZYX(aDirection.z, aDirection.y, aDirection.x);
            SpawnExplosionData data;
            data.pExplosionBase = static_cast<BGSExplosion*>(apObject);
            data.pCell = pCell;
            data.Origin = aLocation;
            data.Rotation = rot;
            pExplosion = Explosion::SpawnExplosion(data);
            if (pExplosion && (pExplosion->m_uiRefCount & 0x3ff) == 0)
                return BSUntypedPointerHandle_21_5_hNull;
        }
    }
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(pExplosion);
}

