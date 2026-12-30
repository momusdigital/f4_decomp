#define BSTARRAY_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS

#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "BSTEventSource.h"
#include "BSTSingletonSDM.h"
#include "BSTSingletonImplicit.h"
#include "Setting.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiPointer.h"
#include "BSIntrusiveRefCounted.h"
#include "BSHandleRefObject.h"
#include "BaseFormComponent.h"
#include "TESFileContainer.h"
#include "OBJ_REFR.h"
#include "BSScript_IVirtualMachine.h"
#include "BSFixedString.h"

// Thread-local flags and context (etMemContextS declared in Setting.h)
extern __declspec(thread) bool TESDataHandler_bHotLoading;     // TESDataHandler::bHotLoading
extern __declspec(thread) bool TESDataHandler_bConstructingObject;     // TESDataHandler::bConstructingObject
extern __declspec(thread) bool TESDataHandler_bPromoteReferences;     // TESDataHandler::bPromoteReferences
extern __declspec(thread) uint32_t BGSSaveLoadGame_iThreadSpecificFlags; // thread load flags

enum ENUM_FORM_ID
{
    NO_FORM = 0,
    TES4_ID = 1,
    GMST_ID = 3,
    ARMO_ID = 29,
    NAVI_ID = 62,
    CELL_ID = 63,
    REFR_ID = 64,
    ACHR_ID = 65,
    PMIS_ID = 66,
    PARW_ID = 67,
    PGRE_ID = 68,
    PBEA_ID = 69,
    PFLA_ID = 70,
    PCON_ID = 71,
    PBAR_ID = 72,
    PHZD_ID = 73,
    WRLD_ID = 74,
    LAND_ID = 75,
    NAVM_ID = 76,
    DIAL_ID = 78,
    INFO_ID = 79,
    QUST_ID = 80,
    IDLE_ID = 81,
    CPTH_ID = 100,
    ARMA_ID = 105,
    DOBJ_ID = 110,
    DFOB_ID = 111,
    DLVW_ID = 121,
    PKIN_ID = 139,
    RFGP_ID = 140,
    LAYR_ID = 142,
    SCCO_ID = 150,
    NOCM_ID = 154,
    OVIS_ID = 158,
    FORM_ID_COUNT = 159
};

enum CHUNK_ID
{
    NO_CHUNK = 0,
    EDID_ID = 0x44494445,
    ONAM_ID = 0x4d414e4f,
    TNAM_ID = 0x4d414e54
};

enum MEM_CONTEXT
{
    MC_NM_DATA       = 0x48,
    MC_NM_METADATA   = 0x49,
    MC_GAME_FORMS    = 0x62,
    MC_GAME_SETTINGS = 0x63,
    MC_GAME_REF      = 0x64,
    MC_GAME_ACTOR    = 0x65,
    MC_GAME_CELL     = 0x67,
    MC_GAME_TERRAIN  = 0x69,
    MC_AI_DIALOGUE   = 0x72
};

enum DIALOGUE_TYPE
{
    DT_PLAYERDIALOGUE = 0
};

enum PROCESS_TYPE
{
    PROCESS_TYPE_LOW = 3
};

class BGSAddonNode;
class BGSLoadFormBuffer;
class BGSPreviewTransform;
class BGSSaveFormBuffer;
class BGSSoundTagComponent;
class ExtraDataList;
class HandleManager;
class NavMesh;
class NavMeshArray;
class NavMeshInfoMap;
class PlayerCharacter;
class ProcessLists;
class TBO_InstanceData;
class TESBoundObject;
class TESFile;
class TESObjectCELL;
class TESObjectLAND;
class TESObjectList;
class TESObjectREFR;
class TESQuest;
class TESRegionDataManager;
class TESRegionList;
class TESTopic;
class TESTopicInfo;
class TESWorldSpace;
struct FORM;
struct FORM_GROUP;

namespace BGSMod { namespace Template { class Items; } }

template <class T0, class T1> struct BSTDefaultScatterTable;
template <class T0, class T1, template <class, class> class T2> class BSTHashMap;

unsigned int BSTArray_TESForm_BSTArrayHeapAllocator_Add_TESWorldSpace(BSTArray<TESForm*, BSTArrayHeapAllocator>*, TESWorldSpace*);
bool BSTArray_TESForm_BSTArrayHeapAllocator_Insert_TESTopic(BSTArray<TESForm*, BSTArrayHeapAllocator>*, unsigned int, TESTopic*);

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aMemContext, bool abOverridable, const char* apFile, int aiLine)
    {
        Enter(aMemContext, abOverridable, apFile, aiLine);
    }

    ~AutoMemContext()
    {
        Leave();
    }

    void Enter(MEM_CONTEXT aMemContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS);
        etMemContextS = static_cast<uint32_t>(aMemContext);
    }

    void Leave()
    {
        etMemContextS = static_cast<uint32_t>(iOldMemContext);
    }

    MEM_CONTEXT iOldMemContext;
};

struct AutoSetConstructingObjectFlag
{
    AutoSetConstructingObjectFlag() { TESDataHandler_bConstructingObject = true; }
    ~AutoSetConstructingObjectFlag() { TESDataHandler_bConstructingObject = false; }
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObj)
    {
        if (apObj)
        {
            _InterlockedIncrement(reinterpret_cast<long*>(&apObj->uiRefCount));
        }
    }

    static void Release(T* apObj)
    {
        if (apObj && apObj->DecRef() == 0)
        {
            delete apObj;
        }
    }
};

