// Functions of shared/extradata/ExtraDataList in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MagicTarget.h"
#include "NiRefObject.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "BSFixedString.h"

// @f4 0x14009d540  shared/extradata/ExtraDataList.cpp:12809
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_ExtraDataList_LoadGame {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14009d540, Shared/ExtraData/ExtraDataList.cpp (function, parameter and local names)
// src: PDB 1.10.155 (class, struct, member and method names, layouts, virtual slots); the types are the ones of the
//      matched ExtraDataList::SaveGame (0x14009bfa0).

class Actor;
class ActorCause;
class AlchemyItem;
class BGSDialogueBranch;
class BGSEncounterZone;
class BGSLocation;
class BGSLocationRefType;
class BGSMessage;
class BGSScene;
class BGSSoundCategory;
class BGSSoundOutput;
class Crime;
class EnchantmentItem;
class TESActorBase;
class TESCombatStyle;
class TESFaction;
class TESForm;
class TESGlobal;
class TESKey;
class TESModel;
class TESObjectREFR;
class TESPackage;
class TESQuest;
class TESTopic;
class TESTopicInfo;
class TBO_InstanceData;
class TESBoundObject;

enum EXTRA_DATA_TYPE
{
    EXTRA_KEYWORDS = 0xC,
    EXTRA_INITACTIONS = 0x16,
    EXTRA_ESSENTIAL_PROTECTED = 0x17,
    EXTRA_PACKAGESTARTLOC = 0x18,
    EXTRA_PACKAGE = 0x19,
    EXTRA_TRESPASS_PACKAGE = 0x1A,
    EXTRA_RUN_ONCE_PACKAGES = 0x1B,
    EXTRA_REFERENCE_HANDLE = 0x1C,
    EXTRA_FOLLOWER = 0x1D,
    EXTRA_LEVCREA_MOD = 0x1E,
    EXTRA_GHOST = 0x1F,
    EXTRA_OWNERSHIP = 0x21,
    EXTRA_GLOBAL = 0x22,
    EXTRA_RANK = 0x23,
    EXTRA_COUNT = 0x24,
    EXTRA_HEALTH = 0x25,
    EXTRA_RANGEDISTOVERRIDE = 0x26,
    EXTRA_TIMELEFT = 0x27,
    EXTRA_CHARGE = 0x28,
    EXTRA_LOCK = 0x2A,
    EXTRA_TELEPORT = 0x2B,
    EXTRA_MAPMARKER = 0x2C,
    EXTRA_LEVELEDCREATURE = 0x2D,
    EXTRA_LEVELITEM = 0x2E,
    EXTRA_SCALE = 0x2F,
    EXTRA_MAGICCASTER = 0x31,
    EXTRA_MAGICTARGET = 0x32,
    EXTRA_PLAYERCRIMELIST = 0x34,
    EXTRA_OBJECTINSTANCE = 0x35,
    EXTRA_ITEMDROPPER = 0x38,
    EXTRA_CANNOTWEAR = 0x3D,
    EXTRA_POISON = 0x3E,
    EXTRA_FRIEND_HITS = 0x44,
    EXTRA_HEAD_TRACK_TARGET = 0x45,
    EXTRA_STARTINGWORLDORCELL = 0x48,
    EXTRA_FAVORITE = 0x49,
    EXTRA_NO_RUMORS = 0x4D,
    EXTRA_LINKED_REF = 0x50,
    EXTRA_ACTIVATE_REF_CHILDREN = 0x53,
    EXTRA_TALK_TO_PLAYER = 0x54,
    EXTRA_OBJECT_HEALTH = 0x55,
    EXTRA_MODEL_SWAP = 0x58,
    EXTRA_RADIUS = 0x59,
    EXTRA_FACTION_CHANGES = 0x5B,
    EXTRA_DISMEMBERED_LIMBS = 0x5C,
    EXTRA_ACTOR_CAUSE = 0x5D,
    EXTRA_COMBAT_STYLE = 0x65,
    EXTRA_PRIMITIVE = 0x67,
    EXTRA_OPENCLOSEACTIVATE_REF = 0x68,
    EXTRA_AMMO = 0x6A,
    EXTRA_PACKAGE_DATA = 0x6C,
    EXTRA_SAY_ONCE_A_DAY_TOPIC_INFO = 0x6F,
    EXTRA_ENCOUNTERZONE = 0x70,
    EXTRA_SAY_TO_TOPIC_INFO = 0x71,
    EXTRA_GUARDED_REF_DATA = 0x78,
    EXTRA_CREATURE_AWAKE_SOUND = 0x79,
    EXTRA_RADIO_REPEATER = 0x82,
    EXTRA_ASHPILE_REF = 0x85,
    EXTRA_FOLLOWER_SWIM_BREADCRUMBS = 0x87,
    EXTRA_ALIAS_INSTANCE_ARRAY = 0x88,
    EXTRA_LOCATION = 0x89,
    EXTRA_LOCATIONREFTYPE = 0x8B,
    EXTRA_PROMOTED_REF = 0x8C,
    EXTRA_OUTFIT_ITEM = 0x8E,
    EXTRA_SCENE = 0x92,
    EXTRA_FROMALIAS = 0x95,
    EXTRA_ATTACHED_ARROWS_3D = 0x98,
    EXTRA_TEXTDISPLAY_DATA = 0x99,
    EXTRA_ENCHANTMENT = 0x9B,
    EXTRA_SOUL = 0x9C,
    EXTRA_FORCED_TARGET = 0x9D,
    EXTRA_UNIQUE_ID = 0x9F,
    EXTRA_FLAGS = 0xA0,
    EXTRA_REFR_PATH = 0xA1,
    EXTRA_FORCED_LANDING_MARKER = 0xA4,
    EXTRA_ACTOR_INTERACTION = 0xA9,
    EXTRA_ATTACH_REF = 0xAC,
    EXTRA_GROUP_CONSTRAINT = 0xAE,
    EXTRA_SCRIPTED_ANIM_DEPENDENCE = 0xAF,
    EXTRA_CACHED_SCALE = 0xB0,
    EXTRA_BENDABLE_SPLINE_PARAMS = 0xB4,
    EXTRA_POWER_ARMOR = 0xBB,
    EXTRA_INPUT_ENABLE_LAYER = 0xBD,
    EXTRA_WORKSHOP = 0xBF,
    EXTRA_RADIO_RECEIVER = 0xC0,
    EXTRA_CULLED_BONE = 0xC1,
    EXTRA_ACTOR_VALUE_STORAGE = 0xC2,
    EXTRA_DIRECT_AT_TARGET = 0xC3,
    EXTRA_ACTIVATE_TEXT = 0xC4,
    EXTRA_OBJECT_BREAKABLE = 0xC6,
    EXTRA_IGNORED_ATTRACT_KEYWORDS = 0xC8,
    EXTRA_MODRANK = 0xC9,
    EXTRA_ANIM_SOUNDS = 0xCF,
    EXTRA_POWER_LINKS = 0xD0,
    EXTRA_REF_INVESTED_GOLD = 0xD3,
    EXTRA_VOICE_TYPE = 0xD5
};

// ---- handles and reference counts
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(unsigned auiBits) : iBits(auiBits) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aHandle) : iBits(aHandle.iBits) {}
    bool IsBitwiseNull() const { return iBits == 0; }
    void SetBitwiseNull() { iBits = 0; }
    unsigned QIndex() const { return iBits & ((1 << IndexBits) - 1); }
    unsigned QAge() const { return iBits & (((1 << AgeBits) - 1) << IndexBits); }
    unsigned iBits;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(unsigned auiBits) : Handle(auiBits) {}
    BSPointerHandle(const BSPointerHandle& aHandle) : Handle(aHandle) {}
};
typedef BSPointerHandle<TESObjectREFR> ReferenceHandle;
extern "C" const unsigned BSUntypedPointerHandle_21_5_hNull;                      // the null handle

// The low ten bits of the count word are the references.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    unsigned QHandleEntryIndex() const { return m_uiRefCount >> 11; }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};
// A pointer held by a small local object.
template <class T> struct Held
{
    Held(T a) : value(a) {}
    ~Held() {}
    T Get() const { return value; }
    T value;
};
template <class T> class OwnedPtr
{
public:
    explicit OwnedPtr(T* ap) : p(ap) {}
    ~OwnedPtr() { delete p; }
    T* Get() const { return p; }
private:
    T* p;
};
template <class T> class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    // Takes a reference to the new object before it lets go of the old one.
    NiPointer& operator=(T* apObject)
    {
        T* const pold = m_pObject;
        if (pold != apObject) {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pold)
                pold->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};
class HandleManager;
// An entry of the handle table: in use (bit 26), its age and the object.
struct HandleEntry
{
    bool IsValid(unsigned auiAge) const { return (iHandleEntryBits & 0x4000000) && (iHandleEntryBits & 0x3E00000) == auiAge; }
    unsigned iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface
{
public:
    // The object a handle names, or none when its entry is free, of another age or of another object.
    static bool GetSmartPointer(BSPointerHandle<T>& aHandle, NiPointer<T>& aspPointer)
    {
        if (!aHandle.IsBitwiseNull()) {
            const unsigned index = aHandle.QIndex();
            const unsigned age = aHandle.QAge();
            const HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
            aspPointer = static_cast<T*>(entry.spPointer.m_pObject);
            if (!entry.IsValid(age) || aspPointer->QHandleEntryIndex() != index) {
                aHandle.SetBitwiseNull();
                aspPointer = nullptr;
            }
        } else {
            aspPointer = nullptr;
        }
        return aspPointer != nullptr;
    }
    static bool IsValid(const BSPointerHandle<T>& aHandle);
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ReferenceHandleManager;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();
    virtual unsigned char GetVersion();
    void LoadDataEndian(void* apData, unsigned auiSize, unsigned auiItemSize);
    template <class T> void LoadData(T* apData) { LoadDataEndian(apData, sizeof(T), sizeof(T)); }
    void LoadPoint(NiPoint3* apPoint) { LoadDataEndian(apPoint, sizeof(NiPoint3), sizeof(float)); }
    bool LoadFormID(unsigned& aiID);
    template <class T> bool LoadFormID(T*& apForm);
    template <class T, class Handle> bool LoadFormID(BSPointerHandle<T, Handle>& aHandle);
    unsigned LoadVariableSizedValue();
    template <class T> __forceinline T* LoadForm();
private:
    unsigned char unknown008[0x20];
};
extern "C" void BGSLoadGameBuffer_LoadStringA_BSFixedString(BGSLoadGameBuffer*, BSFixedString&);               // BGSLoadGameBuffer::LoadString
class BGSLoadFormData
{
public:
    TESObjectREFR* GetReference();
    Actor* GetActor();
    TESForm* GetForm();
    bool CheckChangeFlags(unsigned aiFlags) const { return (iChangeFlags & aiFlags) != 0; }
    bool QHasLinkedRefs() const { return ((iChangeFlags >> 8) & 1) != 0; }
    bool QHadDismemberedLimbs() const { return ((iOldChangeFlags >> 17) & 1) != 0; }
    bool QFlag3() const { return ((usFlags >> 3) & 1) != 0; }
    void SetFlag3(bool abSet)
    {
        if (abSet)
            usFlags |= 8;
        else
            usFlags &= ~8;
    }
    unsigned char unknown000[0x18];
    unsigned iChangeFlags;                // 0x40 of the buffer
    unsigned iOldChangeFlags;             // 0x44
    unsigned short usFlags;               // 0x48
};
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData {};

// ---- forms
class TESForm
{
public:
    virtual ~TESForm();
    virtual void UnknownVirtual008();
    virtual void UnknownVirtual010();
    virtual void UnknownVirtual018();
    virtual void UnknownVirtual020();
    virtual void UnknownVirtual028();
    virtual void UnknownVirtual030();
    virtual void UnknownVirtual038();
    virtual void UnknownVirtual040();
    virtual void UnknownVirtual048();
    virtual void UnknownVirtual050();
    virtual void UnknownVirtual058();
    virtual void UnknownVirtual060();
    virtual void UnknownVirtual068();
    virtual void UnknownVirtual070();
    virtual void UnknownVirtual078();
    virtual void UnknownVirtual080();
    virtual void UnknownVirtual088();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void UnknownVirtual098();
    virtual void UnknownVirtual0a0();
    virtual void UnknownVirtual0a8();
    virtual void UnknownVirtual0b0();
    virtual void UnknownVirtual0b8();
    virtual void UnknownVirtual0c0();
    virtual void UnknownVirtual0c8();
    virtual void UnknownVirtual0d0();
    virtual void UnknownVirtual0d8();
    virtual void UnknownVirtual0e0();
    virtual void UnknownVirtual0e8();
    virtual void UnknownVirtual0f0();
    virtual void UnknownVirtual0f8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual bool IsBoundObject() const;
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1a0();
    virtual void UnknownVirtual1a8();
    virtual void UnknownVirtual1b0();
    virtual void UnknownVirtual1b8();
    virtual void UnknownVirtual1c0();
    virtual void UnknownVirtual1c8();
    virtual const char* GetFormEditorID() const;
    virtual void UnknownVirtual1d8();
    virtual void UnknownVirtual1e0();
    virtual void UnknownVirtual1e8();
    virtual void UnknownVirtual1f0();
    virtual void UnknownVirtual1f8();
    virtual void UnknownVirtual200();
    virtual void SetFormID(unsigned aiID, bool abUpdateFile);
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual220();
    virtual void UnknownVirtual228();
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual240();
    virtual void UnknownVirtual248();

    static TESForm* GetFormByNumericID(unsigned aiID);
    static void ReserveUnloadedFormID(unsigned aiID);
    bool IsCreated() const;

    unsigned char unknown008[0xC];
    unsigned iFormID;                     // 0x14
    unsigned char unknown018[0x8];
};
class TESBoundObject : public TESForm {};
class TESFaction : public TESForm {};
class AlchemyItem : public TESForm {};
class BGSLocationRefType : public TESForm {};
template <class T> __forceinline T* BGSLoadGameBuffer::LoadForm()
{
    unsigned uisavedID = 0;
    LoadFormID(uisavedID);
    return dynamic_cast<T*>(TESForm::GetFormByNumericID(uisavedID));
}
class ExtraDataList;
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void UnknownVirtual250();
    virtual void UnknownVirtual258();
    virtual void UnknownVirtual260();
    virtual void UnknownVirtual268();
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void UnknownVirtual280();
    virtual void UnknownVirtual288();
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2a0();
    virtual void UnknownVirtual2a8();
    virtual void UnknownVirtual2b0();
    virtual void UnknownVirtual2b8();
    virtual void UnknownVirtual2c0();
    virtual void UnknownVirtual2c8();
    virtual void UnknownVirtual2d0();
    virtual void UnknownVirtual2d8();
    virtual void UnknownVirtual2e0();
    virtual void UnknownVirtual2e8();
    virtual void UnknownVirtual2f0();
    virtual void UnknownVirtual2f8();
    virtual void UnknownVirtual300();
    virtual void UnknownVirtual308();
    virtual void UnknownVirtual310();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void UnknownVirtual328();
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual void UnknownVirtual340();
    virtual void UnknownVirtual348();
    virtual void UnknownVirtual350();
    virtual void UnknownVirtual358();
    virtual void UnknownVirtual360();
    virtual void UnknownVirtual368();
    virtual void UnknownVirtual370();
    virtual void UnknownVirtual378();
    virtual void UnknownVirtual380();
    virtual void UnknownVirtual388();
    virtual void UnknownVirtual390();
    virtual void UnknownVirtual398();
    virtual void UnknownVirtual3a0();
    virtual void UnknownVirtual3a8();
    virtual void UnknownVirtual3b0();
    virtual void UnknownVirtual3b8();
    virtual void UnknownVirtual3c0();
    virtual void UnknownVirtual3c8();
    virtual void UnknownVirtual3d0();
    virtual void UnknownVirtual3d8();
    virtual void UnknownVirtual3e0();
    virtual void UnknownVirtual3e8();
    virtual void UnknownVirtual3f0();
    virtual void UnknownVirtual3f8();
    virtual void UnknownVirtual400();
    virtual void UnknownVirtual408();
    virtual void UnknownVirtual410();
    virtual void UnknownVirtual418();
    virtual void UnknownVirtual420();
    virtual void UnknownVirtual428();
    virtual void UnknownVirtual430();
    virtual void UnknownVirtual438();
    virtual void SetObjectChanged(int aiFlags, bool abSet);       // 0x440
    virtual void UnknownVirtual448();
    virtual void UnknownVirtual450();
    virtual void UnknownVirtual458();
    virtual void* QProcess();                                     // 0x460
    virtual void UnknownVirtual468();
    virtual void UnknownVirtual470();
    virtual void UnknownVirtual478();
    virtual void UnknownVirtual480();
    virtual void UnknownVirtual488();
    virtual void UnknownVirtual490();
    virtual void UnknownVirtual498();
    virtual void UnknownVirtual4a0();
    virtual void UnknownVirtual4a8();
    virtual void UnknownVirtual4b0();
    virtual void UnknownVirtual4b8();
    virtual void UnknownVirtual4c0();
    virtual void UnknownVirtual4c8();
    virtual void UnknownVirtual4d0();
    virtual void UnknownVirtual4d8();
    virtual void UnknownVirtual4e0();
    virtual void UnknownVirtual4e8();
    virtual void UnknownVirtual4f0();
    virtual void UnknownVirtual4f8();
    virtual void UnknownVirtual500();
    virtual void UnknownVirtual508();
    virtual void UnknownVirtual510();
    virtual void UnknownVirtual518();
    virtual void UnknownVirtual520();
    virtual void UnknownVirtual528();
    virtual void UnknownVirtual530();
    virtual void UnknownVirtual538();
    virtual void UnknownVirtual540();
    virtual void UnknownVirtual548();
    virtual void SetObjectReference(TESActorBase* apBase);        // 0x550

    ReferenceHandle GetHandle();
    static bool IsAshPile(const TESForm* apForm);
    void RemoveInventoryChanges();
    bool InitInventoryIfRequired(bool abIgnoreContainerExtraData);
    unsigned char unknown030[0x88];
    void* pParentCell;                    // 0xb8
    unsigned char unknown0c0[0x20];
    TESBoundObject* pObjectReference;     // 0xe0
    unsigned char unknown0e8[0x18];
    ExtraDataList* pExtraList;            // 0x100
};
class TESActorBaseData
{
public:
    static TESActorBase* CreateTemplateActorBase(TESActorBase* apBase, TESActorBase** apTemplates);
    bool GetUsesLeveledTemplate(unsigned auiFlag) const;
    void AddChangeFlags(int aiFlags);
    unsigned char unknown000[0x20];
};
class TESBoundAnimObject : public TESBoundObject { public: unsigned char unknown020[0x48]; };
class TESActorBase : public TESBoundAnimObject, public TESActorBaseData {};
class TESNPC : public TESActorBase
{
public:
    TESNPC() throw();
    unsigned char unknown088[0x280];
};
class Actor : public TESObjectREFR
{
public:
    TESActorBase* GetActorBase() const;
    void ClearDismemberedLimbs();
    void ClearProcessItems();
};
namespace PowerArmor
{
    bool QActorInPowerArmor(const Actor& aActor);
    void ResetActorInPowerArmor(Actor& aActor, bool abRemove);
}
class TESObjectCELL { public: static void QueueMovingRefOperation(TESObjectREFR* apRef, bool abAdd); };
enum PTYPE {};
class TESPackage : public TESForm
{
public:
    static TESPackage* CreatePackage(PTYPE aeType);
    void CalculateProcedureType(TESObjectREFR* apRef);
    unsigned char unknown020[0xA0];
    int iProcedureType;                   // 0xc0
};
class TESDataHandler { public: bool IsFormIDCreated(unsigned aiFormID); };
extern "C" TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
namespace PackageNS { enum CRIME_TYPE {}; }
class ProcessLists { public: Crime* GetCrimeinGlobalCrimeList(PackageNS::CRIME_TYPE aeType, unsigned aiNumber); };
extern "C" ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
class BGSSaveLoadGame
{
public:
    void ClearFormID(unsigned aiID);
    void AddChangedFormID(unsigned aiOldID, unsigned aiNewID);
    bool QFlag1() const { return ((uiFlags >> 1) & 1) != 0; }
    unsigned char unknown000[0x360];
    unsigned uiFlags;                     // 0x360
};
extern "C" BGSSaveLoadGame* pSaveLoadGame;
class BGSDestructibleObjectForm
{
public:
    static TESModel* GetModelSwap(TESForm* apForm, int aiIndex);
    static unsigned GetSelfDamage(TESObjectREFR* apRef, float afHealth);
    static void SetSelfDamage(TESObjectREFR* apRef, unsigned auiDamage);
};
void SaveGameWarning(const char* apMessage, ...);