template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apObj) : pPtr(apObj) { RefCountPolicy<T>::Acquire(pPtr); }
    BSTSmartPointer(const BSTSmartPointer& arRhs) : pPtr(arRhs.pPtr) { RefCountPolicy<T>::Acquire(pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        if (pPtr != arRhs.pPtr)
        {
            RefCountPolicy<T>::Release(pPtr);
            pPtr = arRhs.pPtr;
            RefCountPolicy<T>::Acquire(pPtr);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

template <int V0, int V1>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
    static const BSUntypedPointerHandle<V0, V1> hNull;
};

template <class T, class HandleImpl = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public HandleImpl
{
public:
    BSPointerHandle() { this->iBits = 0; }
    BSPointerHandle(const HandleImpl& arOther) { this->iBits = arOther.iBits; }
    BSPointerHandle(const BSPointerHandle& arOther) { this->iBits = arOther.iBits; }

    operator bool() const { return this->iBits != 0; }
};

struct BSHandleEntry
{
    unsigned int uiFlags;
    BSHandleRefObject* pObject;
};

extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apObject);

    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut)
    {
        const unsigned int uiHandle = arHandle.iBits;
        if (uiHandle)
        {
            const unsigned int uiIndex = uiHandle & 0x1fffffu;
            const unsigned int uiAge = uiHandle & 0x3e00000u;
            BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arOut = static_cast<T*>(rEntry.pObject);
            if (!((rEntry.uiFlags & (1u << 26)) &&
                  (rEntry.uiFlags & 0x3e00000u) == uiAge &&
                  (((static_cast<T*>(arOut))->m_uiRefCount >> 11) == uiIndex)))
            {
                arHandle.iBits = 0;
                arOut = 0;
            }
        }
        else
        {
            arOut = 0;
        }
        return arOut != 0;
    }
};

template <class T>
class NiTMallocInterface
{
};

template <class T, class TAlloc>
class NiTArray
{
public:
    virtual ~NiTArray();
    void SetSize(unsigned int uiNewSize);

    unsigned short GetSize() const { return m_usSize; }

    unsigned int SetAtGrow(unsigned int uiIndex, const T& element)
    {
        if (uiIndex >= m_usMaxSize)
        {
            SetSize(uiIndex + m_usGrowBy);
        }
        SetAt(uiIndex, element);
        return uiIndex;
    }

    void SetAt(unsigned int uiIndex, const T& element)
    {
        if (uiIndex >= m_usSize)
        {
            if (element != 0)
            {
                m_usESize++;
            }
            m_usSize = static_cast<unsigned short>(uiIndex + 1);
        }
        else
        {
            if (element != 0)
            {
                if (m_pBase[uiIndex] == 0)
                {
                    m_usESize++;
                }
            }
            else
            {
                if (m_pBase[uiIndex] != 0)
                {
                    m_usESize--;
                }
            }
        }
        m_pBase[uiIndex] = element;
    }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> >
{
public:
};

template <class T>
class NiTListItem
{
public:
    NiTListItem<T>* m_pkNext;
    NiTListItem<T>* m_pkPrev;
    T m_element;
};

template <class T>
class DFALL
{
};

template <class TAllocator, class T>
class NiTListBase
{
public:
    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    unsigned int m_uiCount;
    unsigned int m_uiPad;
};

template <class TAllocator, class T>
class NiTPointerListBase : public NiTListBase<TAllocator, T>
{
public:
    void AddHead(const T& arElement);

    void* GetHeadPos() const { return this->m_pkHead; }
    const T& GetNext(void*& arPos) const
    {
        const T& rElem = static_cast<NiTListItem<T>*>(arPos)->m_element;
        arPos = static_cast<NiTListItem<T>*>(arPos)->m_pkNext;
        return rElem;
    }
    void* FindPos(const T& arElement, void* apStart = 0) const
    {
        if (apStart == 0)
        {
            apStart = GetHeadPos();
        }
        while (apStart)
        {
            void* pPos = apStart;
            if (arElement == GetNext(apStart))
            {
                return pPos;
            }
        }
        return 0;
    }
};

template <class T>
class NiTList : public NiTPointerListBase<DFALL<NiTListItem<T> >, T>
{
};

namespace BSScript
{
    struct IObjectHandlePolicy
    {
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(unsigned int, unsigned __int64) const = 0;
        virtual bool GetHandleType(unsigned __int64, unsigned int&) const = 0;
        virtual bool IsHandleLoaded(unsigned __int64) const = 0;
        virtual bool IsHandleObjectAvailable(unsigned __int64) const = 0;
        virtual bool ShouldAttemptToCleanHandle(unsigned __int64) const = 0;
        virtual unsigned __int64 EmptyHandle() const = 0;
        virtual unsigned __int64 GetHandleForObject(unsigned int, const void*) const = 0;
    };

    class ObjectBindPolicy
    {
    public:
        void ClearDiskLoadedBoundInfo(unsigned __int64 auiHandle);
    };
}

class GameVM
{
public:
    uint8_t pad00[0xb0];
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pImpl;

    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount>& GetVM()
    {
        return pImpl;
    }
};
extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

class Main
{
public:
    static void OnGameSettingsLoaded();
};

namespace BSCoreMessage
{
    void Command(const char* apMessage, uint64_t aParam0, uint64_t aParam1, uint64_t aParam2);
}

struct FORM
{
    unsigned int form;
    unsigned int length;
    unsigned int flags;
    unsigned int iFormID;
    unsigned int iVersionControl;
    unsigned short sFormVersion;
    unsigned short sVCVersion;
};

class TESForm : public BaseFormComponent
{
public:
    virtual ~TESForm();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile* apFile);
    virtual bool LoadPartial(TESFile* apFile);
    virtual bool LoadEdit(TESFile* apFile);
    virtual TESForm* CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable>* apCopyMap);
    virtual bool AddChange(int aiChangeFlags);
    virtual void RemoveChange(int aiChangeFlags);
    virtual bool FindInFileFast(TESFile* apFile);
    virtual bool CheckSaveGame(BGSSaveFormBuffer* apBuffer) const;
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer* apBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer* apBuffer);
    virtual void Revert(BGSLoadFormBuffer* apBuffer);
    virtual void InitItemImpl();
    virtual TESFile* GetRevertFile() const;
    virtual TESFile* GetDescriptionOwnerFile() const;
    virtual ENUM_FORM_ID GetSavedFormType() const;
    virtual void GetFormDetailedString(char* apDest, unsigned int auiSize) const;
    virtual bool GetKnown() const;
    virtual bool GetRandomAnim() const;
    virtual bool GetPlayable(const TBO_InstanceData* apInstanceData) const;
    virtual bool IsHeadingMarker() const;
    virtual bool IsHeadtrackMarker() const;
    virtual bool GetDangerous() const;
    virtual bool QHasCurrents() const;
    virtual bool GetObstacle() const;
    virtual bool QIsLODLandObject() const;
    virtual bool GetOnLocalMap() const;
    virtual bool GetMustUpdate() const;
    virtual void SetOnLocalMap(bool abVal);
    virtual bool GetIgnoredBySandbox() const;
    virtual void SetDelete(bool abDeleted);
    virtual void SetAltered(bool abAltered);
    virtual void SaveObjectBound();
    virtual void LoadObjectBound(TESFile* apFile);
    virtual void SavePreviewTransform(CHUNK_ID aeChunk);
    virtual void LoadPreviewTransform(TESFile* apFile);
    virtual bool IsBoundObject() const;
    virtual bool IsObject() const;
    virtual bool IsMagicItem() const;
    virtual bool IsWater() const;
    virtual TESObjectREFR* IsReference();
    virtual const TESObjectREFR* IsReference() const;
    virtual unsigned int GetRefCount() const;
    virtual const char* GetTextForParsedSubTag(const BSFixedString& aSubTag) const;
    virtual void Copy(TESForm* apCopy);
    virtual bool BelongsInGroup(FORM* apForm, bool abAllowParentGroups, bool abCurrentOnly);
    virtual void CreateGroupData(FORM* apOutGroupFORM, FORM_GROUP* apParentGroup);
    virtual unsigned int GetFormEditorIDLength() const;
    virtual const char* GetFormEditorID() const;
    virtual bool SetFormEditorID(const char* apEditorID);
    virtual bool IsParentForm();
    virtual bool IsParentFormTree();
    virtual bool IsFormTypeChild(unsigned char acFormType);
    virtual bool LoopingActivate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef);
    virtual bool Activate(TESObjectREFR* apActivated, TESObjectREFR* apActionRef, TESBoundObject* apObjectToGet, int aiCount);
    virtual void SetFormID(unsigned int aiID, bool abUpdateFile);
    virtual const char* GetObjectTypeName() const;
    virtual bool QAvailableInGame() const;
    virtual BGSMod::Template::Items* GetObjectTemplate();
    virtual BGSPreviewTransform* GetPreviewTransform();
    virtual BGSSoundTagComponent* GetSoundTagComponent();
    virtual unsigned int GetFilledSlots() const;
    virtual unsigned int GetFilledSlotsImpl() const;
    virtual float GetDesirability(TBO_InstanceData* apInstanceData, const TESForm* apForm) const;

    static bool IsDefaultForm(unsigned int aiID);
    static TESForm* GetFormByNumericID(unsigned int aiID);
    void SetFile(TESFile* apFile);
    void SetInitialized(bool abVal);
    void ClearDataAllComponents();
    void InitializeDataAllComponents();
    void SetInGameFormFlags(unsigned short ausFlags, bool abSet);

    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }
    bool GetDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }

    TESFileContainer SourceFiles;      // +0x08
    unsigned int iFormFlags;           // +0x10
    unsigned int iFormID;              // +0x14
    unsigned short sInGameFormFlags;   // +0x18
    unsigned char cFormType;           // +0x1a
    unsigned char pad_001b[5];
};

class TESObject : public TESForm
{
public:
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void Clone3D();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void ReplaceModel();
    virtual unsigned int IncRef(); // slot 83 (+0x298)
    virtual unsigned int DecRef(); // slot 84 (+0x2a0)
};

class TESBoundObject : public TESObject
{
public:
    uint8_t pad_0020[0x48];
};

class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    bool RemoveExtra(unsigned char aType);
    void SetPersistentCell(TESObjectCELL* apCell);
    uint8_t pad_0004[0x24];
};

class LOADED_REF_DATA;
class BGSInventoryList;
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void VF74();
    virtual void VF75();
    virtual void VF76();
    virtual void VF77();
    virtual void VF78();
    virtual void VF79();
    virtual void VF80();
    virtual void VF81();
    virtual void VF82();
    virtual void VF83();
    virtual void VF84();
    virtual bool GetFullLODRef() const; // slot 85 (+0x2a8)
    virtual void VF86();  virtual void VF87();  virtual void VF88();  virtual void VF89();
    virtual void VF90();  virtual void VF91();  virtual void VF92();  virtual void VF93();
    virtual void VF94();  virtual void VF95();  virtual void VF96();  virtual void VF97();
    virtual void VF98();  virtual void VF99();  virtual void VF100(); virtual void VF101();
    virtual void VF102(); virtual void VF103(); virtual void VF104(); virtual void VF105();
    virtual void VF106(); virtual void VF107(); virtual void VF108(); virtual void VF109();
    virtual void VF110(); virtual void VF111(); virtual void VF112(); virtual void VF113();
    virtual void VF114(); virtual void VF115(); virtual void VF116(); virtual void VF117();
    virtual void VF118(); virtual void VF119(); virtual void VF120(); virtual void VF121();
    virtual void VF122(); virtual void VF123(); virtual void VF124(); virtual void VF125();
    virtual void VF126(); virtual void VF127(); virtual void VF128(); virtual void VF129();
    virtual void VF130(); virtual void VF131(); virtual void VF132(); virtual void VF133();
    virtual void VF134(); virtual void VF135(); virtual void VF136(); virtual void VF137();
    virtual void VF138(); virtual void VF139(); virtual void VF140(); virtual void VF141();
    virtual void VF142(); virtual void VF143(); virtual void VF144(); virtual void VF145();
    virtual void VF146(); virtual void VF147(); virtual void VF148(); virtual void VF149();
    virtual void VF150(); virtual void VF151(); virtual void VF152(); virtual void VF153();
    virtual void VF154(); virtual void VF155(); virtual void VF156(); virtual void VF157();
    virtual void VF158(); virtual void VF159(); virtual void VF160(); virtual void VF161();
    virtual void VF162(); virtual void VF163(); virtual void VF164(); virtual void VF165();
    virtual void VF166(); virtual void VF167(); virtual void VF168(); virtual void VF169();
    virtual void VF170(); virtual void VF171(); virtual void VF172(); virtual void VF173();
    virtual void VF174(); virtual void VF175(); virtual void VF176(); virtual void VF177();
    virtual void VF178(); virtual void VF179(); virtual void VF180(); virtual void VF181();
    virtual void VF182(); virtual void VF183(); virtual void VF184(); virtual void VF185();
    virtual void VF186(); virtual void VF187(); virtual void VF188(); virtual void VF189();
    virtual TESObjectCELL* GetSaveParentCell() const; // slot 190 (+0x5f0)
    virtual void SetParentCell(TESObjectCELL* apCell); // slot 191 (+0x5f8)

    static BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > CreateReference(unsigned char acFormType, bool abKeepRef);
    void SetRefPersists(bool abPersists);

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle()
    {
        if ((m_uiRefCount & 0x3ff) == 0)
        {
            return BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >(BSUntypedPointerHandle<21, 5>::hNull);
        }
        return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(this);
    }

    void EnsureHandle()
    {
        if ((m_uiRefCount & 0x3ff) != 0)
        {
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(this);
        }
    }

    uint8_t pad_0030[0x88];
    TESObjectCELL* pParentCell;         // +0xb8
    OBJ_REFR data;                      // +0xc0 (Location at +0xd0, pObjectReference at +0xe0)
    LOADED_REF_DATA* pLoadedData;                  // +0xf0
    BGSInventoryList* pInventoryList;               // +0xf8
    ExtraDataList* pExtraList;          // +0x100
    unsigned short usRefScale;          // +0x108
    unsigned char eModelState;          // +0x10a
    bool bPredestroyed;                 // +0x10b
    uint8_t pad_010c[4];
};