// ---- arrays and lists
class IteratorBase
{
public:
    ~IteratorBase() {}
};
template <class T> class BSTArrayIterator : public IteratorBase
{
public:
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    BSTArrayIterator(const BSTArrayIterator& aOther) : pItem(aOther.pItem) {}
    T& operator*() const { return *pItem; }
    T* operator->() const { return pItem; }
    BSTArrayIterator& operator++() { ++pItem; return *this; }
    bool operator!=(const BSTArrayIterator& aOther) const { return pItem != aOther.pItem; }
    bool IsNot(const T* apItem) const { return pItem != apItem; }
    T* pItem;
};
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    T* QItems() { return static_cast<T*>(this->data); }
    T& operator[](unsigned auiIndex)
    {
        T* const items = static_cast<T*>(this->data);
        return items[auiIndex];
    }
    unsigned QSize() const { return size; }
    T* EndItem() { return size == 0 ? nullptr : QItems() + size; }
    bool SetSize(unsigned auiSize);
    void Clear()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
    __forceinline unsigned Add(const T& aItem)
    {
        const unsigned index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (index != 0xffffffff)
            new (static_cast<T*>(this->data) + index) T(aItem);
        return index;
    }
    iterator begin() { return iterator(size == 0 ? nullptr : QItems()); }
    iterator end() { return iterator(size == 0 ? nullptr : QItems() + size); }
    unsigned GetIndex(iterator aWhere) const { return static_cast<unsigned>(aWhere.pItem - static_cast<const T*>(this->data)); }
    void Remove(unsigned auiIndex, unsigned auiCount)
    {
        if (auiCount == size) {
            if (this->data)
                size = 0;
        } else {
            MoveItems(this->data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }
    __forceinline iterator RemoveAt(iterator aWhere)
    {
        const unsigned index = GetIndex(aWhere);
        Remove(index, 1);
        if (size == 0)
            return iterator(nullptr);
        return iterator(QItems() + index);
    }
    bool IsInside(const iterator& aWhere) { return iterator(aWhere).pItem != EndItem(); }
};
// Types of the small lists come from the game's heap.
struct HeapObject
{
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};
template <class T> struct ListNode : HeapObject
{
    ListNode(T aItem) : item(aItem), pNext(nullptr) {}
    // Puts an item first.
    __forceinline void AddHead(T aItem)
    {
        if (aItem) {
            if (item) {
                ListNode* const node = new ListNode(item);
                node->pNext = pNext;
                pNext = node;
                item = aItem;
            } else {
                item = aItem;
            }
        }
    }
    bool IsEmpty() const { return !item; }
    T item;
    ListNode* pNext;
};

// ---- extra data
class BSExtraData
{
public:
    BSExtraData(unsigned char aeType) : pNext(nullptr), usFlags(0), cEtype(aeType) {}
    virtual ~BSExtraData() {}
    virtual bool CompareImpl(const BSExtraData* apOther) const;
    virtual bool CompareForUI(const BSExtraData* apOther) const;
    bool IsNotEqual(const BSExtraData* apOther) const { return cEtype != apOther->cEtype || CompareImpl(apOther); }
    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cEtype;
};
class ExtraAttachRef : public BSExtraData
{
public:
    ExtraAttachRef() : BSExtraData(EXTRA_ATTACH_REF), hAttachRef(0) {}
    ReferenceHandle hAttachRef;
};
class ExtraGhost : public BSExtraData
{
public:
    ExtraGhost() throw();
    bool bGhost;
};
class ExtraFavorite : public BSExtraData
{
public:
    ExtraFavorite() : BSExtraData(EXTRA_FAVORITE), cQuickkeyIndex(-1) {}
    char cQuickkeyIndex;
};
class ExtraHasNoRumors : public BSExtraData
{
public:
    ExtraHasNoRumors() : BSExtraData(EXTRA_NO_RUMORS), bNoRumors(false) {}
    bool bNoRumors;
};
class ExtraCanTalkToPlayer : public BSExtraData
{
public:
    ExtraCanTalkToPlayer() throw();
    bool bTalk;
};
enum SOUL_LEVEL { SOUL_NONE };
class ExtraSoul : public BSExtraData
{
public:
    ExtraSoul(SOUL_LEVEL aeSoul) throw();
    char cSoul;
};
class ExtraOutfitItem : public BSExtraData
{
public:
    ExtraOutfitItem() : BSExtraData(EXTRA_OUTFIT_ITEM), iID(0) {}
    unsigned iID;
};
class ExtraCount : public BSExtraData
{
public:
    ExtraCount() : BSExtraData(EXTRA_COUNT), iCount(0) {}
    short iCount;
};
class BGSObjectInstanceExtra : public BSExtraData
{
public:
    BGSObjectInstanceExtra() : BSExtraData(EXTRA_OBJECTINSTANCE), pData(nullptr) {}
    static BGSObjectInstanceExtra* MakeCopy(const BSExtraData& aExtra);
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    void* pData;
    unsigned short usItemIndex;
};
class ExtraHealth : public BSExtraData
{
public:
    ExtraHealth() : BSExtraData(EXTRA_HEALTH), fHealth(0.0f) {}
    float fHealth;
};
class ExtraScale : public BSExtraData
{
public:
    ExtraScale() : BSExtraData(EXTRA_SCALE), fScale(0.0f) {}
    float fScale;
};
class ExtraRangedDistOverride : public BSExtraData
{
public:
    ExtraRangedDistOverride() : BSExtraData(EXTRA_RANGEDISTOVERRIDE) {}
    float fMinDistance;
    float fMaxDistance;
};
struct OWNERSHIP_DATA
{
    OWNERSHIP_DATA() : pOwner(nullptr), uiRefOwnerID(0), bNoCrime(false) {}
    TESForm* pOwner;
    unsigned uiRefOwnerID;
    bool bNoCrime;
};
class ExtraOwnership : public BSExtraData
{
public:
    ExtraOwnership() : BSExtraData(EXTRA_OWNERSHIP) {}
    OWNERSHIP_DATA Data;
};
class ExtraRank : public BSExtraData
{
public:
    ExtraRank() : BSExtraData(EXTRA_RANK), iRank(0) {}
    int iRank;
};
class ExtraLeveledItem : public BSExtraData
{
public:
    ExtraLeveledItem() : BSExtraData(EXTRA_LEVELITEM), iLevItemFormID(0) {}
    unsigned iLevItemFormID;
};
class ExtraAmmo : public BSExtraData
{
public:
    ExtraAmmo() : BSExtraData(EXTRA_AMMO), uiCount(0) {}
    unsigned uiCount;
};
class ExtraModRank : public BSExtraData
{
public:
    ExtraModRank() : BSExtraData(EXTRA_MODRANK), uiRank(0) {}
    unsigned uiRank;
};
class ExtraUniqueID : public BSExtraData
{
public:
    ExtraUniqueID() : BSExtraData(EXTRA_UNIQUE_ID), usUniqueID(0), uiBaseID(0) {}
    unsigned short usUniqueID;
    unsigned uiBaseID;
};
class ExtraGlobal : public BSExtraData
{
public:
    ExtraGlobal() : BSExtraData(EXTRA_GLOBAL), pGlobal(nullptr) {}
    TESGlobal* pGlobal;
};
class ExtraStartingWorldOrCell : public BSExtraData
{
public:
    ExtraStartingWorldOrCell() throw();
    TESForm* pStartingWorldOrCell;
};
class ExtraCombatStyle : public BSExtraData
{
public:
    ExtraCombatStyle() : BSExtraData(EXTRA_COMBAT_STYLE), pCombatStyle(nullptr) {}
    TESCombatStyle* pCombatStyle;
};
class ExtraEncounterZone : public BSExtraData
{
public:
    ExtraEncounterZone() throw();
    BGSEncounterZone* pZone;
};
class ExtraLocation : public BSExtraData
{
public:
    ExtraLocation() : BSExtraData(EXTRA_LOCATION), pLocation(nullptr) {}
    BGSLocation* pLocation;
};
class ExtraSceneData : public BSExtraData
{
public:
    ExtraSceneData() : BSExtraData(EXTRA_SCENE), pScene(nullptr) {}
    BGSScene* pScene;
};
class ExtraActivateText : public BSExtraData
{
public:
    ExtraActivateText() : BSExtraData(EXTRA_ACTIVATE_TEXT), pActivateText(nullptr) {}
    BGSMessage* pActivateText;
};
class ExtraLocationRefType : public BSExtraData
{
public:
    ExtraLocationRefType() throw();
    BSTArray<BGSLocationRefType*, BSTArrayHeapAllocator> LocRefTypeA;
};
class ExtraReferenceHandles : public BSExtraData
{
public:
    ExtraReferenceHandles() : BSExtraData(EXTRA_REFERENCE_HANDLE), hOriginalRef(0), hContainerRef(0) {}
    ReferenceHandle hOriginalRef;
    ReferenceHandle hContainerRef;
};
class ExtraTimeLeft : public BSExtraData
{
public:
    ExtraTimeLeft() : BSExtraData(EXTRA_TIMELEFT), fTime(0.0f) {}
    float fTime;
};
class ExtraCharge : public BSExtraData
{
public:
    ExtraCharge() : BSExtraData(EXTRA_CHARGE), fCharge(0.0f) {}
    float fCharge;
};
class ExtraObjectHealth : public BSExtraData
{
public:
    ExtraObjectHealth() : BSExtraData(EXTRA_OBJECT_HEALTH), fHealth(0.0f) {}
    float fHealth;
};
class ExtraRadius : public BSExtraData
{
public:
    ExtraRadius() : BSExtraData(EXTRA_RADIUS), fRadius(0.0f) {}
    float fRadius;
};
class ExtraModelSwap : public BSExtraData
{
public:
    ExtraModelSwap() : BSExtraData(EXTRA_MODEL_SWAP), pModelSwap(nullptr), pModelSwapForm(nullptr) {}
    TESModel* pModelSwap;
    TESForm* pModelSwapForm;
};
class InitActionI;
class ExtraInitActions : public BSExtraData
{
public:
    ExtraInitActions() : BSExtraData(EXTRA_INITACTIONS), pActions(nullptr) {}
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    InitActionI* pActions;
};
class ExtraPackageStartLocation : public BSExtraData
{
public:
    ExtraPackageStartLocation() throw();
    TESForm* pLocationForm;
    NiPoint3 locPt;
    float fZRot;
};
class ExtraPackage : public BSExtraData
{
public:
    ExtraPackage() throw();
    TESPackage* pPack;
    int iindex;
    ReferenceHandle hTarget;
    bool bActionComplete;
    bool bActivated;
    bool bDoneOnce;
};
struct RunOncePackage : HeapObject
{
    TESPackage* pPackage;
    char cday;
};
class ExtraRunOncePacks : public BSExtraData
{
public:
    ExtraRunOncePacks() throw();
    ListNode<RunOncePackage*>* pPackageList;
};
class ExtraOpenCloseActivateRef : public BSExtraData
{
public:
    ExtraOpenCloseActivateRef() : BSExtraData(EXTRA_OPENCLOSEACTIVATE_REF), hActivateRef(0) {}
    ReferenceHandle hActivateRef;
};
struct SayOnceTopicInfos : HeapObject
{
    SayOnceTopicInfos() : pInfo(nullptr), iDateStamp(-1), fHourStamp(-1.0f) {}
    TESTopicInfo* pInfo;
    int iDateStamp;
    float fHourStamp;
};
class ExtraSayTopicInfoOnceADay : public BSExtraData
{
public:
    ExtraSayTopicInfoOnceADay() throw();
    ListNode<SayOnceTopicInfos*>* pListofSaidOnceTopicInfos;
};
class DialogueItem
{
public:
    DialogueItem() throw();
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    unsigned char unknown000[0x40];
};
class ExtraSayToTopicInfo : public BSExtraData
{
public:
    ExtraSayToTopicInfo() throw();
    TESTopic* pTopic;
    DialogueItem* pItem;
    BGSDialogueBranch* pExclusiveBranch;
    void* unknown030;
    const BGSSoundOutput* pSoundOutput;
    const BGSSoundCategory* pCategory;
    float fVoiceTimer;
    float fVoiceLengthTotal;
    bool bVoicePaused;
    bool bVoiceDone;
    unsigned SoundID;
    unsigned char unknown058[0x10];
};
class ExtraPlayerCrimeList : public BSExtraData
{
public:
    ExtraPlayerCrimeList() throw();
    ListNode<Crime*>* pCrime;
};
class AITimeStamp
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    float fTimeStamp;
};
class ExtraFriendHits : public BSExtraData
{
public:
    ExtraFriendHits() throw();
    BSTArray<AITimeStamp, BSTArrayHeapAllocator> Hits;
};
struct FACTION_RANK { TESFaction* pFaction; char cRank; };
class ExtraFactionChanges : public BSExtraData
{
public:
    ExtraFactionChanges() throw();
    bool bRemoveCrimeFaction;
    BSTArray<FACTION_RANK, BSTArrayHeapAllocator> FactionChangesA;
    TESFaction* pCrimeFaction;
};
class ActorPackageLoadFormBuffer
{
public:
    ActorPackageLoadFormBuffer(BGSLoadFormBuffer* apLoadGameBuffer) throw();
    unsigned char unknown000[0x18];
};
class ActorPackageData
{
public:
    static ActorPackageData* CreateActorPackageDataFromType(PTYPE aeType);
    virtual ~ActorPackageData();
    virtual void UnknownVirtual008();
    virtual void UnknownVirtual010();
    virtual void UnknownVirtual018();
    virtual void UnknownVirtual020();
    virtual void UnknownVirtual028();
    virtual void LoadGame(ActorPackageLoadFormBuffer* apLoadGameBuffer);
};
class ExtraPackageData : public BSExtraData
{
public:
    ExtraPackageData() : BSExtraData(EXTRA_PACKAGE_DATA), pActorPackageData(nullptr) {}
    ActorPackageData* pActorPackageData;
};
struct MapMarkerData { unsigned char unknown000[0x10]; unsigned char cFlags; };
class ExtraMapMarker : public BSExtraData { public: ExtraMapMarker() throw(); MapMarkerData* pMapData; };
class ExtraGuardedRefData : public BSExtraData
{
public:
    ExtraGuardedRefData() throw();
    struct GuardInfo
    {
        void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
        unsigned GuardFormID;
        __int64 iGuardActiveTimeStamp;
        bool bOldStyleGuardPackage;
    };
    BSTArray<GuardInfo, BSTArrayHeapAllocator> Guards;
};
class ExtraLevCreaModifier : public BSExtraData
{
public:
    ExtraLevCreaModifier() throw();
    int eModifier;
};
class ExtraTresPassPackage : public BSExtraData
{
public:
    ExtraTresPassPackage() : BSExtraData(EXTRA_TRESPASS_PACKAGE), pPack(nullptr) {}
    TESPackage* pPack;
};
struct REFR_LOCK { unsigned char cBaseLevel; TESKey* pKey; char cFlags; unsigned uiNumTries; };
class ExtraLock : public BSExtraData
{
public:
    ExtraLock() throw();
    REFR_LOCK* pLock;
};
class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void UnknownVirtual008();
    virtual void UnknownVirtual010();
    virtual void UnknownVirtual018();
    virtual void UnknownVirtual020();
    virtual void UnknownVirtual028();
    virtual void UnknownVirtual030();
    virtual void UnknownVirtual038();
    virtual void UnknownVirtual040();
    virtual void UnknownVirtual048();
    virtual void UnknownVirtual050();
    virtual void UnknownVirtual058();
    virtual void UnknownVirtual060();
    virtual void UnknownVirtual068();
    virtual void UnknownVirtual070();
    virtual void UnknownVirtual078();
    virtual void UnknownVirtual080();
    virtual void UnknownVirtual088();
    virtual void UnknownVirtual090();
    virtual void UnknownVirtual098();
    virtual void UnknownVirtual0a0();
    virtual void UnknownVirtual0a8();
    virtual void UnknownVirtual0b0();
    virtual void UnknownVirtual0b8();
    virtual void UnknownVirtual0c0();
    virtual void UnknownVirtual0c8();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    unsigned char unknown008[0x40];
};
class NonActorMagicCaster : public BSExtraData, public MagicCaster
{
public:
    NonActorMagicCaster() throw();
    unsigned char unknown060[0x10];
};
class ActiveEffectList { public: void Load(BGSLoadFormBuffer* apLoadGameBuffer); unsigned char unknown000[0x20]; };
class NonActorMagicTarget : public BSExtraData, public MagicTarget
{
public:
    NonActorMagicTarget() throw();
    TESObjectREFR* pTargetObject;
    ActiveEffectList lActiveEffectList;
};
class ExtraItemDropper : public BSExtraData
{
public:
    ExtraItemDropper() throw();
    ReferenceHandle hDropper;
};
class ExtraPoison : public BSExtraData
{
public:
    ExtraPoison() : BSExtraData(EXTRA_POISON), uiCount(1), pPoison(nullptr) {}
    void SetPoison(AlchemyItem* apPoison);
    unsigned uiCount;
    AlchemyItem* pPoison;
};
class ExtraEnchantment : public BSExtraData
{
public:
    ExtraEnchantment() : BSExtraData(EXTRA_ENCHANTMENT), usCharge(0), bRemoveOnUnequip(false), pEnchantment(nullptr) {}
    unsigned short usCharge;
    bool bRemoveOnUnequip;
    EnchantmentItem* pEnchantment;
};
class ExtraHeadingTarget : public BSExtraData
{
public:
    ExtraHeadingTarget() : BSExtraData(EXTRA_HEAD_TRACK_TARGET), hTarget(0) {}
    ReferenceHandle hTarget;
};
class BGSObjectInstance
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};
class DismemberedLimb : public HeapObject
{
public:
    DismemberedLimb() throw();
    BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> ObjectArray;
    BSFixedString DismemberRoot;
    float fOffset;
    unsigned char cLimb;
    bool bLimbExploded;
    bool bObjectArrayIdentical;
    bool bLimbRemoved;
    bool bDisintegrationEffect;
};
class ExtraDismemberedLimbs : public BSExtraData
{
public:
    ExtraDismemberedLimbs() throw();
    unsigned short sLimbs;
    unsigned short AppliedTo3D;
    bool bEaten;
    BSTArray<DismemberedLimb*, BSTArrayHeapAllocator> DismemberedLimbs;
    TESForm* pDeathObject;
    int eCauseofDeath;
    int eLastHitLimb;
};
class ActorCause : public BSHandleRefObject { public: static ActorCause* GetActorCauseByID(int aiID); };
template <> NiPointer<ActorCause>& NiPointer<ActorCause>::operator=(ActorCause* apObject);
class ExtraActorCause : public BSExtraData
{
public:
    ExtraActorCause() : BSExtraData(EXTRA_ACTOR_CAUSE) {}
    NiPointer<ActorCause> spActorCause;
};
class DoorTeleportData
{
public:
    DoorTeleportData() throw();
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    unsigned char unknown000[0x28];
};
class ExtraTeleport : public BSExtraData
{
public:
    ExtraTeleport() : BSExtraData(EXTRA_TELEPORT), pTeleportData(nullptr) {}
    DoorTeleportData* pTeleportData;
};
class ExtraLeveledCreature : public BSExtraData
{
public:
    ExtraLeveledCreature() throw();
    TESActorBase* pOriginalBase;
    TESActorBase* pTemplateA[13];
};
class ExtraActivateRefChildren : public BSExtraData { public: ExtraActivateRefChildren() throw(); unsigned char unknown018[0x10]; float fActivateChildrenTimer; };
class ExtraAshPileRef : public BSExtraData
{
public:
    ExtraAshPileRef() throw();
    ReferenceHandle hAshPileRef;
};
struct ExtraFollowerSwimBreadcrumb : HeapObject
{
    ExtraFollowerSwimBreadcrumb() throw();
    NiPoint3 StartLocation;
    unsigned StartNavMeshID;
    NiPoint3 EndLocation;
    unsigned EndNavMeshID;
    bool bEnteringWater;
};
class ExtraFollowerSwimBreadcrumbs : public BSExtraData
{
public:
    ExtraFollowerSwimBreadcrumbs() throw();
    int eLeaderState;
    NiPoint3 LeaderLocation;
    unsigned LeaderNavMeshID;
    ListNode<ExtraFollowerSwimBreadcrumb*> CrumbList;
};
class ExtraPromotedRef : public BSExtraData
{
public:
    ExtraPromotedRef() throw();
    BSTArray<TESForm*, BSTArrayHeapAllocator> PromotedRefOwners;
};
class ExtraForcedTarget : public BSExtraData
{
public:
    ExtraForcedTarget() : BSExtraData(EXTRA_FORCED_TARGET), hTarget(0) {}
    ReferenceHandle hTarget;
};
class ExtraForcedLandingMarker : public BSExtraData
{
public:
    ExtraForcedLandingMarker() : BSExtraData(EXTRA_FORCED_LANDING_MARKER), hLandingMarker(0) {}
    ReferenceHandle hLandingMarker;
};
class ExtraFromAlias : public BSExtraData
{
public:
    ExtraFromAlias() : BSExtraData(EXTRA_FROMALIAS), pQuest(nullptr), uiAliasID(0xffffffff) {}
    TESQuest* pQuest;
    unsigned uiAliasID;
};
class ExtraCachedScale : public BSExtraData
{
public:
    ExtraCachedScale() : BSExtraData(EXTRA_CACHED_SCALE), f3DScale(1.0f), fRefScale(1.0f) {}
    float f3DScale;
    float fRefScale;
};
class ExtraInteraction { public: static void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer); };
class ExtraFlags : public BSExtraData
{
public:
    ExtraFlags() : BSExtraData(EXTRA_FLAGS), uiFlags(0) {}
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    unsigned uiFlags;
};
class ExtraLinkedRef : public BSExtraData
{
public:
    ExtraLinkedRef() throw();
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    unsigned char unknown018[0x28];
};
class ExtraAliasInstanceArray : public BSExtraData
{
public:
    ExtraAliasInstanceArray() throw();
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    unsigned char unknown018[0x20];
};
class ExtraRefrPath : public BSExtraData
{
public:
    ExtraRefrPath() throw();
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    unsigned char unknown018[0x58];
};
class ExtraAttachedArrows3D : public BSExtraData
{
public:
    ExtraAttachedArrows3D() throw();
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    unsigned char unknown018[0x20];
};
class ExtraTextDisplayData : public BSExtraData
{
public:
    ExtraTextDisplayData() throw();
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    unsigned char unknown018[0x30];
};
class ExtraGroupConstraint : public BSExtraData
{
public:
    ExtraGroupConstraint() throw();
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    unsigned char unknown018[0x38];
};
class ExtraScriptedAnimDependence : public BSExtraData
{
public:
    ExtraScriptedAnimDependence() throw();
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    unsigned char unknown018[0x18];
};
class ExtraKeywords : public BSExtraData
{
public:
    ExtraKeywords() throw();
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    unsigned char unknown018[0x20];
};
class ExtraPowerArmor : public BSExtraData
{
public:
    ExtraPowerArmor() throw();
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    unsigned char unknown018[0x18];
};
class ExtraInputEnableLayer : public BSExtraData
{
public:
    ExtraInputEnableLayer() throw();
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    unsigned char unknown018[0x8];
};
class ExtraBendableSplineParams : public BSExtraData
{
public:
    ExtraBendableSplineParams() throw();
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    unsigned char unknown018[0x18];
};
class ExtraPowerLinks : public BSExtraData
{
public:
    ExtraPowerLinks() throw();
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    unsigned char unknown018[0x18];
};
class ExtraCulledBone : public BSExtraData
{
public:
    ExtraCulledBone() throw();
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    unsigned char unknown018[0x18];
};
class ExtraActorValueStorage : public BSExtraData
{
public:
    ExtraActorValueStorage() throw();
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    unsigned char unknown018[0x38];
};
class ExtraDirectAtTarget : public BSExtraData
{
public:
    ExtraDirectAtTarget() throw();
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    unsigned char unknown018[0x8];
};
class ExtraObjectBreakable : public BSExtraData
{
public:
    ExtraObjectBreakable() throw();
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    unsigned char unknown018[0x18];
};
class ExtraIgnoredAttractKeywords : public BSExtraData
{
public:
    ExtraIgnoredAttractKeywords() throw();
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    unsigned char unknown018[0x18];
};
namespace Workshop
{
    class ExtraData : public BSExtraData
    {
    public:
        ExtraData() throw();
        void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
        unsigned char unknown018[0x40];
    };
}
struct RadioReceiverData
{
    RadioReceiverData() : pStation(nullptr), fFrequency(0.0f), fVolume(1.0f), bOn(true), bUnknown29(false) {}
    void* pStation;
    float fFrequency;
    float fVolume;
    bool bOn;
    bool bUnknown29;
};
class ExtraRadioReceiver : public BSExtraData
{
public:
    ExtraRadioReceiver() : BSExtraData(EXTRA_RADIO_RECEIVER) {}
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    RadioReceiverData Data;
};
class ExtraRadioRepeater : public BSExtraData
{
public:
    ExtraRadioRepeater() : BSExtraData(EXTRA_RADIO_REPEATER), hRepeater(BSUntypedPointerHandle_21_5_hNull), uiUnknown1C(0), uiUnknown20(0), bUnknown24(false) {}
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    ReferenceHandle hRepeater;
    unsigned uiUnknown1C;
    unsigned uiUnknown20;
    bool bUnknown24;
};
struct BGSAwakeSoundData
{
    BGSAwakeSoundData() : uiSoundID(0xffffffff), usUnknown04(0), uiSoundFormID(0), fVolume(1.0f), eState(0) {}
    unsigned uiSoundID;
    unsigned short usUnknown04;
    unsigned uiSoundFormID;
    float fVolume;
    int eState;
};
class ExtraCreatureAwakeSound : public BSExtraData
{
public:
    ExtraCreatureAwakeSound() : BSExtraData(EXTRA_CREATURE_AWAKE_SOUND) {}
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    BGSAwakeSoundData Data;
};
extern "C" const unsigned BSTScatterTableKernel_deadbeef_ExtraAnimSounds;       // the end marker of the sound map
class SoundMap
{
public:
    SoundMap() : uiCapacity(0), uiFree(0), uiLastFree(0), pEnd(&BSTScatterTableKernel_deadbeef_ExtraAnimSounds), pEntries(nullptr) {}
    void* unknown000;
    unsigned unknown008;
    unsigned uiCapacity;
    unsigned uiFree;
    unsigned uiLastFree;
    const void* pEnd;
    void* unknown020;
    void* pEntries;
};
class ExtraAnimSounds : public BSExtraData
{
public:
    ExtraAnimSounds() : BSExtraData(EXTRA_ANIM_SOUNDS) {}
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    SoundMap Sounds;
};
class ExtraEssentialProtected : public BSExtraData
{
public:
    ExtraEssentialProtected() : BSExtraData(EXTRA_ESSENTIAL_PROTECTED), bEssential(false), bProtected(false) {}
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    bool bEssential;
    bool bProtected;
};
class ExtraInvestedGold : public BSExtraData
{
public:
    ExtraInvestedGold() : BSExtraData(EXTRA_REF_INVESTED_GOLD), uiGold(0) {}
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    unsigned uiGold;
};
class BGSVoiceType;
class ExtraVoiceType : public BSExtraData
{
public:
    ExtraVoiceType() : BSExtraData(EXTRA_VOICE_TYPE), pVoiceType(nullptr) {}
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    BGSVoiceType* pVoiceType;
};
class BGSPrimitive;
class ExtraPrimitive : public BSExtraData
{
public:
    ExtraPrimitive() : BSExtraData(EXTRA_PRIMITIVE), pPrimitive(nullptr) {}
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    BGSPrimitive* pPrimitive;
};

// ---- the list
extern "C" const unsigned iExtraChangeFlags[];     // the change flag each extra type is saved under, by type
struct WriteLockPolicy
{
    static void Lock(BSReadWriteLock& aLock) { aLock.LockForWrite(); }
    static void Unlock(BSReadWriteLock& aLock) { aLock.UnlockWrite(); }
};
class BSAutoWriteLock : public WriteLockPolicy
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock& aLock) : pLock(&aLock) { Lock(*pLock); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            Unlock(*pLock);
    }
private:
    BSReadWriteLock* pLock;
};
class BaseExtraList
{
public:
    BSExtraData* UnlinkExtra(unsigned char aeType);
    bool HasExtra(unsigned char aeType) const
    {
        if (pFlags) {
            const unsigned index = aeType >> 3;
            if (index < 27)
                return (pFlags[index] & (1 << (aeType & 7))) != 0;
        }
        return false;
    }
    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pFlags;
};
class ExtraDataList
{
public:
    bool HasExtra(unsigned char aeType) const;
    BSExtraData* GetExtraData(unsigned char aeType) const;
    BSExtraData* AddExtra(BSExtraData* apExtra);
    BSExtraData* UnlinkExtra(unsigned char aeType);
    bool RemoveExtra(unsigned char aeType);
    void RemoveExtra(BSExtraData* apExtra, bool abDelete);
    void SetCanNotWear(bool abSet);
    TBO_InstanceData* CreateInstanceData(TESBoundObject* apObject, bool abGenerateName);
    void AddAttachRefChild(ReferenceHandle ahRef);
    void SetAshPileRef(ReferenceHandle ahRef);
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    // The record of a type: the one the list had before loading, or a new one.
    template <class T> __forceinline T* GetLoadingExtra(const bool* apPreexisting, unsigned char aeType)
    {
        return static_cast<T*>(apPreexisting[aeType] ? GetExtraData(aeType) : AddExtra(new T()));
    }