class Actor : public TESObjectREFR
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle();
    uint8_t pad_0110[0x380];
};

class PlayerCharacter : public Actor
{
public:
    void RemoveQuestObjectives(TESQuest* apQuest);
};
extern NiPointer<PlayerCharacter> pPlayer;

class ProcessLists
{
public:
    void RemoveReference(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, PROCESS_TYPE aeProcessType);
};

struct QUEST_DATA
{
    float fQuestDelayTime;
    unsigned short usFlags;
    unsigned char ucPriority;
    unsigned char ucQuestType;
};

class QueuedPromoteQuestTask;

class TESQuest : public TESForm
{
public:
    bool QEnabled() const { return (data.usFlags & 1) != 0; }
    bool QStopped() const { return ((data.usFlags >> 7) & 1) != 0; }
    bool QWaitingOnPromote() const { return spPromoteTask != 0; }
    bool QRunning() const { return QEnabled() && !QStopped() && !QWaitingOnPromote(); }
    void ShutDown();
    void ClearAliases();

    uint8_t pad020[0xf0 - 0x20];
    QUEST_DATA data;                    // +0xf0
    uint8_t pad0f8[0x2b6 - 0xf8];
    bool bAlreadyRun;                   // +0x2b6
    uint8_t pad2b7[0x2d0 - 0x2b7];
    NiPointer<QueuedPromoteQuestTask> spPromoteTask; // +0x2d0
    uint8_t pad2d8[0x2f0 - 0x2d8];
};

class TESObjectCELL : public TESForm
{
public:
    TESObjectCELL();

    static bool GetLoadingTempData();
    bool GetPersistentCell() const;
    int GetDataX() const;
    int GetDataY() const;
    void AddReference(TESObjectREFR* apRef, bool abOnLoad);
    void RemoveReference(TESObjectREFR* apRef);
    TESObjectLAND* GetLand();
    void SetLand(TESObjectLAND* apLand);
    NavMeshArray* GetNavMeshArray();
    void SetNavMeshArray(NavMeshArray* apNavMeshArray);

    bool IsInterior() const { return (sCellFlags & 1) != 0; }
    TESWorldSpace* GetWorldSpace() const { return IsInterior() ? 0 : pWorldSpace; }

    uint8_t pad_0020[0x20];
    unsigned short sCellFlags;          // +0x40
    unsigned short sCellGameFlags;      // +0x42
    uint8_t pad_0044[0x4];
    BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> spExtraList; // +0x48
    uint8_t pad_0050[0x78];
    TESWorldSpace* pWorldSpace;         // +0xc8
    uint8_t pad_00d0[0x20];
};

class TESWorldSpace : public TESForm
{
public:
    TESWorldSpace();
    bool AddCell(TESObjectCELL* apCell);
    TESObjectCELL* GetCellFromKey(unsigned int auiKey) const;
    TESObjectCELL* GetPersistentCell() const;
    TESObjectCELL* GetCellFromWorldCoord(const NiPoint3& arPoint) const;

    static unsigned int GetKeyForCellCoord(int aiX, int aiY)
    {
        return (static_cast<unsigned int>(aiX) << 16) | static_cast<unsigned short>(aiY);
    }
    TESObjectCELL* GetCellFromCellCoord(int aiX, int aiY) const
    {
        return GetCellFromKey(GetKeyForCellCoord(aiX, aiY));
    }

    uint8_t pad_0020[0x2b0];
};

class TESObjectLAND : public TESForm
{
public:
    TESObjectLAND();
    void SetCell(TESObjectCELL* apCell);
    uint8_t pad_0020[0x28];
};

class TESTopic : public TESForm
{
public:
    TESTopic(DIALOGUE_TYPE aeType);
    uint8_t pad_0020[0x58];
};

class TESTopicInfo : public TESForm
{
public:
    TESTopicInfo();
    uint8_t pad_0020[0x30];
};

class TESChildCell
{
public:
    virtual TESObjectCELL* GetSaveParentCell() const = 0;
};

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;
    uint8_t pad_0010[0x1f8];
};

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh
{
public:
    NavMesh();
    virtual TESObjectCELL* GetSaveParentCell() const;
    virtual unsigned int QNavmeshID() const;
};

class NavMeshArray
{
public:
    unsigned int AddNavMesh(BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> aspNavMesh, bool abForceAdd);
    BSTArray<BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> NavMeshes;
};

class NavMeshInfoMap : public TESForm
{
public:
    uint8_t pad_0020[0xe8];
};