    unsigned char unknown000[0x8];
    BaseExtraList ExtraData;              // 0x08
    BSReadWriteLock ExtraRWLock;          // 0x20
};

// Tags the allocations of one scope with a memory context.
extern "C" __declspec(thread) unsigned etMemContextS;
class MemoryContextScope
{
public:
    explicit MemoryContextScope(unsigned auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
private:
    unsigned uiPrevious;
};
// Links the references of the old linked-reference record again.
struct RelinkTarget { ExtraDataList* pList; const ReferenceHandle* phThis; };
struct RelinkFunctor { RelinkTarget* pTarget; BSExtraData* pOldLinks; const bool* pbChildren; };
extern "C" void BSTArray_ForEach_lambda_1b8f1074(void*, RelinkFunctor&);

// The extra data of a reference from its form buffer: a count, then for every record its type and its own data. Records
// the list had before and the buffer does not bring again are removed.
void ExtraDataList::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    MemoryContextScope context(94);
    TESObjectREFR* const pref = apLoadGameBuffer->GetReference();
    Actor* const pactor = apLoadGameBuffer->GetActor();
    BSExtraData* poldLinks = nullptr;
    if (pref && HasExtra(EXTRA_LINKED_REF) && apLoadGameBuffer->QHasLinkedRefs())
        poldLinks = UnlinkExtra(EXTRA_LINKED_REF);

    bool bpreexistingLoadingExtra[0xD6];
    memset(bpreexistingLoadingExtra, 0, sizeof(bpreexistingLoadingExtra));
    for (BSExtraData* pextra = ExtraData.pHead; pextra; pextra = pextra->pNext) {
        const unsigned ichangeFlag = iExtraChangeFlags[pextra->cEtype];
        if (ichangeFlag && apLoadGameBuffer->CheckChangeFlags(ichangeFlag))
            bpreexistingLoadingExtra[pextra->cEtype] = true;
    }

    const unsigned uiextraCount = apLoadGameBuffer->LoadVariableSizedValue();
    for (unsigned uiextra = 0; uiextra < uiextraCount; ++uiextra) {
        unsigned char cextraType = 0;
        apLoadGameBuffer->LoadData(&cextraType);
        switch (cextraType) {
        case EXTRA_ATTACH_REF:
            if (pref) {
                if (TESObjectREFR* const pattachRef = apLoadGameBuffer->LoadForm<TESObjectREFR>()) {
                    ExtraAttachRef* const pattach = GetLoadingExtra<ExtraAttachRef>(bpreexistingLoadingExtra, cextraType);
                    pattach->hAttachRef = pattachRef->GetHandle();
                    ExtraDataList* const pattachList = pattachRef->pExtraList;
                    pattachList->AddAttachRefChild(pref->GetHandle());
                    pattachRef->SetObjectChanged(0, true);
                    pref->SetObjectChanged(0, true);
                }
            }
            break;
        case EXTRA_CANNOTWEAR:
            SetCanNotWear(true);
            break;
        case EXTRA_FAVORITE: {
            ExtraFavorite* const pfavorite = GetLoadingExtra<ExtraFavorite>(bpreexistingLoadingExtra, cextraType);
            apLoadGameBuffer->LoadData(&pfavorite->cQuickkeyIndex);
            break;
        }
        case EXTRA_OUTFIT_ITEM: {
            ExtraOutfitItem* const poutfitItem = GetLoadingExtra<ExtraOutfitItem>(bpreexistingLoadingExtra, cextraType);
            apLoadGameBuffer->LoadFormID(poutfitItem->iID);
            break;
        }
        case EXTRA_COUNT: {
            ExtraCount* const pcount = GetLoadingExtra<ExtraCount>(bpreexistingLoadingExtra, cextraType);
            apLoadGameBuffer->LoadData(&pcount->iCount);
            break;
        }
        case EXTRA_OBJECTINSTANCE: {
            BGSObjectInstanceExtra* const pinstance = GetLoadingExtra<BGSObjectInstanceExtra>(bpreexistingLoadingExtra, cextraType);
            BGSObjectInstanceExtra* const poldInstance = pref ? BGSObjectInstanceExtra::MakeCopy(*pinstance) : nullptr;
            pinstance->LoadGame(apLoadGameBuffer);
            Held<TESForm*> base(nullptr);
            if (pref) {
                if (!poldInstance || pinstance->IsNotEqual(poldInstance))
                    pref->SetObjectChanged(0, true);
                base.value = pref->pObjectReference;
            } else {
                base.value = apLoadGameBuffer->GetForm();
            }
            if (base.value && base.value->IsBoundObject()) {
                RemoveExtra(0xBA);
                CreateInstanceData(static_cast<TESBoundObject*>(base.value), false);
            }
            delete poldInstance;
            break;
        }
        case EXTRA_HEALTH: {
            ExtraHealth* const phealth = GetLoadingExtra<ExtraHealth>(bpreexistingLoadingExtra, cextraType);
            apLoadGameBuffer->LoadData(&phealth->fHealth);
            break;
        }
        case EXTRA_SCALE: {
            ExtraScale* const pscale = GetLoadingExtra<ExtraScale>(bpreexistingLoadingExtra, cextraType);
            apLoadGameBuffer->LoadData(&pscale->fScale);
            break;
        }
        case EXTRA_RANGEDISTOVERRIDE: {
            ExtraRangedDistOverride* const poverride = GetLoadingExtra<ExtraRangedDistOverride>(bpreexistingLoadingExtra, cextraType);
            apLoadGameBuffer->LoadData(&poverride->fMinDistance);
            apLoadGameBuffer->LoadData(&poverride->fMaxDistance);
            break;
        }
        case EXTRA_OWNERSHIP: {
            ExtraOwnership* const pownership = GetLoadingExtra<ExtraOwnership>(bpreexistingLoadingExtra, cextraType);
            apLoadGameBuffer->LoadFormID(pownership->Data.pOwner);
            apLoadGameBuffer->LoadFormID(pownership->Data.uiRefOwnerID);
            apLoadGameBuffer->LoadData(&pownership->Data.bNoCrime);
            if (pownership->Data.pOwner && pownership->Data.pOwner->IsCreated())
                RemoveExtra(EXTRA_OWNERSHIP);
            break;
        }
        case EXTRA_RANK: {
            ExtraRank* const prank = GetLoadingExtra<ExtraRank>(bpreexistingLoadingExtra, cextraType);
            apLoadGameBuffer->LoadData(&prank->iRank);
            break;
        }
        case EXTRA_MODRANK: {
            ExtraModRank* const pmodRank = GetLoadingExtra<ExtraModRank>(bpreexistingLoadingExtra, cextraType);
            apLoadGameBuffer->LoadData(&pmodRank->uiRank);
            break;
        }
        case EXTRA_UNIQUE_ID: {
            ExtraUniqueID* const puniqueID = GetLoadingExtra<ExtraUniqueID>(bpreexistingLoadingExtra, cextraType);
            apLoadGameBuffer->LoadData(&puniqueID->usUniqueID);
            apLoadGameBuffer->LoadFormID(puniqueID->uiBaseID);
            break;
        }
        case EXTRA_GLOBAL: {
            ExtraGlobal* const pglobal = GetLoadingExtra<ExtraGlobal>(bpreexistingLoadingExtra, cextraType);
            apLoadGameBuffer->LoadFormID(pglobal->pGlobal);
            break;
        }
        case EXTRA_LOCATION: {
            ExtraLocation* const plocation = GetLoadingExtra<ExtraLocation>(bpreexistingLoadingExtra, cextraType);
            apLoadGameBuffer->LoadFormID(plocation->pLocation);
            break;
        }
        case EXTRA_LOCATIONREFTYPE:
            if (BGSLocationRefType* const prefType = apLoadGameBuffer->LoadForm<BGSLocationRefType>()) {
                BSTArray<BGSLocationRefType*, BSTArrayHeapAllocator>& types = GetLoadingExtra<ExtraLocationRefType>(bpreexistingLoadingExtra, cextraType)->LocRefTypeA;
                types.Clear();
                types.Add(prefType);
            }
            break;
        case EXTRA_REFERENCE_HANDLE: {
            ExtraReferenceHandles* const phandles = GetLoadingExtra<ExtraReferenceHandles>(bpreexistingLoadingExtra, cextraType);
            apLoadGameBuffer->LoadFormID(phandles->hOriginalRef);
            apLoadGameBuffer->LoadFormID(phandles->hContainerRef);
            break;
        }
        case EXTRA_STARTINGWORLDORCELL: {
            ExtraStartingWorldOrCell* const pstarting = GetLoadingExtra<ExtraStartingWorldOrCell>(bpreexistingLoadingExtra, cextraType);
            apLoadGameBuffer->LoadFormID(pstarting->pStartingWorldOrCell);
            break;
        }
        case EXTRA_OBJECT_HEALTH: {
            ExtraObjectHealth* const pobjectHealth = GetLoadingExtra<ExtraObjectHealth>(bpreexistingLoadingExtra, cextraType);
            apLoadGameBuffer->LoadData(&pobjectHealth->fHealth);
            if (const unsigned uidamage = BGSDestructibleObjectForm::GetSelfDamage(pref, pobjectHealth->fHealth))
                BGSDestructibleObjectForm::SetSelfDamage(pref, uidamage);
            break;
        }
        case EXTRA_MODEL_SWAP: {
            ExtraModelSwap* const pmodelSwap = GetLoadingExtra<ExtraModelSwap>(bpreexistingLoadingExtra, cextraType);
            apLoadGameBuffer->LoadFormID(pmodelSwap->pModelSwapForm);
            int iindex = -1;
            apLoadGameBuffer->LoadData(&iindex);
            if (pmodelSwap->pModelSwapForm)
                pmodelSwap->pModelSwap = BGSDestructibleObjectForm::GetModelSwap(pmodelSwap->pModelSwapForm, iindex);
            if (pmodelSwap->pModelSwapForm && pmodelSwap->pModelSwap) {
                if (pref) {
                    pref->SetObjectChanged(0, true);
                    RemoveExtra(0x3C);
                }
            } else {
                RemoveExtra(EXTRA_MODEL_SWAP);
            }
            break;
        }
        case EXTRA_INITACTIONS:
            GetLoadingExtra<ExtraInitActions>(bpreexistingLoadingExtra, cextraType)->LoadGame(apLoadGameBuffer);
            break;
        case EXTRA_PACKAGESTARTLOC: {
            ExtraPackageStartLocation* const pstartLocation = GetLoadingExtra<ExtraPackageStartLocation>(bpreexistingLoadingExtra, cextraType);
            apLoadGameBuffer->LoadFormID(pstartLocation->pLocationForm);
            apLoadGameBuffer->LoadPoint(&pstartLocation->locPt);
            apLoadGameBuffer->LoadData(&pstartLocation->fZRot);
            break;
        }
        case EXTRA_PACKAGE: {
            ExtraPackage* const ppackage = GetLoadingExtra<ExtraPackage>(bpreexistingLoadingExtra, cextraType);
            Held<TESPackage**> hpack(&ppackage->pPack);
            apLoadGameBuffer->LoadFormID(*hpack.Get());
            apLoadGameBuffer->LoadFormID(ppackage->hTarget);
            apLoadGameBuffer->LoadData(&ppackage->iindex);
            apLoadGameBuffer->LoadData(&ppackage->bActionComplete);
            apLoadGameBuffer->LoadData(&ppackage->bActivated);
            apLoadGameBuffer->LoadData(&ppackage->bDoneOnce);
            if (*hpack.Get()) {
                if ((*hpack.Get())->iProcedureType == -1) {
                    NiPointer<TESObjectREFR> spref;
                    ReferenceHandleManager::GetSmartPointer(ppackage->hTarget, spref);
                    (*hpack.Get())->CalculateProcedureType(spref);
                }
            } else {
                RemoveExtra(EXTRA_PACKAGE);
            }
            break;
        }
        case EXTRA_RUN_ONCE_PACKAGES: {
            ExtraRunOncePacks* const prunOncePacks = GetLoadingExtra<ExtraRunOncePacks>(bpreexistingLoadingExtra, cextraType);
            const unsigned uicount = apLoadGameBuffer->LoadVariableSizedValue();
            for (unsigned i = 0; i < uicount; ++i) {
                RunOncePackage* const prunOnce = new RunOncePackage;
                apLoadGameBuffer->LoadFormID(prunOnce->pPackage);
                apLoadGameBuffer->LoadData(&prunOnce->cday);
                prunOncePacks->pPackageList->AddHead(prunOnce);
            }
            break;
        }
        case EXTRA_OPENCLOSEACTIVATE_REF: {
            ExtraOpenCloseActivateRef* const popenClose = GetLoadingExtra<ExtraOpenCloseActivateRef>(bpreexistingLoadingExtra, cextraType);
            apLoadGameBuffer->LoadFormID(popenClose->hActivateRef);
            if (!ReferenceHandleManager::IsValid(popenClose->hActivateRef))
                RemoveExtra(EXTRA_OPENCLOSEACTIVATE_REF);
            break;
        }
        case EXTRA_SAY_ONCE_A_DAY_TOPIC_INFO: {
            ExtraSayTopicInfoOnceADay* const psayOnce = GetLoadingExtra<ExtraSayTopicInfoOnceADay>(bpreexistingLoadingExtra, cextraType);
            const unsigned uicount = apLoadGameBuffer->LoadVariableSizedValue();
            for (unsigned i = 0; i < uicount; ++i) {
                SayOnceTopicInfos* const psaidOnce = new SayOnceTopicInfos();
                apLoadGameBuffer->LoadFormID(psaidOnce->pInfo);
                apLoadGameBuffer->LoadData(&psaidOnce->iDateStamp);
                apLoadGameBuffer->LoadData(&psaidOnce->fHourStamp);
                psayOnce->pListofSaidOnceTopicInfos->AddHead(psaidOnce);
            }
            break;
        }
        case EXTRA_SAY_TO_TOPIC_INFO: {
            ExtraSayToTopicInfo* const psayTo = GetLoadingExtra<ExtraSayToTopicInfo>(bpreexistingLoadingExtra, cextraType);
            apLoadGameBuffer->LoadFormID(psayTo->pTopic);
            apLoadGameBuffer->LoadData(&psayTo->bVoiceDone);
            apLoadGameBuffer->LoadData(&psayTo->fVoiceTimer);
            apLoadGameBuffer->LoadFormID(psayTo->pExclusiveBranch);
            apLoadGameBuffer->LoadData(&psayTo->fVoiceLengthTotal);
            psayTo->pItem = new DialogueItem();
            psayTo->pItem->LoadGame(apLoadGameBuffer);
            apLoadGameBuffer->LoadFormID(psayTo->pSoundOutput);
            apLoadGameBuffer->LoadFormID(psayTo->pCategory);
            apLoadGameBuffer->LoadData(&psayTo->SoundID);
            break;
        }
        case EXTRA_PLAYERCRIMELIST: {
            ExtraPlayerCrimeList* const pcrimeList = GetLoadingExtra<ExtraPlayerCrimeList>(bpreexistingLoadingExtra, cextraType);
            const unsigned uicount = apLoadGameBuffer->LoadVariableSizedValue();
            for (unsigned i = 0; i < uicount; ++i) {
                unsigned icrimeNumber = 0;
                PackageNS::CRIME_TYPE ecrimeType = static_cast<PackageNS::CRIME_TYPE>(-1);
                apLoadGameBuffer->LoadData(&icrimeNumber);
                apLoadGameBuffer->LoadData(&ecrimeType);
                if (Crime* const pcrime = BSTSingletonSDMBase_pinstanceS_ProcessLists->GetCrimeinGlobalCrimeList(ecrimeType, icrimeNumber))
                    pcrimeList->pCrime->AddHead(pcrime);
                else
                    SaveGameWarning("Could not find crime %u with crime type %i in the global crime list for ref %s (%08X)", icrimeNumber, ecrimeType, pref ? pref->GetFormEditorID() : "UNKNOWN", pref ? pref->iFormID : 0);
            }
            if (pcrimeList->pCrime->IsEmpty())
                RemoveExtra(EXTRA_PLAYERCRIMELIST);
            break;
        }
        case EXTRA_FRIEND_HITS: {
            ExtraFriendHits* const pfriendHits = GetLoadingExtra<ExtraFriendHits>(bpreexistingLoadingExtra, cextraType);
            const unsigned uicount = apLoadGameBuffer->LoadVariableSizedValue();
            pfriendHits->Hits.SetSize(uicount);
            for (unsigned i = 0; i < uicount; ++i)
                pfriendHits->Hits[i].LoadGame(apLoadGameBuffer);
            if (pfriendHits->Hits.QSize() == 0)
                RemoveExtra(EXTRA_FRIEND_HITS);
            break;
        }
        case EXTRA_FACTION_CHANGES: {
            ExtraFactionChanges* const pchanges = GetLoadingExtra<ExtraFactionChanges>(bpreexistingLoadingExtra, cextraType);
            const unsigned uicount = apLoadGameBuffer->LoadVariableSizedValue();
            pchanges->FactionChangesA.SetSize(uicount);
            for (unsigned i = 0; i < uicount; ++i) {
                FACTION_RANK& rank = pchanges->FactionChangesA[i];
                apLoadGameBuffer->LoadFormID(rank.pFaction);
                apLoadGameBuffer->LoadData(&rank.cRank);
            }
            pchanges->pCrimeFaction = apLoadGameBuffer->LoadForm<TESFaction>();
            bool bvalue = false;
            apLoadGameBuffer->LoadData(&bvalue);
            if (bvalue)
                pchanges->bRemoveCrimeFaction = true;
            BSTArray<FACTION_RANK, BSTArrayHeapAllocator>* const pranks = &pchanges->FactionChangesA;
            for (BSTArrayIterator<FACTION_RANK> it = pranks->begin(); pranks && it != pranks->end();) {
                if (!it->pFaction)
                    it = pranks->RemoveAt(it);
                else
                    ++it;
            }
            break;
        }
        case EXTRA_PACKAGE_DATA: {
            ExtraPackageData* const ppackageData = GetLoadingExtra<ExtraPackageData>(bpreexistingLoadingExtra, cextraType);
            char cpackDataType = -1;
            apLoadGameBuffer->LoadData(&cpackDataType);
            if (cpackDataType != -1) {
                ppackageData->pActorPackageData = ActorPackageData::CreateActorPackageDataFromType(static_cast<PTYPE>(cpackDataType));
                ActorPackageLoadFormBuffer ploadBuffer(apLoadGameBuffer);
                ppackageData->pActorPackageData->LoadGame(&ploadBuffer);
            }
            break;
        }
        case EXTRA_MAPMARKER: {
            unsigned char cflags = 0;
            apLoadGameBuffer->LoadData(&cflags);
            if (bpreexistingLoadingExtra[cextraType]) {
                ExtraMapMarker* const pmapMarker = static_cast<ExtraMapMarker*>(GetExtraData(cextraType));
                if (pmapMarker && pmapMarker->pMapData)
                    pmapMarker->pMapData->cFlags = cflags;
            }
            break;
        }
        case EXTRA_GUARDED_REF_DATA: {
            ExtraGuardedRefData* const pguardedRef = GetLoadingExtra<ExtraGuardedRefData>(bpreexistingLoadingExtra, cextraType);
            const unsigned uicount = apLoadGameBuffer->LoadVariableSizedValue();
            pguardedRef->Guards.SetSize(uicount);
            for (unsigned i = 0; i < uicount; ++i)
                pguardedRef->Guards[i].LoadGame(apLoadGameBuffer);
            break;
        }
        case EXTRA_FLAGS:
            GetLoadingExtra<ExtraFlags>(bpreexistingLoadingExtra, cextraType)->LoadGame(apLoadGameBuffer);
            break;
        case EXTRA_ENCOUNTERZONE: {
            ExtraEncounterZone* const pencounterZone = GetLoadingExtra<ExtraEncounterZone>(bpreexistingLoadingExtra, cextraType);
            apLoadGameBuffer->LoadFormID(pencounterZone->pZone);
            break;
        }
        case EXTRA_RADIUS: {
            ExtraRadius* const pradius = GetLoadingExtra<ExtraRadius>(bpreexistingLoadingExtra, cextraType);
            apLoadGameBuffer->LoadData(&pradius->fRadius);
            break;
        }
        case EXTRA_AMMO: {
            ExtraAmmo* const pammo = GetLoadingExtra<ExtraAmmo>(bpreexistingLoadingExtra, cextraType);
            apLoadGameBuffer->LoadData(&pammo->uiCount);
            break;
        }
        case EXTRA_LEVCREA_MOD: {
            ExtraLevCreaModifier* const pmodifier = GetLoadingExtra<ExtraLevCreaModifier>(bpreexistingLoadingExtra, cextraType);
            apLoadGameBuffer->LoadData(&pmodifier->eModifier);
            break;
        }
        case EXTRA_TRESPASS_PACKAGE: {
            ExtraTresPassPackage* const ptrespass = GetLoadingExtra<ExtraTresPassPackage>(bpreexistingLoadingExtra, cextraType);
            unsigned itrespassPackID = 0;
            apLoadGameBuffer->LoadFormID(itrespassPackID);
            if (itrespassPackID) {
                ptrespass->pPack = TESPackage::CreatePackage(static_cast<PTYPE>(0x17));
                pSaveLoadGame->AddChangedFormID(itrespassPackID, ptrespass->pPack->iFormID);
                ptrespass->pPack->LoadGame(apLoadGameBuffer);
            }
            break;
        }
        case EXTRA_GHOST: {
            ExtraGhost* const pghost = GetLoadingExtra<ExtraGhost>(bpreexistingLoadingExtra, cextraType);
            apLoadGameBuffer->LoadData(&pghost->bGhost);
            break;
        }
        case EXTRA_TIMELEFT: {
            ExtraTimeLeft* const ptimeLeft = GetLoadingExtra<ExtraTimeLeft>(bpreexistingLoadingExtra, cextraType);
            apLoadGameBuffer->LoadData(&ptimeLeft->fTime);
            break;
        }
        case EXTRA_CHARGE: {
            ExtraCharge* const pcharge = GetLoadingExtra<ExtraCharge>(bpreexistingLoadingExtra, cextraType);
            apLoadGameBuffer->LoadData(&pcharge->fCharge);
            break;
        }
        case EXTRA_LOCK: {
            ExtraLock* const plock = GetLoadingExtra<ExtraLock>(bpreexistingLoadingExtra, cextraType);
            apLoadGameBuffer->LoadData(&plock->pLock->cBaseLevel);
            apLoadGameBuffer->LoadData(&plock->pLock->cFlags);
            apLoadGameBuffer->LoadFormID(plock->pLock->pKey);
            apLoadGameBuffer->LoadData(&plock->pLock->uiNumTries);
            if (apLoadGameBuffer->GetVersion() < 0x36) {
                unsigned uitimesUnlockedThrowAway = 0;
                apLoadGameBuffer->LoadData(&uitimesUnlockedThrowAway);
            }
            break;
        }
        case EXTRA_LEVELITEM: {
            ExtraLeveledItem* const plevItem = GetLoadingExtra<ExtraLeveledItem>(bpreexistingLoadingExtra, cextraType);
            apLoadGameBuffer->LoadData(&plevItem->iLevItemFormID);
            break;
        }
        case EXTRA_MAGICCASTER:
            GetLoadingExtra<NonActorMagicCaster>(bpreexistingLoadingExtra, cextraType)->LoadGame(apLoadGameBuffer);
            break;
        case EXTRA_MAGICTARGET: {
            NonActorMagicTarget* const pmagicTarget = GetLoadingExtra<NonActorMagicTarget>(bpreexistingLoadingExtra, cextraType);
            apLoadGameBuffer->LoadFormID(pmagicTarget->pTargetObject);
            pmagicTarget->lActiveEffectList.Load(apLoadGameBuffer);
            break;
        }
        case EXTRA_ITEMDROPPER: {
            ExtraItemDropper* const pdropper = GetLoadingExtra<ExtraItemDropper>(bpreexistingLoadingExtra, cextraType);
            apLoadGameBuffer->LoadFormID(pdropper->hDropper);
            break;
        }
        case EXTRA_POISON: {
            ExtraPoison* const ppoison = GetLoadingExtra<ExtraPoison>(bpreexistingLoadingExtra, cextraType);
            ppoison->SetPoison(apLoadGameBuffer->LoadForm<AlchemyItem>());
            apLoadGameBuffer->LoadData(&ppoison->uiCount);
            break;
        }
        case EXTRA_ENCHANTMENT: {
            ExtraEnchantment* const penchantment = GetLoadingExtra<ExtraEnchantment>(bpreexistingLoadingExtra, cextraType);
            apLoadGameBuffer->LoadFormID(penchantment->pEnchantment);
            apLoadGameBuffer->LoadData(&penchantment->usCharge);
            break;
        }
        case EXTRA_HEAD_TRACK_TARGET: {
            ExtraHeadingTarget* const pheadingTarget = GetLoadingExtra<ExtraHeadingTarget>(bpreexistingLoadingExtra, cextraType);
            apLoadGameBuffer->LoadFormID(pheadingTarget->hTarget);
            break;
        }
        case EXTRA_NO_RUMORS: {
            ExtraHasNoRumors* const pnoRumors = GetLoadingExtra<ExtraHasNoRumors>(bpreexistingLoadingExtra, cextraType);
            apLoadGameBuffer->LoadData(&pnoRumors->bNoRumors);
            break;
        }
        case EXTRA_DISMEMBERED_LIMBS: {
            ExtraDismemberedLimbs* const poldLimbs = bpreexistingLoadingExtra[cextraType] ? static_cast<ExtraDismemberedLimbs*>(GetExtraData(cextraType)) : nullptr;
            if (poldLimbs) {
                BSAutoWriteLock lock(ExtraRWLock);
                ExtraData.UnlinkExtra(poldLimbs->cEtype);
            } else if (apLoadGameBuffer->QHadDismemberedLimbs()) {
                if (pactor->QProcess())
                    pactor->ClearDismemberedLimbs();
            }
            ExtraDismemberedLimbs* const plimbs = new ExtraDismemberedLimbs();
            apLoadGameBuffer->LoadData(&plimbs->sLimbs);
            apLoadGameBuffer->LoadData(&plimbs->eCauseofDeath);
            apLoadGameBuffer->LoadData(&plimbs->eLastHitLimb);
            apLoadGameBuffer->LoadData(&plimbs->bEaten);
            apLoadGameBuffer->LoadFormID(plimbs->pDeathObject);
            const unsigned uilimbCount = apLoadGameBuffer->LoadVariableSizedValue();
            plimbs->DismemberedLimbs.SetSize(uilimbCount);
            for (unsigned i = 0; i < uilimbCount; ++i) {
                DismemberedLimb*& plimb = plimbs->DismemberedLimbs[i];
                plimb = new DismemberedLimb();
                if (apLoadGameBuffer->GetVersion() >= 0x17)
                    apLoadGameBuffer->LoadData(&plimb->fOffset);
                apLoadGameBuffer->LoadData(&plimb->cLimb);
                apLoadGameBuffer->LoadData(&plimb->bLimbExploded);
                apLoadGameBuffer->LoadData(&plimb->bObjectArrayIdentical);
                apLoadGameBuffer->LoadData(&plimb->bLimbRemoved);
                if (apLoadGameBuffer->GetVersion() >= 0x1E)
                    apLoadGameBuffer->LoadData(&plimb->bDisintegrationEffect);
                BGSLoadGameBuffer_LoadStringA_BSFixedString(apLoadGameBuffer, plimb->DismemberRoot);
                const unsigned uiobjectCount = apLoadGameBuffer->LoadVariableSizedValue();
                plimb->ObjectArray.SetSize(uiobjectCount);
                for (unsigned j = 0; j < uiobjectCount; ++j)
                    plimb->ObjectArray[j].LoadGame(apLoadGameBuffer);
            }
            delete poldLimbs;
            AddExtra(plimbs);
            break;
        }
        case EXTRA_TALK_TO_PLAYER: {
            ExtraCanTalkToPlayer* const ptalk = GetLoadingExtra<ExtraCanTalkToPlayer>(bpreexistingLoadingExtra, cextraType);
            apLoadGameBuffer->LoadData(&ptalk->bTalk);
            break;
        }
        case EXTRA_ACTOR_CAUSE: {
            ExtraActorCause* const pextraCause = GetLoadingExtra<ExtraActorCause>(bpreexistingLoadingExtra, cextraType);
            int iactorCauseID = -1;
            apLoadGameBuffer->LoadData(&iactorCauseID);
            pextraCause->spActorCause = ActorCause::GetActorCauseByID(iactorCauseID);
            if (!pextraCause->spActorCause)
                RemoveExtra(EXTRA_ACTOR_CAUSE);
            break;
        }
        case EXTRA_COMBAT_STYLE: {
            ExtraCombatStyle* const pcombatStyle = GetLoadingExtra<ExtraCombatStyle>(bpreexistingLoadingExtra, cextraType);
            apLoadGameBuffer->LoadFormID(pcombatStyle->pCombatStyle);
            if (!pcombatStyle->pCombatStyle)
                RemoveExtra(EXTRA_COMBAT_STYLE);
            break;
        }
        case EXTRA_TELEPORT: {
            ExtraTeleport* const pteleport = GetLoadingExtra<ExtraTeleport>(bpreexistingLoadingExtra, cextraType);
            if (!pteleport->pTeleportData)
                pteleport->pTeleportData = new DoorTeleportData();
            pteleport->pTeleportData->LoadGame(apLoadGameBuffer);
            break;
        }
        case EXTRA_LEVELEDCREATURE: {
            ExtraLeveledCreature* const pleveled = GetLoadingExtra<ExtraLeveledCreature>(bpreexistingLoadingExtra, cextraType);
            TESActorBase* const poldBase = pleveled->pOriginalBase;
            TESActorBase*& poriginalBase = pleveled->pOriginalBase;
            TESActorBase** const ptemplateA = pleveled->pTemplateA;
            TESActorBase* pcurrentTemplateA[13];
            memcpy_s(pcurrentTemplateA, sizeof(pcurrentTemplateA), ptemplateA, sizeof(pcurrentTemplateA));
            apLoadGameBuffer->LoadFormID(poriginalBase);
            bool bhasTemplate = false;
            for (TESActorBase** ptemplate = ptemplateA; ptemplate != ptemplateA + 13; ++ptemplate) {
                apLoadGameBuffer->LoadFormID(*ptemplate);
                if (*ptemplate)
                    bhasTemplate = true;
            }
            unsigned uisavedID = 0;
            apLoadGameBuffer->LoadFormID(uisavedID);
            unsigned iactorBaseChangeFlags = 0;
            apLoadGameBuffer->LoadData(&iactorBaseChangeFlags);
            const bool bchanged = memcmp(pcurrentTemplateA, ptemplateA, sizeof(pcurrentTemplateA)) != 0;
            if ((pactor && pactor->QProcess() && bchanged) || !pSaveLoadGame->QFlag1())
                pactor->SetObjectChanged(0, true);
            TESActorBase* ptempData = nullptr;
            bool bdeleteBase = false;
            bool bresetInventory = false;
            if (bchanged && !apLoadGameBuffer->CheckChangeFlags(0x8000020)) {
                bresetInventory = true;
                if (PowerArmor::QActorInPowerArmor(*pactor))
                    PowerArmor::ResetActorInPowerArmor(*pactor, false);
                pactor->RemoveInventoryChanges();
                pactor->ClearProcessItems();
            }
            if (pactor && poriginalBase && bhasTemplate && poriginalBase->GetUsesLeveledTemplate(0xffffffff)) {
                ptempData = TESActorBaseData::CreateTemplateActorBase(poriginalBase, ptemplateA);
                if (uisavedID) {
                    if (BSTSingletonSDMBase_pinstanceS_TESDataHandler->IsFormIDCreated(uisavedID)) {
                        pSaveLoadGame->ClearFormID(uisavedID);
                        ptempData->SetFormID(uisavedID, true);
                    } else {
                        TESForm::ReserveUnloadedFormID(ptempData->iFormID);
                    }
                }
                TESActorBase* const pactorBase = pactor->GetActorBase();
                if (BSTSingletonSDMBase_pinstanceS_TESDataHandler->IsFormIDCreated(pactorBase->iFormID))
                    delete pactorBase;
                pactor->SetObjectReference(ptempData);
            } else if (poldBase) {
                poriginalBase = poldBase;
                memcpy_s(ptemplateA, sizeof(pcurrentTemplateA), pcurrentTemplateA, sizeof(pcurrentTemplateA));
            } else {
                RemoveExtra(EXTRA_LEVELEDCREATURE);
            }
            if (bresetInventory)
                pactor->InitInventoryIfRequired(false);
            if (!ptempData) {
                ptempData = new TESNPC();
                bdeleteBase = true;
            }
            const unsigned iflags = apLoadGameBuffer->iChangeFlags;
            const unsigned ioldFlags = apLoadGameBuffer->iOldChangeFlags;
            const bool bflag = apLoadGameBuffer->QFlag3();
            apLoadGameBuffer->iChangeFlags = iactorBaseChangeFlags;
            apLoadGameBuffer->iOldChangeFlags = 0;
            apLoadGameBuffer->SetFlag3(false);
            ptempData->LoadGame(apLoadGameBuffer);
            ptempData->AddChangeFlags(iactorBaseChangeFlags);
            apLoadGameBuffer->iChangeFlags = iflags;
            apLoadGameBuffer->iOldChangeFlags = ioldFlags;
            apLoadGameBuffer->SetFlag3(bflag);
            if (bdeleteBase)
                delete ptempData;
            break;
        }
        case EXTRA_ACTIVATE_REF_CHILDREN: {
            ExtraActivateRefChildren* const pchildren = bpreexistingLoadingExtra[cextraType] ? static_cast<ExtraActivateRefChildren*>(GetExtraData(cextraType)) : nullptr;
            if (pchildren) {
                apLoadGameBuffer->LoadData(&pchildren->fActivateChildrenTimer);
            } else {
                float funused;
                apLoadGameBuffer->LoadData(&funused);
            }
            break;
        }
        case 0x4F: {
            bool bunused;
            bool bunused2;
            apLoadGameBuffer->LoadData(&bunused);
            apLoadGameBuffer->LoadData(&bunused2);
            break;
        }
        case EXTRA_LINKED_REF:
            GetLoadingExtra<ExtraLinkedRef>(bpreexistingLoadingExtra, cextraType)->LoadGame(apLoadGameBuffer);
            break;
        case EXTRA_ASHPILE_REF: {
            ExtraAshPileRef* const pashPile = GetLoadingExtra<ExtraAshPileRef>(bpreexistingLoadingExtra, cextraType);
            apLoadGameBuffer->LoadFormID(pashPile->hAshPileRef);
            NiPointer<TESObjectREFR> spref;
            ReferenceHandleManager::GetSmartPointer(pashPile->hAshPileRef, spref);
            if (pref && spref && (TESObjectREFR::IsAshPile(pref) || TESObjectREFR::IsAshPile(spref)))
            {
                ExtraDataList* const ppileList = spref->pExtraList;
                ppileList->SetAshPileRef(pref->GetHandle());
            } else
                RemoveExtra(pashPile, true);
            break;
        }
        case EXTRA_FOLLOWER_SWIM_BREADCRUMBS: {
            ExtraFollowerSwimBreadcrumbs* const pcrumbs = GetLoadingExtra<ExtraFollowerSwimBreadcrumbs>(bpreexistingLoadingExtra, cextraType);
            apLoadGameBuffer->LoadPoint(&pcrumbs->LeaderLocation);
            apLoadGameBuffer->LoadFormID(pcrumbs->LeaderNavMeshID);
            apLoadGameBuffer->LoadData(&pcrumbs->eLeaderState);
            const unsigned uicount = apLoadGameBuffer->LoadVariableSizedValue();
            for (unsigned i = 0; i < uicount; ++i) {
                ExtraFollowerSwimBreadcrumb* const pcrumb = new ExtraFollowerSwimBreadcrumb();
                apLoadGameBuffer->LoadPoint(&pcrumb->StartLocation);
                apLoadGameBuffer->LoadFormID(pcrumb->StartNavMeshID);
                apLoadGameBuffer->LoadPoint(&pcrumb->EndLocation);
                apLoadGameBuffer->LoadFormID(pcrumb->EndNavMeshID);
                apLoadGameBuffer->LoadData(&pcrumb->bEnteringWater);
                pcrumbs->CrumbList.AddHead(pcrumb);
            }
            break;
        }
        case EXTRA_ALIAS_INSTANCE_ARRAY:
            GetLoadingExtra<ExtraAliasInstanceArray>(bpreexistingLoadingExtra, cextraType)->LoadGame(apLoadGameBuffer);
            break;
        case EXTRA_PROMOTED_REF: {
            ExtraPromotedRef* const ppromoted = GetLoadingExtra<ExtraPromotedRef>(bpreexistingLoadingExtra, cextraType);
            const unsigned uicount = apLoadGameBuffer->LoadVariableSizedValue();
            ppromoted->PromotedRefOwners.SetSize(uicount);
            for (unsigned i = 0; i < uicount; ++i) {
                TESForm*& powner = ppromoted->PromotedRefOwners[i];
                unsigned uisavedID = 0;
                apLoadGameBuffer->LoadFormID(uisavedID);
                powner = TESForm::GetFormByNumericID(uisavedID);
            }
            break;
        }
        case EXTRA_FORCED_TARGET: {
            ExtraForcedTarget* const pforcedTarget = GetLoadingExtra<ExtraForcedTarget>(bpreexistingLoadingExtra, cextraType);
            apLoadGameBuffer->LoadFormID(pforcedTarget->hTarget);
            break;
        }
        case EXTRA_REFR_PATH:
            GetLoadingExtra<ExtraRefrPath>(bpreexistingLoadingExtra, cextraType)->LoadGame(apLoadGameBuffer);
            if (pref->pParentCell)
                TESObjectCELL::QueueMovingRefOperation(pref, true);
            break;
        case EXTRA_SCENE: {
            ExtraSceneData* const psceneData = GetLoadingExtra<ExtraSceneData>(bpreexistingLoadingExtra, cextraType);
            apLoadGameBuffer->LoadFormID(psceneData->pScene);
            if (!psceneData->pScene)
                RemoveExtra(psceneData, true);
            break;
        }
        case EXTRA_FORCED_LANDING_MARKER: {
            ExtraForcedLandingMarker* const pforcedMarker = GetLoadingExtra<ExtraForcedLandingMarker>(bpreexistingLoadingExtra, cextraType);
            apLoadGameBuffer->LoadFormID(pforcedMarker->hLandingMarker);
            break;
        }
        case EXTRA_ATTACHED_ARROWS_3D:
            GetLoadingExtra<ExtraAttachedArrows3D>(bpreexistingLoadingExtra, cextraType)->LoadGame(apLoadGameBuffer);
            break;
        case EXTRA_TEXTDISPLAY_DATA:
            GetLoadingExtra<ExtraTextDisplayData>(bpreexistingLoadingExtra, cextraType)->LoadGame(apLoadGameBuffer);
            break;
        case EXTRA_ACTIVATE_TEXT: {
            ExtraActivateText* const pactivateText = GetLoadingExtra<ExtraActivateText>(bpreexistingLoadingExtra, cextraType);
            apLoadGameBuffer->LoadFormID(pactivateText->pActivateText);
            break;
        }
        case EXTRA_FROMALIAS: {
            ExtraFromAlias* const pfromAlias = GetLoadingExtra<ExtraFromAlias>(bpreexistingLoadingExtra, cextraType);
            apLoadGameBuffer->LoadFormID(pfromAlias->pQuest);
            apLoadGameBuffer->LoadData(&pfromAlias->uiAliasID);
            break;
        }
        case EXTRA_ACTOR_INTERACTION:
            ExtraInteraction::LoadGame(apLoadGameBuffer);
            break;
        case EXTRA_GROUP_CONSTRAINT:
            GetLoadingExtra<ExtraGroupConstraint>(bpreexistingLoadingExtra, cextraType)->LoadGame(apLoadGameBuffer);
            break;
        case EXTRA_SCRIPTED_ANIM_DEPENDENCE:
            GetLoadingExtra<ExtraScriptedAnimDependence>(bpreexistingLoadingExtra, cextraType)->LoadGame(apLoadGameBuffer);
            break;
        case EXTRA_CACHED_SCALE: {
            ExtraCachedScale* const pcachedScale = GetLoadingExtra<ExtraCachedScale>(bpreexistingLoadingExtra, cextraType);
            apLoadGameBuffer->LoadData(&pcachedScale->f3DScale);
            apLoadGameBuffer->LoadData(&pcachedScale->fRefScale);
            break;
        }
        case EXTRA_SOUL: {
            ExtraSoul* const psoul = static_cast<ExtraSoul*>(bpreexistingLoadingExtra[cextraType] ? GetExtraData(cextraType) : AddExtra(new ExtraSoul(SOUL_NONE)));
            apLoadGameBuffer->LoadData(&psoul->cSoul);
            break;
        }
        case EXTRA_KEYWORDS:
            GetLoadingExtra<ExtraKeywords>(bpreexistingLoadingExtra, cextraType)->LoadGame(apLoadGameBuffer);
            break;
        case EXTRA_POWER_ARMOR: {
            ExtraPowerArmor* ppowerArmor = static_cast<ExtraPowerArmor*>(GetExtraData(EXTRA_POWER_ARMOR));
            if (!ppowerArmor)
                ppowerArmor = GetLoadingExtra<ExtraPowerArmor>(bpreexistingLoadingExtra, cextraType);
            ppowerArmor->LoadGame(apLoadGameBuffer);
            break;
        }
        case EXTRA_INPUT_ENABLE_LAYER:
            GetLoadingExtra<ExtraInputEnableLayer>(bpreexistingLoadingExtra, cextraType)->LoadGame(apLoadGameBuffer);
            break;
        case EXTRA_BENDABLE_SPLINE_PARAMS:
            GetLoadingExtra<ExtraBendableSplineParams>(bpreexistingLoadingExtra, cextraType)->LoadGame(apLoadGameBuffer);
            break;
        case EXTRA_WORKSHOP:
            GetLoadingExtra<Workshop::ExtraData>(bpreexistingLoadingExtra, cextraType)->LoadGame(apLoadGameBuffer);
            break;
        case EXTRA_POWER_LINKS:
            GetLoadingExtra<ExtraPowerLinks>(bpreexistingLoadingExtra, cextraType)->LoadGame(apLoadGameBuffer);
            break;
        case EXTRA_RADIO_RECEIVER:
            GetLoadingExtra<ExtraRadioReceiver>(bpreexistingLoadingExtra, cextraType)->LoadGame(apLoadGameBuffer);
            break;
        case EXTRA_RADIO_REPEATER:
            GetLoadingExtra<ExtraRadioRepeater>(bpreexistingLoadingExtra, cextraType)->LoadGame(apLoadGameBuffer);
            break;
        case EXTRA_CREATURE_AWAKE_SOUND: {
            ExtraCreatureAwakeSound* const pawakeSound = GetLoadingExtra<ExtraCreatureAwakeSound>(bpreexistingLoadingExtra, cextraType);
            if (!pawakeSound) {
                ExtraCreatureAwakeSound temp;
                temp.LoadGame(apLoadGameBuffer);
            } else {
                pawakeSound->LoadGame(apLoadGameBuffer);
            }
            break;
        }
        case EXTRA_CULLED_BONE:
            GetLoadingExtra<ExtraCulledBone>(bpreexistingLoadingExtra, cextraType)->LoadGame(apLoadGameBuffer);
            break;
        case EXTRA_ACTOR_VALUE_STORAGE:
            GetLoadingExtra<ExtraActorValueStorage>(bpreexistingLoadingExtra, cextraType)->LoadGame(apLoadGameBuffer);
            break;
        case EXTRA_DIRECT_AT_TARGET:
            GetLoadingExtra<ExtraDirectAtTarget>(bpreexistingLoadingExtra, cextraType)->LoadGame(apLoadGameBuffer);
            break;
        case EXTRA_OBJECT_BREAKABLE:
            GetLoadingExtra<ExtraObjectBreakable>(bpreexistingLoadingExtra, cextraType)->LoadGame(apLoadGameBuffer);
            break;
        case EXTRA_IGNORED_ATTRACT_KEYWORDS:
            GetLoadingExtra<ExtraIgnoredAttractKeywords>(bpreexistingLoadingExtra, cextraType)->LoadGame(apLoadGameBuffer);
            break;
        case EXTRA_ANIM_SOUNDS:
            GetLoadingExtra<ExtraAnimSounds>(bpreexistingLoadingExtra, cextraType)->LoadGame(apLoadGameBuffer);
            break;
        case EXTRA_ESSENTIAL_PROTECTED:
            GetLoadingExtra<ExtraEssentialProtected>(bpreexistingLoadingExtra, cextraType)->LoadGame(apLoadGameBuffer);
            break;
        case EXTRA_REF_INVESTED_GOLD:
            GetLoadingExtra<ExtraInvestedGold>(bpreexistingLoadingExtra, cextraType)->LoadGame(apLoadGameBuffer);
            break;
        case EXTRA_VOICE_TYPE:
            GetLoadingExtra<ExtraVoiceType>(bpreexistingLoadingExtra, cextraType)->LoadGame(apLoadGameBuffer);
            break;
        case EXTRA_PRIMITIVE:
            GetLoadingExtra<ExtraPrimitive>(bpreexistingLoadingExtra, cextraType)->LoadGame(apLoadGameBuffer);
            break;
        case EXTRA_FOLLOWER:
            break;
        default:
            SaveGameWarning("Unknown extra data type %u found in ExtraDataList::LoadGame", cextraType);
            break;
        }
        bpreexistingLoadingExtra[cextraType] = false;
    }

    for (unsigned char ctype = 0; ctype < 0xD6; ++ctype) {
        if (bpreexistingLoadingExtra[ctype] && ctype != EXTRA_OBJECTINSTANCE && ctype != EXTRA_LEVELEDCREATURE && ctype != EXTRA_CREATURE_AWAKE_SOUND) {
            BSAutoWriteLock lock(ExtraRWLock);
            if (ExtraData.HasExtra(ctype))
                delete ExtraData.UnlinkExtra(ctype);
        }
    }

    if (poldLinks) {
        const ReferenceHandle hthis = pref->GetHandle();
        RelinkTarget target = { this, &hthis };
        __declspec(align(8)) const bool bchildren = true;
        RelinkFunctor functor = { &target, poldLinks, &bchildren };
        BSTArray_ForEach_lambda_1b8f1074(poldLinks + 1, functor);
        delete poldLinks;
    }
}
}   // namespace ns_ExtraDataList_LoadGame
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