class TES
{
public:
    NavMeshInfoMap* GetNavMeshInfoMap();
};

class BGSDefaultObjectManager : public TESForm, public BSTSingletonImplicit<BGSDefaultObjectManager>
{
public:
    uint8_t pad_0020[0xde0];
};

class NavMeshObstacleCoverManager : public TESForm, public BSTSingletonImplicit<NavMeshObstacleCoverManager>
{
public:
    uint8_t pad_0020[0x30];
};

class BGSObjectVisibilityManager : public TESForm, public BSTSingletonImplicit<BGSObjectVisibilityManager>
{
public:
    uint8_t pad_0020[0x60];
};

extern "C" bool TESFile_GetActive(const TESFile* apFile);
extern "C" TESForm* TESForm_GetFormByEditorID_char(const char* apEditorID);
extern "C" void TESForm_SetMaster(TESForm* apForm, bool abMaster);
extern "C" void TESDataHandler_lambda_38d013ea_operator_call(const void* apLambda, TESForm* apChildForm, TESObjectCELL* apCell);
extern "C" bool TESObjectREFR_GetRefPersists(const TESObjectREFR* apRef);
extern "C" TESObjectCELL* NavMesh_GetParentCell(const NavMesh* apNavMesh);

class TESFile
{
public:
    ENUM_FORM_ID GetTESForm();
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* apData, unsigned int aiMaxSize);
    bool GetChunkData(char* apData);
    bool GetMaster() const;
    TESFile* GetIndexFile(unsigned int auiIndex);
    void AdjustFormIDFileIndex(unsigned int& auiFormID) const;
    static void SetTypeForTransientFormID(unsigned int auiFormID, ENUM_FORM_ID aeFormType);
    static void SetTempIDOwnedByFile(unsigned int auiFormID, TESFile* apFile);

    bool GetActive() const { return TESFile_GetActive(this); }
    bool GetOptimizedFile() const { return (m_Flags & 0x100) != 0; }
    bool HasMasters() const { return listMasters.m_pkNext != 0 || listMasters.m_item != 0; }

    uint8_t pad_0000[0x29c];
    FORM m_currentform;                 // +0x29c
    CHUNK_ID m_currentchunkID;          // +0x2b4
    unsigned int m_actualChunkSize;     // +0x2b8
    uint8_t pad_02bc[0x334 - 0x2bc];
    unsigned int m_Flags;               // +0x334
    BSSimpleList<char*> listMasters;    // +0x338
    uint8_t pad_0348[0x3c0 - 0x348];
};

struct BGSHotloadCompletedEvent {};
struct TESFileCollection
{
    BSTArray<TESFile*, BSTArrayHeapAllocator> FileA;
    BSTArray<TESFile*, BSTArrayHeapAllocator> SmallFileA;
};

class TESDataHandler
    : public BSTEventSource<BGSHotloadCompletedEvent>
    , public BSTSingletonSDM<TESDataHandler, BSTSingletonSDMOpStaticBuffer>
{
public:
    bool ConstructObject(TESFile* pFile, bool abNoExistingForms, TESForm* apOldForm, bool abIgnoreMissingLastLoadedCell);
    bool AddFormToDataHandler(TESForm* apForm);
    static bool LoadForm(TESForm* apForm, TESFile* apFile);
    static TESForm* CreateFormOfType(ENUM_FORM_ID aeFormType);

    TESObjectList* pObjectList;                                                 // +0x0060
    BSTArray<TESForm*, BSTArrayHeapAllocator> pFormArrayA[FORM_ID_COUNT];       // +0x0068
    TESRegionList* pRegionList;                                                 // +0x0f50
    NiTPrimitiveArray<TESObjectCELL*> arrayInteriorCells;                       // +0x0f58
    NiTPrimitiveArray<BGSAddonNode*> arrayAddonNodes;                           // +0x0f70
    NiTList<TESForm*> listBadForms;                                             // +0x0f88
    unsigned int iNextID;                                                       // +0x0fa0
    TESFile* pActiveFile;                                                       // +0x0fa8
    BSSimpleList<TESFile*> listFiles;                                           // +0x0fb0
    TESFileCollection CompiledFileCollection;                                   // +0x0fc0
    BSTArray<unsigned int, BSTArrayHeapAllocator> ReleasedFormIDArray;          // +0x0ff0
    bool bMasterSave;                                                           // +0x1008
    bool bBlockSave;                                                            // +0x1009
    bool bSaveLoadGame;                                                         // +0x100a
    bool bAutoSaving;                                                           // +0x100b
    bool bExportingPlugin;                                                      // +0x100c
    bool bClearingData;                                                         // +0x100d
    bool bHasDesiredFiles;                                                      // +0x100e
    bool bCheckingModels;                                                       // +0x100f
    bool bLoadingFiles;                                                         // +0x1010
    bool bDontRemoveIDs;                                                        // +0x1011
    unsigned char ucGameSettingsLoadState;                                      // +0x1012
    TESRegionDataManager* pRegionDataManager;                                   // +0x1018
};

struct GameSettingCollectionAccessor : public SettingT<GameSettingCollection>
{
    static void Init() { InitCollection(); }
    static GameSettingCollection* GetCollection() { return pCollection; }
};

extern TESObjectCELL* pLastLoadedCell;
extern TESWorldSpace* pLastLoadedWorld;
extern TESTopic* TESTopic_pLastTopic;
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern TES* tes;

inline bool IsSuppressAddRefToCellSet()
{
    return ((BGSSaveLoadGame_iThreadSpecificFlags >> 1) & 1) != 0;
}

struct ClearOutOfDateDataFunctor
{
    TESFile** ppFile;
    ClearOutOfDateDataFunctor(TESFile*& arFile) : ppFile(&arFile) {}
    void operator()(TESForm* apChildForm, TESObjectCELL* apCell) const
    {
        TESDataHandler_lambda_38d013ea_operator_call(this, apChildForm, apCell);
    }
};

// src: PC_PDB_2019 0x140118c50
bool TESDataHandler::ConstructObject(TESFile* pFile, bool abNoExistingForms, TESForm* apOldForm, bool abIgnoreMissingLastLoadedCell)
{
    TESForm* pForm = apOldForm;
    AutoMemContext tempMemContext83(MC_GAME_FORMS, true, 0, 0);
    AutoSetConstructingObjectFlag setConstructingObjectFlag;

    bool bAddRefToCell = true;
    ENUM_FORM_ID eFormType = pFile->GetTESForm();

    if (ucGameSettingsLoadState == 0 && eFormType == GMST_ID)
    {
        ucGameSettingsLoadState = 1;
    }
    else if (ucGameSettingsLoadState == 1 && eFormType != GMST_ID)
    {
        ucGameSettingsLoadState = 2;
        Main::OnGameSettingsLoaded();
    }

    if (!abNoExistingForms || TESForm::IsDefaultForm(pFile->m_currentform.iFormID))
    {
        if (!pForm)
        {
            pForm = TESForm::GetFormByNumericID(pFile->m_currentform.iFormID);
        }
        if (pForm)
        {
            if (pForm->cFormType != eFormType)
            {
                if ((eFormType != ARMO_ID && eFormType != ARMA_ID) ||
                    (pForm->cFormType != ARMO_ID && pForm->cFormType != ARMA_ID))
                {
                    return false;
                }
            }
        }
    }

    if (!pFile->GetMaster() || pFile->HasMasters())
    {
        if (pForm)
        {
            if ((pFile->m_currentform.flags & 0x4000) != 0 ||
                (TESDataHandler_bHotLoading &&
                 pForm->IsParentForm() &&
                 pForm->cFormType != CELL_ID &&
                 pForm->cFormType != QUST_ID))
            {
                switch (pForm->GetFormType())
                {
                case WRLD_ID:
                    pLastLoadedWorld = static_cast<TESWorldSpace*>(pForm);
                    break;
                case CELL_ID:
                    pLastLoadedCell = static_cast<TESObjectCELL*>(pForm);
                    break;
                case DIAL_ID:
                    TESTopic_pLastTopic = static_cast<TESTopic*>(pForm);
                    break;
                default:
                    break;
                }

                pForm->LoadPartial(pFile);
                pForm->SetFile(pFile);
                if (!TESDataHandler_bHotLoading && pForm->cFormType != QUST_ID)
                {
                    pForm->SetInitialized(false);
                }
                if (pFile->GetActive())
                {
                    pForm->SetAltered(true);
                }
                return true;
            }
        }
    }

    if (!pForm && (pFile->m_currentform.flags & 0x4000) != 0)
    {
        return false;
    }

    bool bDeleted = ((pFile->m_currentform.flags >> 5) & 1) != 0;
    if (pForm && (!bDeleted || TESDataHandler_bHotLoading))
    {
        switch (pForm->GetFormType())
        {
        case REFR_ID:
        case ACHR_ID:
        case PMIS_ID:
        case PARW_ID:
        case PGRE_ID:
        case PBEA_ID:
        case PFLA_ID:
        case PCON_ID:
        case PBAR_ID:
        case PHZD_ID:
        {
            NiPointer<TESObjectREFR> spref(static_cast<TESObjectREFR*>(pForm));
            TESObjectCELL* pCell = spref->GetSaveParentCell();
            if (pCell && pCell != pLastLoadedCell)
            {
                pCell->RemoveReference(spref);
                if (pCell->GetPersistentCell() && spref->pParentCell)
                {
                    spref->pParentCell->RemoveReference(spref);
                }
            }
            break;
        }
        case QUST_ID:
        {
            TESQuest* pQuest = static_cast<TESQuest*>(pForm);
            if (pQuest->bAlreadyRun && pQuest->QRunning())
            {
                pPlayer->RemoveQuestObjectives(pQuest);
                pQuest->ShutDown();
                pQuest->ClearAliases();
            }
            break;
        }
        default:
            break;
        }

        if (!bDeleted)
        {
            if (pFile->GetOptimizedFile() && pForm->cFormType == CELL_ID)
            {
                TESObjectCELL* pCell = static_cast<TESObjectCELL*>(pForm);
                pCell->spExtraList.pPtr->RemoveExtra(0xc5);
                pCell->spExtraList.pPtr->RemoveExtra(0x15);
            }
            else
            {
                BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pvm;
                pvm = BSTSingletonSDMBase_pinstanceS_GameVM->GetVM();
                unsigned __int64 uiHandle = pvm->GetObjectHandlePolicy().GetHandleForObject(pForm->cFormType, pForm);
                pvm->GetObjectBindPolicy().ClearDiskLoadedBoundInfo(uiHandle);

                pForm->ClearDataAllComponents();
                pForm->ClearData();
                pForm->InitializeDataAllComponents();
                pForm->InitializeData();
            }
        }
    }

    ClearOutOfDateDataFunctor clearOutOfDateDataFunc(pFile);

    switch (eFormType)
    {
    case TES4_ID:
    {
        CHUNK_ID eChunk = pFile->GetTESChunk();
        while (eChunk != NO_CHUNK)
        {
            switch (eChunk)
            {
            case ONAM_ID:
            {
                unsigned int uiCount = pFile->m_actualChunkSize >> 2;
                MemoryManager::AutoScrapBuffer buffer(static_cast<uint64_t>(uiCount) * 4, 8);
                unsigned int* pIDs = static_cast<unsigned int*>(buffer.pPtr);
                pFile->GetChunkData(pIDs, uiCount * 4);
                for (unsigned int i = 0; i < uiCount; ++i)
                {
                    unsigned int iformID = pIDs[i];
                    TESFile* pIndexFile = pFile->GetIndexFile((iformID >> 24) + 1);
                    if (!pIndexFile)
                        pIndexFile = pFile;
                    pIndexFile->AdjustFormIDFileIndex(iformID);
                    TESFile::SetTempIDOwnedByFile(iformID, pFile);
                }
                break;
            }
            case TNAM_ID:
            {
                unsigned int uiCount = pFile->m_actualChunkSize >> 2;
                MemoryManager::AutoScrapBuffer buffer(static_cast<uint64_t>(uiCount) * 4, 8);
                unsigned int* pData = static_cast<unsigned int*>(buffer.pPtr);
                pFile->GetChunkData(pData, uiCount * 4);
                for (unsigned int i = 1; i < uiCount; ++i)
                {
                    unsigned int iformID = pData[i];
                    TESFile* pIndexFile = pFile->GetIndexFile((iformID >> 24) + 1);
                    if (!pIndexFile)
                        pIndexFile = pFile;
                    pIndexFile->AdjustFormIDFileIndex(iformID);
                    TESFile::SetTypeForTransientFormID(iformID, static_cast<ENUM_FORM_ID>(pData[0]));
                }
                break;
            }
            default:
                break;
            }

            if (!pFile->NextChunk())
                break;
            eChunk = pFile->GetTESChunk();
        }
        break;
    }
    case DOBJ_ID:
        LoadForm(&BGSDefaultObjectManager::QInstance(), pFile);
        break;
    case DFOB_ID:
    {
        if (pFile->GetTESChunk() == EDID_ID)
        {
            char pedid[260];
            pFile->GetChunkData(pedid, sizeof(pedid));
            TESForm* pForm = TESForm_GetFormByEditorID_char(pedid);
            if (pForm && pForm->cFormType == DFOB_ID)
            {
                LoadForm(pForm, pFile);
            }
        }
        break;
    }
    case CELL_ID:
    {
        {
            AutoMemContext tempMemContext84(MC_GAME_CELL, true, 0, 0);
            bool bNewCell = false;
            TESObjectCELL* pCell = static_cast<TESObjectCELL*>(pForm);
            if (!pCell)
            {
                pCell = new TESObjectCELL();
                bNewCell = true;
            }
            LoadForm(pCell, pFile);
            if (bSaveLoadGame)
            {
                pCell->SetAltered(true);
            }
            TESForm_SetMaster(pCell, true);
            if (bNewCell)
            {
                if (pCell->IsInterior())
                {
                    arrayInteriorCells.SetAtGrow(arrayInteriorCells.GetSize(), pCell);
                }
                else
                {
                    if (!pLastLoadedWorld)
                    {
                        pLastLoadedWorld = static_cast<TESWorldSpace*>(
                            static_cast<TESForm**>(pFormArrayA[WRLD_ID].data)[0]);
                    }
                    if (!pLastLoadedWorld->AddCell(pCell))
                    {
                        TESObjectCELL* pExisting = pLastLoadedWorld->GetCellFromCellCoord(
                            static_cast<short>(pCell->GetDataX()),
                            static_cast<short>(pCell->GetDataY()));
                        delete pCell;
                        pCell = pExisting;
                    }
                }
            }
            pLastLoadedCell = pCell;
        }
        return true;
    }
    case REFR_ID:
    case ACHR_ID:
    case PMIS_ID:
    case PARW_ID:
    case PGRE_ID:
    case PBEA_ID:
    case PFLA_ID:
    case PCON_ID:
    case PBAR_ID:
    case PHZD_ID:
    {
        if (!pLastLoadedCell && !abIgnoreMissingLastLoadedCell)
        {
            return false;
        }
        {
            AutoMemContext refContext(MC_GAME_REF, true, 0, 0);
            NiPointer<TESObjectREFR> spref;
        if (pForm)
        {
            spref = static_cast<TESObjectREFR*>(pForm);
            TESObjectCELL* pSaveParentCell = spref->GetSaveParentCell();
            if (pSaveParentCell && pSaveParentCell == pLastLoadedCell)
            {
                bAddRefToCell = false;
            }
        }
        else
        {
            BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > href =
                TESObjectREFR::CreateReference(static_cast<unsigned char>(eFormType), !TESObjectCELL::GetLoadingTempData());
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(href, spref);
        }

        if (spref)
        {
            if (!TESDataHandler::LoadForm(spref, pFile))
            {
                if (!spref->GetHandle())
                {
                    spref->EnsureHandle();
                }
                if (!spref->data.pObjectReference)
                {
                    spref->cFormType = static_cast<unsigned char>(eFormType);
                }
                if (pLastLoadedCell->GetPersistentCell())
                {
                    spref->pExtraList->SetPersistentCell(pLastLoadedCell);
                }
                else
                {
                    spref->SetParentCell(pLastLoadedCell);
                }
                if (!listBadForms.FindPos(spref))
                {
                    listBadForms.AddHead(spref);
                }
                bAddRefToCell = false;
                Actor* pActor = dynamic_cast<Actor*>(static_cast<TESObjectREFR*>(spref));
                if (pActor)
                {
                    ProcessLists* pLists = BSTSingletonSDMBase_pinstanceS_ProcessLists;
                    pLists->RemoveReference(pActor->GetActorHandle(), PROCESS_TYPE_LOW);
                }
            }

            if (spref->data.pObjectReference)
            {
                clearOutOfDateDataFunc(spref, pLastLoadedCell);

                if (IsSuppressAddRefToCellSet())
                {
                    bAddRefToCell = false;
                }

                if (TESDataHandler_bPromoteReferences)
                {
                    spref->SetRefPersists(true);
                    if ((!pLastLoadedCell || !pLastLoadedCell->IsInterior()) && pLastLoadedWorld)
                    {
                        pLastLoadedCell = pLastLoadedWorld->GetPersistentCell();
                    }
                }

                if (bAddRefToCell)
                {
                    if (pLastLoadedCell)
                    {
                        if (pLastLoadedCell != spref->pParentCell)
                        {
                            pLastLoadedCell->AddReference(spref, false);
                        }
                        if (pLastLoadedCell->GetPersistentCell())
                        {
                            TESObjectCELL* pParentCell = spref->pParentCell;
                            if (pParentCell)
                            {
                                TESObjectCELL* pCoordCell = pLastLoadedCell->GetWorldSpace()->GetCellFromWorldCoord(spref->data.Location);
                                if (pParentCell != pCoordCell)
                                {
                                    if (pCoordCell)
                                    {
                                        pCoordCell->AddReference(spref, false);
                                    }
                                    else if (!spref->GetFullLODRef())
                                    {
                                        pParentCell->RemoveReference(spref);
                                    }
                                }
                            }
                        }
                        else if (!pFile->GetMaster() && !TESObjectREFR_GetRefPersists(spref))
                        {
                            spref->SetRefPersists(true);
                            spref->SetInGameFormFlags(0x40, true);
                            spref->SetInGameFormFlags(0x2, true);
                        }
                    }
                    if (!spref->GetDeleted())
                    {
                        spref->data.pObjectReference->IncRef();
                    }
                }
                else if (spref->GetDeleted())
                {
                    spref->data.pObjectReference->DecRef();
                }
            }
        }
        }
        return true;
    }
    case LAND_ID:
    {
        if (pLastLoadedCell)
        {
            AutoMemContext landContext(MC_GAME_TERRAIN, true, 0, 0);
            TESObjectLAND* pLand = pLastLoadedCell->GetLand();
            if (!pLand)
            {
                pLand = new TESObjectLAND();
                pLand->SetCell(pLastLoadedCell);
                pLastLoadedCell->SetLand(pLand);
            }
            TESDataHandler::LoadForm(pLand, pFile);
            clearOutOfDateDataFunc(pLand, pLastLoadedCell);
        }
        return true;
    }
    case GMST_ID:
    {
        AutoMemContext gmstContext(MC_GAME_SETTINGS, true, 0, 0);
        if (pFile->GetTESChunk() == EDID_ID)
        {
            MemoryManager::AutoScrapBuffer buff(pFile->m_actualChunkSize, 8);
            char* pKey = static_cast<char*>(buff.pPtr);
            pFile->GetChunkData(pKey);
            GameSettingCollectionAccessor::Init();
            GameSettingCollectionAccessor::GetCollection()->ReadSetting(pFile, pKey);
        }
        return true;
    }
    case WRLD_ID:
    {
        {
            AutoMemContext tempMemContext88(MC_GAME_CELL, true, 0, 0);
            if (!pForm)
            {
                TESWorldSpace* pWorld = new TESWorldSpace();
                TESDataHandler::LoadForm(pWorld, pFile);
                BSTArray_TESForm_BSTArrayHeapAllocator_Add_TESWorldSpace(&pFormArrayA[WRLD_ID], pWorld);
                pLastLoadedWorld = pWorld;
            }
            else
            {
                TESDataHandler::LoadForm(pForm, pFile);
                pLastLoadedWorld = static_cast<TESWorldSpace*>(pForm);
            }
        }
        return true;
    }
    case DIAL_ID:
    {
        {
            AutoMemContext tempMemContext89(MC_AI_DIALOGUE, true, 0, 0);
            if (!pForm)
            {
                TESTopic* pTopic = new TESTopic(DT_PLAYERDIALOGUE);
                TESDataHandler::LoadForm(pTopic, pFile);
                BSTArray_TESForm_BSTArrayHeapAllocator_Insert_TESTopic(&pFormArrayA[DIAL_ID], 0, pTopic);
            }
            else
            {
                TESDataHandler::LoadForm(pForm, pFile);
            }
        }
        return true;
    }
    case INFO_ID:
    {
        AutoMemContext infoContext(MC_GAME_ACTOR, true, 0, 0);
        TESTopicInfo* pInfo = static_cast<TESTopicInfo*>(pForm);
        if (!pInfo)
        {
            pInfo = new TESTopicInfo();
        }
        return TESDataHandler::LoadForm(pInfo, pFile);
    }
    case IDLE_ID:
    case CPTH_ID:
        if (!pForm)
        {
            TESForm* pNewForm = TESDataHandler::CreateFormOfType(eFormType);
            TESDataHandler::LoadForm(pNewForm, pFile);
        }
        else
        {
            TESDataHandler::LoadForm(pForm, pFile);
        }
        break;
    case NAVM_ID:
    {
        AutoMemContext navmContext(MC_NM_DATA, true, 0, 0);
        if (!(pFile->m_currentform.flags & 0x80000000u))
        {
            if (!pForm)
            {
                BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> spNavMesh(new NavMesh());
                if (TESDataHandler::LoadForm(spNavMesh.pPtr, pFile) && NavMesh_GetParentCell(spNavMesh.pPtr))
                {
                    if (!NavMesh_GetParentCell(spNavMesh.pPtr)->GetNavMeshArray())
                    {
                        NavMesh_GetParentCell(spNavMesh.pPtr)->SetNavMeshArray(new NavMeshArray());
                    }
                    NavMesh_GetParentCell(spNavMesh.pPtr)->GetNavMeshArray()->AddNavMesh(spNavMesh, false);
                }
            }
            else
            {
                TESDataHandler::LoadForm(pForm, pFile);
            }
        }
        break;
    }
    case NAVI_ID:
    {
        {
            AutoMemContext tempMemContext92(MC_NM_METADATA, true, 0, 0);
            if (!pForm)
            {
                NavMeshInfoMap* pMap = tes->GetNavMeshInfoMap();
                TESDataHandler::LoadForm(pMap, pFile);
            }
            else
            {
                TESDataHandler::LoadForm(pForm, pFile);
            }
        }
        return true;
    }
    case NOCM_ID:
        TESDataHandler::LoadForm(&BSTSingletonImplicit<NavMeshObstacleCoverManager>::QInstance(), pFile);
        break;
    case OVIS_ID:
        TESDataHandler::LoadForm(&BSTSingletonImplicit<BGSObjectVisibilityManager>::QInstance(), pFile);
        break;
    case DLVW_ID:
    case PKIN_ID:
    case RFGP_ID:
    case LAYR_ID:
    case SCCO_ID:
        break;
    default:
    {
        bool bNewForm;

        if (pForm)
        {
            bNewForm = false;
        }
        else
        {
            pForm = TESDataHandler::CreateFormOfType(eFormType);
            bNewForm = true;
        }
        if (!pForm)
        {
            if (pFile->m_currentform.form != 0 || eFormType == NO_FORM)
            {
                BSCoreMessage::Command("ShowNext", 0, 0, 0);
            }
            return false;
        }
        TESDataHandler::LoadForm(pForm, pFile);
        if (bNewForm)
        {
            AddFormToDataHandler(pForm);
        }
        break;
    }
    }

    return true;
}
