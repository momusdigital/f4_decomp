#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include "shared/BGSSaveLoadBuffer.h"

// src: PC_PDB_2019 0x14009bfa0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumerator names, layouts, virtual slots; the save
//      helpers' layering as brief 026's verified texts have it)
// Private stand-ins over include/ BSTArray.h and BSSimpleList.h until include/ has these types.

class TESForm;
class TESObjectREFR;
class Actor;
class TESModel;
class BSSoundHandle;

// src: PDB 1.10.155 (members, the copy constructor and assignment it declares)

// src: PDB 1.10.155 (the extra data types this function saves)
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

// src: PDB 1.10.155 (the change flag and the form type this function names)
enum CHANGE_TYPE
{
    CHANGE_REFR_EXTRA_CREATED_ONLY = 0x40000000
};

enum ENUM_FORM_ID
{
    ASPC_ID = 0x13
};

// src: PDB 1.10.155 (member, CheckFlags, the constructor from int, the conversion to int)
class BGSChangeFlags
{
public:
    BGSChangeFlags(int aiFlags) : iFlags(aiFlags) {}

    bool CheckFlags(int aiFlags) const { return (iFlags & aiFlags) != 0; }
    operator int() const { return iFlags; }

    int iFlags;
};

// src: PDB 1.10.155 (members): the form header is packed, as the PDB lays it out (9 bytes, the change flags at 3)
#include <pshpack1.h>
struct BGSSaveLoadFormHeader
{
    uint8_t unknown000[0x3];
    BGSChangeFlags iChangeFlags;
    uint8_t unknown007[0x2];
};
#include <poppack.h>


// src: PDB 1.10.155 (member, constructor from a value, IsBitwiseNull, SetBitwiseNull, QIndex, QAge): the index in
// the low bits, the age above it
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(unsigned int auiBits) : iBits(auiBits) {}

    bool IsBitwiseNull() const { return iBits == 0; }
    void SetBitwiseNull() { iBits = 0; }
    unsigned int QIndex() const { return iBits & ((1 << IndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << AgeBits) - 1) << IndexBits); }

    unsigned int iBits;
};

// src: PDB 1.10.155 (base, constructors)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(unsigned int auiBits) : Handle(auiBits) {}
    BSPointerHandle(const Handle& aHandle) : Handle(aHandle) {}
    BSPointerHandle(const BSPointerHandle& aHandle) : Handle(aHandle) {}
};

// src: PDB 1.10.155 (virtual slots 0 to 3, members, the save helpers named here and their parameters); SaveData
// writes a value of its own size directly and hands any other size to SaveDataEndian, and SaveSimpleData grows the
// buffer when needed, as the game's own copies of them do
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    virtual TESForm* GetForm();
    virtual TESObjectREFR* GetReference();
    virtual Actor* GetActor();

    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);
    void SaveFormID(unsigned int aiFormID, unsigned int aiUnusuedMetaDataArg);
    template <class T, class Handle>
    void SaveFormID(BSPointerHandle<T, Handle> aHandle, unsigned int aiUnusuedMetaDataArg);
    void SaveString(const char* apString, unsigned int aiUnusuedMetaDataArg);
    inline void SaveString(const BSFixedString& arString, unsigned int aiUnusuedMetaDataArg);
    unsigned int StartVariableSizedValue();
    void SaveVariableSizedValue(unsigned int aiVariableValue, unsigned int aiPosition);
    void SaveVariableSizedValue(unsigned int aiVariableValue);
    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    __forceinline void SaveData(const NiPoint3* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        const NiPoint3 local((*apData).x, (*apData).y, (*apData).z);
        const NiPoint3 copy(local.x, local.y, local.z);
        if (auiSize != sizeof(NiPoint3))
        {
            SaveDataEndian(&copy, auiSize, sizeof(float), aiUnusuedMetaDataArg);
            return;
        }
        unsigned int newPosition = iBufferPosition + sizeof(NiPoint3);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        NiPoint3* pdest = reinterpret_cast<NiPoint3*>(Buffer.pBuffer + iBufferPosition);
        pdest->x = local.x;
        pdest->y = local.y;
        pdest->z = local.z;
        iBufferPosition = newPosition;
    }
    void SaveData(const float* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(float))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(float), aiUnusuedMetaDataArg);
    }
    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
    }
    void SaveData(const int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(int), aiUnusuedMetaDataArg);
    }
    void SaveData(const unsigned short* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned short))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned short), aiUnusuedMetaDataArg);
    }
    void SaveData(const short* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(short))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(short), aiUnusuedMetaDataArg);
    }
    void SaveData(const unsigned char* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned char))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned char), aiUnusuedMetaDataArg);
    }
    void SaveData(const char* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(char))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(char), aiUnusuedMetaDataArg);
    }
    void SaveData(const bool* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(bool))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(bool), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int auiMinSize);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (members, GetChangeFlags, SetChangeFlags, SetForm)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    BGSChangeFlags GetChangeFlags() { return Header.iChangeFlags; }
    void SetChangeFlags(BGSChangeFlags aFlags) { Header.iChangeFlags = aFlags; }
    void SetForm(TESForm* apForm) { pForm = apForm; }

private:
    BGSSaveLoadFormHeader Header;
    TESForm* pForm;
};

// src: PDB 1.10.155 (virtual slot 17 SaveGame, members); the slots this function does not call are named by their
// vtable offsets
class TESForm
{
public:
    virtual ~TESForm();
    virtual void unknownVirtual008();
    virtual void InitializeDataComponent();
    virtual void unknownVirtual018();
    virtual void InitComponent();
    virtual void unknown028();
    virtual void unknown030();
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
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    uint8_t unknown008[0xC];
    unsigned int iFormID;
    uint8_t unknown018[0x2];
    unsigned char cFormType;
};

class TESBoundObject : public TESForm
{
};


// src: PDB 1.10.155 (IncRefCount, DecRefCount, QHandleEntryIndex): the low ten bits of the count word are the
// references, the bits from 11 up the object's handle entry
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155 (members)
struct OBJ_REFR
{
    uint8_t unknown000[0x20];
    TESBoundObject* pObjectReference;
};

// src: PDB 1.10.155 (bases, member)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint8_t unknown030[0x90];
    OBJ_REFR data;
};

// src: PDB 1.10.155 (member, constructor, destructor, operator=, the conversions)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    // takes a reference to the new object before it lets go of the old one
    NiPointer& operator=(T* pObject)
    {
        T* pOld = m_pObject;
        if (pOld != pObject)
        {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;

// src: PDB 1.10.155 (Entry with its members, IsValid, IsInUse, QAge)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        // in use (bit 26) and of the handle's age
        bool IsValid(unsigned int auiAge) const { return IsInUse() && QAge() == auiAge; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3E00000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5>>::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (GetSmartPointer and its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // the object a handle names, counted, or none when its entry is free, of another age or of another object (a
    // stale handle is cleared)
    static bool GetSmartPointer(BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            unsigned int uiIndex = aHandle.QIndex();
            unsigned int uiAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
            if (!rEntry.IsValid(uiAge) || spSmartPointerOut->QHandleEntryIndex() != uiIndex)
            {
                aHandle.SetBitwiseNull();
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (IsFormIDCreated and its parameter)
class TESDataHandler
{
public:
    bool IsFormIDCreated(unsigned int aiFormID);
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;  // TESDataHandler::singleton (src: CommonLibF4 id 711558)

// the change flag each extra type is saved under, by type (a table the shared map does not name)
extern const int iExtraChangeFlags[];

// src: PDB 1.10.155 (SaveGameWarning and its parameter)
void SaveGameWarning(const char* apMessage, ...);

// src: PDB 1.10.155 (bases, members)
class TESBoundAnimObject : public TESBoundObject
{
public:
    uint8_t unknown020[0x48];
};

class TESActorBaseData
{
public:
    virtual ~TESActorBaseData();

    uint8_t unknown008[0x14];
    int iChangeFlags;
};

class TESActorBase : public TESBoundAnimObject, public TESActorBaseData
{
};

// src: PDB 1.10.155 (GetActorBase)
class Actor
{
public:
    TESActorBase* GetActorBase() const;
};

// src: PDB 1.10.155 (members, the destructor in slot 0, GetExtraType)
class BSExtraData
{
public:
    virtual ~BSExtraData();

    unsigned char GetExtraType() const { return cEtype; }

    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cEtype;
};

// src: PDB 1.10.155 (members, operator[], QSize)
template <class T, class Heap>
class BSTArray : public Heap, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
    uint32_t QSize() const { return size; }
};

class TESPackage : public TESForm
{
};

class TrespassPackage : public TESPackage
{
};

class TESKey : public TESBoundObject
{
};

class AlchemyItem : public TESBoundObject
{
};

class EnchantmentItem : public TESForm
{
};

class TESFaction : public TESForm
{
};

class TESTopic : public TESForm
{
};

class TESTopicInfo : public TESForm
{
};

class BGSDialogueBranch : public TESForm
{
};

class TESQuest : public TESForm
{
};

class BGSLocationRefType : public TESForm
{
};

// src: PDB 1.10.155 (the extra data classes this function reads, their members and SaveGame members)
class ExtraAttachRef : public BSExtraData
{
public:
    BSPointerHandle<TESObjectREFR> hAttachRef;
};

class ExtraGhost : public BSExtraData
{
public:
    bool bGhost;
};

class ExtraFavorite : public BSExtraData
{
public:
    char cQuickkeyIndex;
};

class ExtraHasNoRumors : public BSExtraData
{
public:
    bool bNoRumors;
};

class ExtraCanTalkToPlayer : public BSExtraData
{
public:
    bool bTalk;
};

class ExtraSoul : public BSExtraData
{
public:
    char cSoul;
};

class ExtraOutfitItem : public BSExtraData
{
public:
    unsigned int iID;
};

class ExtraCount : public BSExtraData
{
public:
    short iCount;
};

class BGSObjectInstanceExtra : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
};

class ExtraHealth : public BSExtraData
{
public:
    float fHealth;
};

class ExtraScale : public BSExtraData
{
public:
    float fScale;
};

class ExtraRangedDistOverride : public BSExtraData
{
public:
    float fMinDistance;
    float fMaxDistance;
};

struct OWNERSHIP_DATA
{
    TESForm* pOwner;
    unsigned int uiRefOwnerID;
    bool bNoCrime;
};

class ExtraOwnership : public BSExtraData
{
public:
    OWNERSHIP_DATA Data;
};

class ExtraRank : public BSExtraData
{
public:
    int iRank;
};

class ExtraLeveledItem : public BSExtraData
{
public:
    unsigned int iLevItemFormID;
};

class ExtraAmmo : public BSExtraData
{
public:
    unsigned int uiCount;
};

class ExtraModRank : public BSExtraData
{
public:
    unsigned int uiRank;
};

class ExtraUniqueID : public BSExtraData
{
public:
    unsigned short usUniqueID;
    unsigned int uiBaseID;
};

class ExtraGlobal : public BSExtraData
{
public:
    TESForm* pGlobal;
};

class ExtraStartingWorldOrCell : public BSExtraData
{
public:
    TESForm* pStartingWorldOrCell;
};

class ExtraCombatStyle : public BSExtraData
{
public:
    TESForm* pCombatStyle;
};

class ExtraEncounterZone : public BSExtraData
{
public:
    TESForm* pZone;
};

class ExtraLocation : public BSExtraData
{
public:
    TESForm* pLocation;
};

class ExtraSceneData : public BSExtraData
{
public:
    TESForm* pScene;
};

class ExtraActivateText : public BSExtraData
{
public:
    TESForm* pActivateText;
};

class ExtraLocationRefType : public BSExtraData
{
public:
    BSTArray<BGSLocationRefType*, BSTArrayHeapAllocator> LocRefTypeA;
};

class ExtraReferenceHandles : public BSExtraData
{
public:
    BSPointerHandle<TESObjectREFR> hOriginalRef;
    BSPointerHandle<TESObjectREFR> hContainerRef;
};

class ExtraTimeLeft : public BSExtraData
{
public:
    float fTime;
};

class ExtraCharge : public BSExtraData
{
public:
    float fCharge;
};

class ExtraObjectHealth : public BSExtraData
{
public:
    float fHealth;
};

class ExtraRadius : public BSExtraData
{
public:
    float fRadius;
};

class BGSDestructibleObjectForm
{
public:
    static int GetModelSwapIndex(TESForm* apForm, TESModel* apModelSwap);
};

class ExtraModelSwap : public BSExtraData
{
public:
    TESModel* pModelSwap;
    TESForm* pModelSwapForm;
};

class ExtraInitActions : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

struct WORLD_LOCATION
{
    TESForm* pLocationForm;
    NiPoint3 locPt;
    float fZRot;
};

class ExtraPackageStartLocation : public BSExtraData
{
public:
    WORLD_LOCATION worldLoc;
};

class ExtraPackage : public BSExtraData
{
public:
    TESPackage* pPack;
    int iindex;
    BSPointerHandle<TESObjectREFR> hTarget;
    bool bActionComplete;
    bool bActivated;
    bool bDoneOnce;
};

struct RunOncePackage
{
    TESPackage* pPackage;
    char cday;
};

class ExtraRunOncePacks : public BSExtraData
{
public:
    BSSimpleList<RunOncePackage*>* pPackageList;
};

class ExtraOpenCloseActivateRef : public BSExtraData
{
public:
    BSPointerHandle<TESObjectREFR> hActivateRef;
};

class SayOnceTopicInfos
{
public:
    TESTopicInfo* pInfo;
    int iDateStamp;
    float fHourStamp;
};

class ExtraSayTopicInfoOnceADay : public BSExtraData
{
public:
    BSSimpleList<SayOnceTopicInfos*>* pListofSaidOnceTopicInfos;
};

class DialogueItem
{
public:
    DialogueItem();

    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    uint8_t unknown000[0x40];
};

class ExtraSayToTopicInfo : public BSExtraData
{
public:
    TESTopic* pTopic;
    DialogueItem* pItem;
    BGSDialogueBranch* pExclusiveBranch;
    uint8_t unknown030[0x8];
    TESForm* pSoundOutput;
    TESForm* pCategory;
    float fVoiceTimer;
    float fVoiceLengthTotal;
    bool bVoicePaused;
    bool bVoiceDone;
    unsigned int SoundID;
};

namespace PackageNS
{
    enum CRIME_TYPE
    {
    };
}

class Crime
{
public:
    unsigned int iRefCount;
    PackageNS::CRIME_TYPE ecrime;
    uint8_t unknown008[0x40];
    unsigned int iCrimeNumber;
};

class ExtraPlayerCrimeList : public BSExtraData
{
public:
    BSSimpleList<Crime*>* pCrime;
};

class AITimeStamp
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    float fTimeStamp;
};

class ExtraFriendHits : public BSExtraData
{
public:
    void RemoveOldHits();

    BSTArray<AITimeStamp, BSTArrayHeapAllocator> Hits;
};

struct FACTION_RANK
{
    TESFaction* pFaction;
    char cRank;
};

class ExtraFactionChanges : public BSExtraData
{
public:
    bool bRemoveCrimeFaction;
    BSTArray<FACTION_RANK, BSTArrayHeapAllocator> FactionChangesA;
    TESFaction* pCrimeFaction;
};

// src: PDB 1.10.155 (virtual slots 1 and 5); the slots this function does not call are named by their vtable offsets
enum PTYPE
{
};

class ActorPackageData
{
public:
    virtual ~ActorPackageData();
    virtual PTYPE GetPackageType() = 0;
    virtual void GetProcedureExecState();
    virtual void SetProcedureExecState();
    virtual void ClearProcedureExecState();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) = 0;
};

class ExtraPackageData : public BSExtraData
{
public:
    ActorPackageData* pActorPackageData;
};

class MapMarkerData
{
public:
    uint8_t unknown000[0x10];
    unsigned char cFlags;
};

class ExtraMapMarker : public BSExtraData
{
public:
    MapMarkerData* pMapData;
};

class ExtraGuardedRefData : public BSExtraData
{
public:
    struct GuardInfo;

    BSTArray<GuardInfo, BSTArrayHeapAllocator> Guards;
};

struct ExtraGuardedRefData::GuardInfo
{
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    unsigned int GuardFormID;
    __int64 iGuardActiveTimeStamp;
    bool bOldStyleGuardPackage;
};

enum LEV_CREA_MODIFIER
{
};

class ExtraLevCreaModifier : public BSExtraData
{
public:
    LEV_CREA_MODIFIER eModifier;
};

class ExtraTresPassPackage : public BSExtraData
{
public:
    TrespassPackage* pPack;
};

struct REFR_LOCK
{
    unsigned char cBaseLevel;
    TESKey* pKey;
    char cFlags;
    unsigned int uiNumTries;
};

class ExtraLock : public BSExtraData
{
public:
    REFR_LOCK* pLock;
};

// src: PDB 1.10.155 (virtual slot 25 SaveGame); the slots before it are named by their vtable offsets
class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void unknownVirtual008();
    virtual void CastSpellImmediate();
    virtual void FindTouchTarget();
    virtual void RequestCastImpl();
    virtual void StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl();
    virtual void SpellCast();
    virtual void CheckCast();
    virtual void GetCasterStatsObject();
    virtual void GetCasterAsActor();
    virtual void GetCasterObjectReference();
    virtual void GetMagicNode();
    virtual void ClearMagicNode();
    virtual void SetCurrentSpellImpl();
    virtual void SelectSpellImpl();
    virtual void DeselectSpellImpl();
    virtual void SetSkipCheckCast();
    virtual void SetCastingTimerForCharge();
    virtual void GetCastingSource();
    virtual void GetIsDualCasting();
    virtual void SetDualCasting();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    uint8_t unknown008[0x40];
};

class ExtraMagicCaster : public BSExtraData, public MagicCaster
{
};

class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint8_t unknown008[0x10];
};

class ActiveEffectList
{
public:
    void Save(BGSSaveFormBuffer* apSaveGameBuffer) const;
};

class NonActorMagicTarget : public BSExtraData, public MagicTarget
{
public:
    TESObjectREFR* pTargetObject;
    ActiveEffectList lActiveEffectList;
};

class ExtraItemDropper : public BSExtraData
{
public:
    BSPointerHandle<TESObjectREFR> hDropper;
};

class ExtraPoison : public BSExtraData
{
public:
    AlchemyItem* QPoison();

    unsigned int uiCount;
    AlchemyItem* pPoison;
};

class ExtraEnchantment : public BSExtraData
{
public:
    unsigned short usCharge;
    bool bRemoveOnUnequip;
    EnchantmentItem* pEnchantment;
};

class ExtraHeadingTarget : public BSExtraData
{
public:
    BSPointerHandle<TESObjectREFR> hTarget;
};

class TBO_InstanceData;
class BGSObjectInstance
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer, TESObjectREFR* apRef, bool abSaveInstanceData) const;

    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

class DismemberedLimb
{
public:
    BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> ObjectArray;
    BSFixedString DismemberRoot;
    float fOffset;
    unsigned char cLimb;
    bool bLimbExploded;
    bool bObjectArrayIdentical;
    bool bLimbRemoved;
    bool bDisintegrationEffect;
};

namespace BGSBodyPartDefs
{
    enum CAUSE_OF_DEATH
    {
    };

    enum LIMB_ENUM
    {
    };
}

class ExtraDismemberedLimbs : public BSExtraData
{
public:
    unsigned short sLimbs;
    unsigned short AppliedTo3D;
    bool bEaten;
    BSTArray<DismemberedLimb*, BSTArrayHeapAllocator> DismemberedLimbs;
    TESForm* pDeathObject;
    BGSBodyPartDefs::CAUSE_OF_DEATH eCauseofDeath;
    BGSBodyPartDefs::LIMB_ENUM eLastHitLimb;
};

class ActorCause
{
public:
    int GetActorCauseID() { return iActorCauseID; }

    uint8_t unknown000[0x10];
    int iActorCauseID;
};

class ExtraActorCause : public BSExtraData
{
public:
    ActorCause* GetActorCause() { return spActorCause; }

    NiPointer<ActorCause> spActorCause;
};

class DoorTeleportData
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
};

class ExtraTeleport : public BSExtraData
{
public:
    DoorTeleportData* pTeleportData;
};

class ExtraLeveledCreature : public BSExtraData
{
public:
    TESActorBase* pOriginalBase;
    TESActorBase* pTemplateA[13];
};

class ExtraActivateRefChildren : public BSExtraData
{
public:
    uint8_t unknown018[0x10];
    float fActivateChildrenTimer;
};

class ExtraLinkedRef : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

class ExtraAshPileRef : public BSExtraData
{
public:
    BSPointerHandle<TESObjectREFR> hAshPileRef;
};

struct ExtraFollowerSwimBreadcrumb
{
    NiPoint3 StartLocation;
    unsigned int StartNavMeshID;
    NiPoint3 EndLocation;
    unsigned int EndNavMeshID;
    bool bEnteringWater;
};

enum BREADCRUMB_STATE
{
};

class ExtraFollowerSwimBreadcrumbs : public BSExtraData
{
public:
    BREADCRUMB_STATE eLeaderState;
    NiPoint3 LeaderLocation;
    unsigned int LeaderNavMeshID;
    BSSimpleList<ExtraFollowerSwimBreadcrumb*> CrumbList;
};

class ExtraAliasInstanceArray : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

class ExtraPromotedRef : public BSExtraData
{
public:
    BSTArray<TESForm*, BSTArrayHeapAllocator> PromotedRefOwners;
};

class ExtraForcedTarget : public BSExtraData
{
public:
    BSPointerHandle<TESObjectREFR> hTarget;
};

class ExtraFlags : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

class ExtraRefrPath : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
};

class ExtraForcedLandingMarker : public BSExtraData
{
public:
    BSPointerHandle<TESObjectREFR> hLandingMarker;
};

class ExtraAttachedArrows3D : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
};

class ExtraTextDisplayData : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

class ExtraFromAlias : public BSExtraData
{
public:
    TESQuest* pQuest;
    unsigned int uiAliasID;
};

class ExtraInteraction : public BSExtraData
{
public:
    bool ShouldSave(TESObjectREFR* apRef);
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

class ExtraGroupConstraint : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
};

class ExtraScriptedAnimDependence : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
};

class ExtraCachedScale : public BSExtraData
{
public:
    float f3DScale;
    float fRefScale;
};

class ExtraKeywords : public BSExtraData
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

class ExtraPowerArmor : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

class ExtraInputEnableLayer : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

class ExtraBendableSplineParams : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

namespace Workshop
{
    class ExtraData : public BSExtraData
    {
    public:
        void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
    };
}

class ExtraPowerLinks : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

class ExtraRadioReceiver : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

class ExtraRadioRepeater : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PDB 1.10.155 (members, the states, ShouldSave): a sound saves unless it plays at full volume
struct BGSAwakeSoundData
{
    enum State
    {
        ASD_PLAYING = 0
    };

    bool ShouldSave() const { return fVolume < 1.0f || eState != ASD_PLAYING; }

    uint8_t unknown000[0x8];
    unsigned int uiSoundFormID;
    float fVolume;
    State eState;
};

class ExtraCreatureAwakeSound : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    BGSAwakeSoundData Data;
};

class ExtraCulledBone : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

class ExtraActorValueStorage : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

class ExtraDirectAtTarget : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

class ExtraObjectBreakable : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
};

class ExtraIgnoredAttractKeywords : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
};

class ExtraAnimSounds : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

class ExtraEssentialProtected : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
};

class ExtraInvestedGold : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
};

class ExtraVoiceType : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
};

class ExtraPrimitive : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
};

// src: PDB 1.10.155 (member)
class BaseExtraList
{
public:
    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pFlags;
};

// src: PDB 1.10.155 (base range, members, GetExtraData, SaveGame)
class ExtraDataList
{
public:
    BSExtraData* GetExtraData(unsigned char aeType) const;
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    uint8_t unknown000[0x8];
    BaseExtraList ExtraData;
};

inline void BGSSaveGameBuffer::SaveString(const BSFixedString& arString, unsigned int aiUnusuedMetaDataArg)
{
    const char* pstring = arString.QString();
    SaveString(pstring, aiUnusuedMetaDataArg);
}

// The extra data of a reference saved into its form buffer: a count, then for every extra whose change flag the
// buffer carries (one that only created references save only for those), its type and its own data.
void ExtraDataList::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    unsigned int uicount = 0;
    unsigned int uiposition = apSaveGameBuffer->StartVariableSizedValue();
    TESObjectREFR* pref = apSaveGameBuffer->GetReference();
    Actor* pactor = apSaveGameBuffer->GetActor();
    bool bcreated = pref ? BSTSingletonSDMBase_pinstanceS_TESDataHandler->IsFormIDCreated(pref->iFormID) : false;

    for (BSExtraData* pextra = ExtraData.pHead; pextra; pextra = pextra->pNext)
    {
        unsigned char cextraType = pextra->GetExtraType();
        bool bsave = false;
        int ichangeFlag = iExtraChangeFlags[cextraType];
        if (ichangeFlag && apSaveGameBuffer->GetChangeFlags().CheckFlags(ichangeFlag))
            bsave = true;
        if (!bcreated && bsave && (ichangeFlag & CHANGE_REFR_EXTRA_CREATED_ONLY))
            continue;
        if (!bsave)
            continue;

        if (cextraType == EXTRA_ACTOR_INTERACTION)
            bsave = static_cast<ExtraInteraction*>(pextra)->ShouldSave(pref);
        else if (cextraType == EXTRA_CREATURE_AWAKE_SOUND)
            bsave = static_cast<ExtraCreatureAwakeSound*>(pextra)->Data.ShouldSave();
        else if (cextraType == EXTRA_PRIMITIVE)
            bsave = pref->data.pObjectReference && pref->data.pObjectReference->cFormType == ASPC_ID;
        if (!bsave)
            continue;

        apSaveGameBuffer->SaveData(&cextraType, sizeof(cextraType), 0);
        switch (cextraType)
        {
        case EXTRA_ATTACH_REF:
        {
            NiPointer<TESObjectREFR> spref;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
                static_cast<ExtraAttachRef*>(pextra)->hAttachRef, spref);
            apSaveGameBuffer->SaveFormID(spref, 0);
            break;
        }
        case EXTRA_GHOST:
        {
            ExtraGhost* pghost = static_cast<ExtraGhost*>(pextra);
            apSaveGameBuffer->SaveData(&pghost->bGhost, sizeof(pghost->bGhost), 0);
            break;
        }
        case EXTRA_FAVORITE:
        {
            ExtraFavorite* pfavorite = static_cast<ExtraFavorite*>(pextra);
            apSaveGameBuffer->SaveData(&pfavorite->cQuickkeyIndex, sizeof(pfavorite->cQuickkeyIndex), 0);
            break;
        }
        case EXTRA_NO_RUMORS:
        {
            ExtraHasNoRumors* pnoRumors = static_cast<ExtraHasNoRumors*>(pextra);
            apSaveGameBuffer->SaveData(&pnoRumors->bNoRumors, sizeof(pnoRumors->bNoRumors), 0);
            break;
        }
        case EXTRA_TALK_TO_PLAYER:
        {
            ExtraCanTalkToPlayer* ptalk = static_cast<ExtraCanTalkToPlayer*>(pextra);
            apSaveGameBuffer->SaveData(&ptalk->bTalk, sizeof(ptalk->bTalk), 0);
            break;
        }
        case EXTRA_SOUL:
        {
            ExtraSoul* psoul = static_cast<ExtraSoul*>(pextra);
            apSaveGameBuffer->SaveData(&psoul->cSoul, sizeof(psoul->cSoul), 0);
            break;
        }
        case EXTRA_OUTFIT_ITEM:
            apSaveGameBuffer->SaveFormID(static_cast<ExtraOutfitItem*>(pextra)->iID, 0);
            break;
        case EXTRA_COUNT:
        {
            ExtraCount* pcount = static_cast<ExtraCount*>(pextra);
            apSaveGameBuffer->SaveData(&pcount->iCount, sizeof(pcount->iCount), 0);
            break;
        }
        case EXTRA_OBJECTINSTANCE:
            static_cast<BGSObjectInstanceExtra*>(pextra)->SaveGame(apSaveGameBuffer);
            break;
        case EXTRA_HEALTH:
        {
            ExtraHealth* phealth = static_cast<ExtraHealth*>(pextra);
            apSaveGameBuffer->SaveData(&phealth->fHealth, sizeof(phealth->fHealth), 0);
            break;
        }
        case EXTRA_SCALE:
        {
            ExtraScale* pscale = static_cast<ExtraScale*>(pextra);
            apSaveGameBuffer->SaveData(&pscale->fScale, sizeof(pscale->fScale), 0);
            break;
        }
        case EXTRA_RANGEDISTOVERRIDE:
        {
            ExtraRangedDistOverride* poverride = static_cast<ExtraRangedDistOverride*>(pextra);
            apSaveGameBuffer->SaveData(&poverride->fMinDistance, sizeof(poverride->fMinDistance), 0);
            apSaveGameBuffer->SaveData(&poverride->fMaxDistance, sizeof(poverride->fMaxDistance), 0);
            break;
        }
        case EXTRA_OWNERSHIP:
        {
            ExtraOwnership* pownership = static_cast<ExtraOwnership*>(pextra);
            apSaveGameBuffer->SaveFormID(pownership->Data.pOwner, 0);
            apSaveGameBuffer->SaveFormID(pownership->Data.uiRefOwnerID, 0);
            apSaveGameBuffer->SaveData(&pownership->Data.bNoCrime, sizeof(pownership->Data.bNoCrime), 0);
            break;
        }
        case EXTRA_RANK:
        {
            ExtraRank* prank = static_cast<ExtraRank*>(pextra);
            apSaveGameBuffer->SaveData(&prank->iRank, sizeof(prank->iRank), 0);
            break;
        }
        case EXTRA_LEVELITEM:
        {
            ExtraLeveledItem* plevItem = static_cast<ExtraLeveledItem*>(pextra);
            apSaveGameBuffer->SaveData(&plevItem->iLevItemFormID, sizeof(plevItem->iLevItemFormID), 0);
            break;
        }
        case EXTRA_AMMO:
        {
            ExtraAmmo* pammo = static_cast<ExtraAmmo*>(pextra);
            apSaveGameBuffer->SaveData(&pammo->uiCount, sizeof(pammo->uiCount), 0);
            break;
        }
        case EXTRA_MODRANK:
        {
            ExtraModRank* pmodRank = static_cast<ExtraModRank*>(pextra);
            apSaveGameBuffer->SaveData(&pmodRank->uiRank, sizeof(pmodRank->uiRank), 0);
            break;
        }
        case EXTRA_UNIQUE_ID:
        {
            ExtraUniqueID* puniqueID = static_cast<ExtraUniqueID*>(pextra);
            apSaveGameBuffer->SaveData(&puniqueID->usUniqueID, sizeof(puniqueID->usUniqueID), 0);
            apSaveGameBuffer->SaveFormID(puniqueID->uiBaseID, 0);
            break;
        }
        case EXTRA_GLOBAL:
            apSaveGameBuffer->SaveFormID(static_cast<ExtraGlobal*>(pextra)->pGlobal, 0);
            break;
        case EXTRA_STARTINGWORLDORCELL:
            apSaveGameBuffer->SaveFormID(static_cast<ExtraStartingWorldOrCell*>(pextra)->pStartingWorldOrCell, 0);
            break;
        case EXTRA_COMBAT_STYLE:
            apSaveGameBuffer->SaveFormID(static_cast<ExtraCombatStyle*>(pextra)->pCombatStyle, 0);
            break;
        case EXTRA_ENCOUNTERZONE:
            apSaveGameBuffer->SaveFormID(static_cast<ExtraEncounterZone*>(pextra)->pZone, 0);
            break;
        case EXTRA_LOCATION:
            apSaveGameBuffer->SaveFormID(static_cast<ExtraLocation*>(pextra)->pLocation, 0);
            break;
        case EXTRA_SCENE:
            apSaveGameBuffer->SaveFormID(static_cast<ExtraSceneData*>(pextra)->pScene, 0);
            break;
        case EXTRA_ACTIVATE_TEXT:
            apSaveGameBuffer->SaveFormID(static_cast<ExtraActivateText*>(pextra)->pActivateText, 0);
            break;
        case EXTRA_LOCATIONREFTYPE:
            apSaveGameBuffer->SaveFormID(static_cast<ExtraLocationRefType*>(pextra)->LocRefTypeA[0], 0);
            break;
        case EXTRA_REFERENCE_HANDLE:
        {
            ExtraReferenceHandles* phandles = static_cast<ExtraReferenceHandles*>(pextra);
            apSaveGameBuffer->SaveFormID(phandles->hOriginalRef, 0);
            apSaveGameBuffer->SaveFormID(phandles->hContainerRef, 0);
            break;
        }
        case EXTRA_TIMELEFT:
        {
            ExtraTimeLeft* ptimeLeft = static_cast<ExtraTimeLeft*>(pextra);
            apSaveGameBuffer->SaveData(&ptimeLeft->fTime, sizeof(ptimeLeft->fTime), 0);
            break;
        }
        case EXTRA_CHARGE:
        {
            ExtraCharge* pcharge = static_cast<ExtraCharge*>(pextra);
            apSaveGameBuffer->SaveData(&pcharge->fCharge, sizeof(pcharge->fCharge), 0);
            break;
        }
        case EXTRA_OBJECT_HEALTH:
        {
            ExtraObjectHealth* pobjectHealth = static_cast<ExtraObjectHealth*>(pextra);
            apSaveGameBuffer->SaveData(&pobjectHealth->fHealth, sizeof(pobjectHealth->fHealth), 0);
            break;
        }
        case EXTRA_RADIUS:
        {
            ExtraRadius* pradius = static_cast<ExtraRadius*>(pextra);
            apSaveGameBuffer->SaveData(&pradius->fRadius, sizeof(pradius->fRadius), 0);
            break;
        }
        case EXTRA_MODEL_SWAP:
        {
            ExtraModelSwap* pmodelSwap = static_cast<ExtraModelSwap*>(pextra);
            apSaveGameBuffer->SaveFormID(pmodelSwap->pModelSwapForm, 0);
            int iindex = BGSDestructibleObjectForm::GetModelSwapIndex(pmodelSwap->pModelSwapForm,
                                                                      pmodelSwap->pModelSwap);
            apSaveGameBuffer->SaveData(&iindex, sizeof(iindex), 0);
            break;
        }
        case EXTRA_INITACTIONS:
            static_cast<ExtraInitActions*>(pextra)->SaveGame(apSaveGameBuffer);
            break;
        case EXTRA_PACKAGESTARTLOC:
        {
            ExtraPackageStartLocation* pstartLocation = static_cast<ExtraPackageStartLocation*>(pextra);
            apSaveGameBuffer->SaveFormID(pstartLocation->worldLoc.pLocationForm, 0);
            apSaveGameBuffer->SaveData(&pstartLocation->worldLoc.locPt, sizeof(pstartLocation->worldLoc.locPt), 0);
            apSaveGameBuffer->SaveData(&pstartLocation->worldLoc.fZRot, sizeof(pstartLocation->worldLoc.fZRot), 0);
            break;
        }
        case EXTRA_PACKAGE:
        {
            ExtraPackage* ppackage = static_cast<ExtraPackage*>(pextra);
            apSaveGameBuffer->SaveFormID(ppackage->pPack, 0);
            apSaveGameBuffer->SaveFormID(ppackage->hTarget, 0);
            apSaveGameBuffer->SaveData(&ppackage->iindex, sizeof(ppackage->iindex), 0);
            apSaveGameBuffer->SaveData(&ppackage->bActionComplete, sizeof(ppackage->bActionComplete), 0);
            apSaveGameBuffer->SaveData(&ppackage->bActivated, sizeof(ppackage->bActivated), 0);
            apSaveGameBuffer->SaveData(&ppackage->bDoneOnce, sizeof(ppackage->bDoneOnce), 0);
            break;
        }
        case EXTRA_RUN_ONCE_PACKAGES:
        {
            unsigned int uipackageCount = 0;
            unsigned int uipackagePosition = apSaveGameBuffer->StartVariableSizedValue();
            for (BSSimpleList<RunOncePackage*>* pnode = static_cast<ExtraRunOncePacks*>(pextra)->pPackageList; pnode;
                 pnode = pnode->m_pkNext)
            {
                RunOncePackage* prunOnce = pnode->m_item;
                if (prunOnce)
                {
                    apSaveGameBuffer->SaveFormID(prunOnce->pPackage, 0);
                    apSaveGameBuffer->SaveData(&prunOnce->cday, sizeof(prunOnce->cday), 0);
                    ++uipackageCount;
                }
            }
            apSaveGameBuffer->SaveVariableSizedValue(uipackageCount, uipackagePosition);
            break;
        }
        case EXTRA_OPENCLOSEACTIVATE_REF:
            apSaveGameBuffer->SaveFormID(static_cast<ExtraOpenCloseActivateRef*>(pextra)->hActivateRef, 0);
            break;
        case EXTRA_SAY_ONCE_A_DAY_TOPIC_INFO:
        {
            unsigned int uiinfoCount = 0;
            unsigned int uiinfoPosition = apSaveGameBuffer->StartVariableSizedValue();
            for (BSSimpleList<SayOnceTopicInfos*>* pnode =
                     static_cast<ExtraSayTopicInfoOnceADay*>(pextra)->pListofSaidOnceTopicInfos;
                 pnode; pnode = pnode->m_pkNext)
            {
                SayOnceTopicInfos* psaidOnce = pnode->m_item;
                if (psaidOnce)
                {
                    apSaveGameBuffer->SaveFormID(psaidOnce->pInfo, 0);
                    apSaveGameBuffer->SaveData(&psaidOnce->iDateStamp, sizeof(psaidOnce->iDateStamp), 0);
                    apSaveGameBuffer->SaveData(&psaidOnce->fHourStamp, sizeof(psaidOnce->fHourStamp), 0);
                    ++uiinfoCount;
                }
            }
            apSaveGameBuffer->SaveVariableSizedValue(uiinfoCount, uiinfoPosition);
            break;
        }
        case EXTRA_FOLLOWER:
        case EXTRA_CANNOTWEAR:
            break;
        case EXTRA_SAY_TO_TOPIC_INFO:
        {
            ExtraSayToTopicInfo* psayTo = static_cast<ExtraSayToTopicInfo*>(pextra);
            apSaveGameBuffer->SaveFormID(psayTo->pTopic, 0);
            apSaveGameBuffer->SaveData(&psayTo->bVoiceDone, sizeof(psayTo->bVoiceDone), 0);
            apSaveGameBuffer->SaveData(&psayTo->fVoiceTimer, sizeof(psayTo->fVoiceTimer), 0);
            apSaveGameBuffer->SaveFormID(psayTo->pExclusiveBranch, 0);
            apSaveGameBuffer->SaveData(&psayTo->fVoiceLengthTotal, sizeof(psayTo->fVoiceLengthTotal), 0);
            if (!psayTo->pItem)
                psayTo->pItem = new DialogueItem;
            psayTo->pItem->SaveGame(apSaveGameBuffer);
            apSaveGameBuffer->SaveFormID(psayTo->pSoundOutput, 0);
            apSaveGameBuffer->SaveFormID(psayTo->pCategory, 0);
            apSaveGameBuffer->SaveData(&psayTo->SoundID, sizeof(psayTo->SoundID), 0);
            break;
        }
        case EXTRA_PLAYERCRIMELIST:
        {
            unsigned int uicrimeCount = 0;
            unsigned int uicrimePosition = apSaveGameBuffer->StartVariableSizedValue();
            for (BSSimpleList<Crime*>* pnode = static_cast<ExtraPlayerCrimeList*>(pextra)->pCrime; pnode;
                 pnode = pnode->m_pkNext)
            {
                Crime* pcrime = pnode->m_item;
                if (pcrime)
                {
                    unsigned int icrimeNumber = pcrime->iCrimeNumber;
                    PackageNS::CRIME_TYPE ecrimeType = pcrime->ecrime;
                    apSaveGameBuffer->SaveData(&icrimeNumber, sizeof(icrimeNumber), 0);
                    apSaveGameBuffer->SaveDataEndian(&ecrimeType, sizeof(ecrimeType), sizeof(ecrimeType), 0);
                    ++uicrimeCount;
                }
            }
            apSaveGameBuffer->SaveVariableSizedValue(uicrimeCount, uicrimePosition);
            break;
        }
        case EXTRA_FRIEND_HITS:
        {
            ExtraFriendHits* pfriendHits = static_cast<ExtraFriendHits*>(pextra);
            pfriendHits->RemoveOldHits();
            BSTArray<AITimeStamp, BSTArrayHeapAllocator>* phits = &pfriendHits->Hits;
            unsigned int uihitCount = phits ? pfriendHits->Hits.QSize() : 0;
            apSaveGameBuffer->SaveVariableSizedValue(uihitCount);
            for (unsigned int uihit = 0; uihit < uihitCount; ++uihit)
                (*phits)[uihit].SaveGame(apSaveGameBuffer);
            break;
        }
        case EXTRA_FACTION_CHANGES:
        {
            ExtraFactionChanges* pchanges = static_cast<ExtraFactionChanges*>(pextra);
            BSTArray<FACTION_RANK, BSTArrayHeapAllocator>* pranks = &pchanges->FactionChangesA;
            unsigned int uirankCount = pranks ? pranks->QSize() : 0;
            apSaveGameBuffer->SaveVariableSizedValue(uirankCount);
            for (unsigned int uirank = 0; uirank < uirankCount; ++uirank)
            {
                FACTION_RANK& rank = (*pranks)[uirank];
                apSaveGameBuffer->SaveFormID(rank.pFaction, 0);
                apSaveGameBuffer->SaveData(&rank.cRank, sizeof(rank.cRank), 0);
            }
            apSaveGameBuffer->SaveFormID(pchanges->pCrimeFaction, 0);
            apSaveGameBuffer->SaveData(&pchanges->bRemoveCrimeFaction, sizeof(pchanges->bRemoveCrimeFaction), 0);
            break;
        }
        case EXTRA_PACKAGE_DATA:
        {
            ExtraPackageData* ppackageData = static_cast<ExtraPackageData*>(pextra);
            char cpackDataType = ppackageData->pActorPackageData
                                     ? static_cast<char>(ppackageData->pActorPackageData->GetPackageType())
                                     : -1;
            apSaveGameBuffer->SaveData(&cpackDataType, sizeof(cpackDataType), 0);
            if (ppackageData->pActorPackageData)
            {
                TESForm* pform = apSaveGameBuffer->GetForm();
                ExtraPackage* ppackage = static_cast<ExtraPackage*>(GetExtraData(EXTRA_PACKAGE));
                apSaveGameBuffer->SetForm(ppackage ? ppackage->pPack : 0);
                ppackageData->pActorPackageData->SaveGame(apSaveGameBuffer);
                apSaveGameBuffer->SetForm(pform);
            }
            break;
        }
        case EXTRA_MAPMARKER:
        {
            ExtraMapMarker* pmapMarker = static_cast<ExtraMapMarker*>(pextra);
            unsigned char cflags = 0;
            if (pmapMarker->pMapData)
                cflags = pmapMarker->pMapData->cFlags;
            apSaveGameBuffer->SaveData(&cflags, sizeof(cflags), 0);
            break;
        }
        case EXTRA_GUARDED_REF_DATA:
        {
            ExtraGuardedRefData* pguardedRef = static_cast<ExtraGuardedRefData*>(pextra);
            BSTArray<ExtraGuardedRefData::GuardInfo, BSTArrayHeapAllocator>* pguards = &pguardedRef->Guards;
            unsigned int uiguardCount = pguards ? pguardedRef->Guards.QSize() : 0;
            apSaveGameBuffer->SaveVariableSizedValue(uiguardCount);
            for (unsigned int uiguard = 0; uiguard < uiguardCount; ++uiguard)
                (*pguards)[uiguard].SaveGame(apSaveGameBuffer);
            break;
        }
        case EXTRA_LEVCREA_MOD:
        {
            ExtraLevCreaModifier* pmodifier = static_cast<ExtraLevCreaModifier*>(pextra);
            apSaveGameBuffer->SaveDataEndian(&pmodifier->eModifier, sizeof(pmodifier->eModifier),
                                             sizeof(pmodifier->eModifier), 0);
            break;
        }
        case EXTRA_TRESPASS_PACKAGE:
        {
            ExtraTresPassPackage* ptrespass = static_cast<ExtraTresPassPackage*>(pextra);
            apSaveGameBuffer->SaveFormID(ptrespass->pPack, 0);
            if (ptrespass->pPack)
                ptrespass->pPack->SaveGame(apSaveGameBuffer);
            break;
        }
        case EXTRA_LOCK:
        {
            ExtraLock* plock = static_cast<ExtraLock*>(pextra);
            apSaveGameBuffer->SaveData(&plock->pLock->cBaseLevel, sizeof(plock->pLock->cBaseLevel), 0);
            apSaveGameBuffer->SaveData(&plock->pLock->cFlags, sizeof(plock->pLock->cFlags), 0);
            apSaveGameBuffer->SaveFormID(plock->pLock->pKey, 0);
            apSaveGameBuffer->SaveData(&plock->pLock->uiNumTries, sizeof(plock->pLock->uiNumTries), 0);
            break;
        }
        case EXTRA_MAGICCASTER:
            static_cast<ExtraMagicCaster*>(pextra)->SaveGame(apSaveGameBuffer);
            break;
        case EXTRA_MAGICTARGET:
        {
            NonActorMagicTarget* pmagicTarget = static_cast<NonActorMagicTarget*>(pextra);
            apSaveGameBuffer->SaveFormID(pmagicTarget->pTargetObject, 0);
            pmagicTarget->lActiveEffectList.Save(apSaveGameBuffer);
            break;
        }
        case EXTRA_ITEMDROPPER:
            apSaveGameBuffer->SaveFormID(static_cast<ExtraItemDropper*>(pextra)->hDropper, 0);
            break;
        case EXTRA_POISON:
        {
            ExtraPoison* ppoison = static_cast<ExtraPoison*>(pextra);
            apSaveGameBuffer->SaveFormID(ppoison->QPoison(), 0);
            apSaveGameBuffer->SaveData(&ppoison->uiCount, sizeof(ppoison->uiCount), 0);
            break;
        }
        case EXTRA_ENCHANTMENT:
        {
            ExtraEnchantment* penchantment = static_cast<ExtraEnchantment*>(pextra);
            apSaveGameBuffer->SaveFormID(penchantment->pEnchantment, 0);
            apSaveGameBuffer->SaveData(&penchantment->usCharge, sizeof(penchantment->usCharge), 0);
            break;
        }
        case EXTRA_HEAD_TRACK_TARGET:
            apSaveGameBuffer->SaveFormID(static_cast<ExtraHeadingTarget*>(pextra)->hTarget, 0);
            break;
        case EXTRA_DISMEMBERED_LIMBS:
        {
            ExtraDismemberedLimbs* plimbs = static_cast<ExtraDismemberedLimbs*>(pextra);
            apSaveGameBuffer->SaveData(&plimbs->sLimbs, sizeof(plimbs->sLimbs), 0);
            apSaveGameBuffer->SaveDataEndian(&plimbs->eCauseofDeath, sizeof(plimbs->eCauseofDeath),
                                             sizeof(plimbs->eCauseofDeath), 0);
            apSaveGameBuffer->SaveDataEndian(&plimbs->eLastHitLimb, sizeof(plimbs->eLastHitLimb),
                                             sizeof(plimbs->eLastHitLimb), 0);
            apSaveGameBuffer->SaveData(&plimbs->bEaten, sizeof(plimbs->bEaten), 0);
            apSaveGameBuffer->SaveFormID(plimbs->pDeathObject, 0);
            BSTArray<DismemberedLimb*, BSTArrayHeapAllocator>* plimbArray = &plimbs->DismemberedLimbs;
            unsigned int uilimbCount = plimbArray ? plimbs->DismemberedLimbs.QSize() : 0;
            apSaveGameBuffer->SaveVariableSizedValue(uilimbCount);
            for (unsigned int uilimb = 0; uilimb < uilimbCount; ++uilimb)
            {
                DismemberedLimb* const& plimb = (*plimbArray)[uilimb];
                apSaveGameBuffer->SaveData(&plimb->fOffset, sizeof(plimb->fOffset), 0);
                apSaveGameBuffer->SaveData(&plimb->cLimb, sizeof(plimb->cLimb), 0);
                apSaveGameBuffer->SaveData(&plimb->bLimbExploded, sizeof(plimb->bLimbExploded), 0);
                apSaveGameBuffer->SaveData(&plimb->bObjectArrayIdentical, sizeof(plimb->bObjectArrayIdentical), 0);
                apSaveGameBuffer->SaveData(&plimb->bLimbRemoved, sizeof(plimb->bLimbRemoved), 0);
                apSaveGameBuffer->SaveData(&plimb->bDisintegrationEffect, sizeof(plimb->bDisintegrationEffect), 0);
                apSaveGameBuffer->SaveString(plimb->DismemberRoot, 0);
                BSTArray<BGSObjectInstance, BSTArrayHeapAllocator>* pobjects = &plimb->ObjectArray;
                unsigned int uiobjectCount = plimb && pobjects ? pobjects->QSize() : 0;
                apSaveGameBuffer->SaveVariableSizedValue(uiobjectCount);
                for (unsigned int uiobject = 0; uiobject < uiobjectCount; ++uiobject)
                    plimb->ObjectArray[uiobject].SaveGame(apSaveGameBuffer, pref, true);
            }
            break;
        }
        case EXTRA_ACTOR_CAUSE:
        {
            ActorCause* pcause = static_cast<ExtraActorCause*>(pextra)->GetActorCause();
            int iactorCauseID = pcause ? pcause->GetActorCauseID() : -1;
            apSaveGameBuffer->SaveData(&iactorCauseID, sizeof(iactorCauseID), 0);
            break;
        }
        case EXTRA_TELEPORT:
            static_cast<ExtraTeleport*>(pextra)->pTeleportData->SaveGame(apSaveGameBuffer);
            break;
        case EXTRA_LEVELEDCREATURE:
        {
            ExtraLeveledCreature* pleveled = static_cast<ExtraLeveledCreature*>(pextra);
            apSaveGameBuffer->SaveFormID(pleveled->pOriginalBase, 0);
            for (TESActorBase* ptemplate : pleveled->pTemplateA)
                apSaveGameBuffer->SaveFormID(ptemplate, 0);
            TESActorBase* pactorBase = pactor->GetActorBase();
            apSaveGameBuffer->SaveFormID(pactorBase, 0);
            int iactorBaseChangeFlags = pactorBase->iChangeFlags;
            apSaveGameBuffer->SaveData(&iactorBaseChangeFlags, sizeof(iactorBaseChangeFlags), 0);
            BGSChangeFlags formFlags = apSaveGameBuffer->GetChangeFlags();
            apSaveGameBuffer->SetChangeFlags(iactorBaseChangeFlags);
            pactorBase->SaveGame(apSaveGameBuffer);
            apSaveGameBuffer->SetChangeFlags(formFlags);
            break;
        }
        case EXTRA_ACTIVATE_REF_CHILDREN:
        {
            ExtraActivateRefChildren* pchildren = static_cast<ExtraActivateRefChildren*>(pextra);
            apSaveGameBuffer->SaveData(&pchildren->fActivateChildrenTimer, sizeof(pchildren->fActivateChildrenTimer),
                                       0);
            break;
        }
        case EXTRA_LINKED_REF:
            static_cast<ExtraLinkedRef*>(pextra)->SaveGame(apSaveGameBuffer);
            break;
        case EXTRA_ASHPILE_REF:
            apSaveGameBuffer->SaveFormID(static_cast<ExtraAshPileRef*>(pextra)->hAshPileRef, 0);
            break;
        case EXTRA_FOLLOWER_SWIM_BREADCRUMBS:
        {
            ExtraFollowerSwimBreadcrumbs* pcrumbs = static_cast<ExtraFollowerSwimBreadcrumbs*>(pextra);
            apSaveGameBuffer->SaveData(&pcrumbs->LeaderLocation, sizeof(pcrumbs->LeaderLocation), 0);
            apSaveGameBuffer->SaveFormID(pcrumbs->LeaderNavMeshID, 0);
            apSaveGameBuffer->SaveDataEndian(&pcrumbs->eLeaderState, sizeof(pcrumbs->eLeaderState),
                                             sizeof(pcrumbs->eLeaderState), 0);
            unsigned int uicrumbCount = 0;
            unsigned int uicrumbPosition = apSaveGameBuffer->StartVariableSizedValue();
            for (BSSimpleList<ExtraFollowerSwimBreadcrumb*>* pnode = &pcrumbs->CrumbList; pnode;
                 pnode = pnode->m_pkNext)
            {
                ExtraFollowerSwimBreadcrumb* pcrumb = pnode->m_item;
                if (pcrumb)
                {
                    apSaveGameBuffer->SaveData(&pcrumb->StartLocation, sizeof(pcrumb->StartLocation), 0);
                    apSaveGameBuffer->SaveFormID(pcrumb->StartNavMeshID, 0);
                    apSaveGameBuffer->SaveData(&pcrumb->EndLocation, sizeof(pcrumb->EndLocation), 0);
                    apSaveGameBuffer->SaveFormID(pcrumb->EndNavMeshID, 0);
                    apSaveGameBuffer->SaveData(&pcrumb->bEnteringWater, sizeof(pcrumb->bEnteringWater), 0);
                    ++uicrumbCount;
                }
            }
            apSaveGameBuffer->SaveVariableSizedValue(uicrumbCount, uicrumbPosition);
            break;
        }
        case EXTRA_ALIAS_INSTANCE_ARRAY:
            static_cast<ExtraAliasInstanceArray*>(pextra)->SaveGame(apSaveGameBuffer);
            break;
        case EXTRA_PROMOTED_REF:
        {
            ExtraPromotedRef* ppromoted = static_cast<ExtraPromotedRef*>(pextra);
            BSTArray<TESForm*, BSTArrayHeapAllocator>* powners = &ppromoted->PromotedRefOwners;
            unsigned int uiownerCount = powners ? ppromoted->PromotedRefOwners.QSize() : 0;
            apSaveGameBuffer->SaveVariableSizedValue(uiownerCount);
            for (unsigned int uiowner = 0; uiowner < uiownerCount; ++uiowner)
                apSaveGameBuffer->SaveFormID((*powners)[uiowner], 0);
            break;
        }
        case EXTRA_FORCED_TARGET:
            apSaveGameBuffer->SaveFormID(static_cast<ExtraForcedTarget*>(pextra)->hTarget, 0);
            break;
        case EXTRA_FLAGS:
            static_cast<ExtraFlags*>(pextra)->SaveGame(apSaveGameBuffer);
            break;
        case EXTRA_REFR_PATH:
            static_cast<ExtraRefrPath*>(pextra)->SaveGame(apSaveGameBuffer);
            break;
        case EXTRA_FORCED_LANDING_MARKER:
            apSaveGameBuffer->SaveFormID(static_cast<ExtraForcedLandingMarker*>(pextra)->hLandingMarker, 0);
            break;
        case EXTRA_ATTACHED_ARROWS_3D:
            static_cast<ExtraAttachedArrows3D*>(pextra)->SaveGame(apSaveGameBuffer);
            break;
        case EXTRA_TEXTDISPLAY_DATA:
            static_cast<ExtraTextDisplayData*>(pextra)->SaveGame(apSaveGameBuffer);
            break;
        case EXTRA_FROMALIAS:
        {
            ExtraFromAlias* pfromAlias = static_cast<ExtraFromAlias*>(pextra);
            apSaveGameBuffer->SaveFormID(pfromAlias->pQuest, 0);
            apSaveGameBuffer->SaveData(&pfromAlias->uiAliasID, sizeof(pfromAlias->uiAliasID), 0);
            break;
        }
        case EXTRA_ACTOR_INTERACTION:
            static_cast<ExtraInteraction*>(pextra)->SaveGame(apSaveGameBuffer);
            break;
        case EXTRA_GROUP_CONSTRAINT:
            static_cast<ExtraGroupConstraint*>(pextra)->SaveGame(apSaveGameBuffer);
            break;
        case EXTRA_SCRIPTED_ANIM_DEPENDENCE:
            static_cast<ExtraScriptedAnimDependence*>(pextra)->SaveGame(apSaveGameBuffer);
            break;
        case EXTRA_CACHED_SCALE:
        {
            ExtraCachedScale* pcachedScale = static_cast<ExtraCachedScale*>(pextra);
            apSaveGameBuffer->SaveData(&pcachedScale->f3DScale, sizeof(pcachedScale->f3DScale), 0);
            apSaveGameBuffer->SaveData(&pcachedScale->fRefScale, sizeof(pcachedScale->fRefScale), 0);
            break;
        }
        case EXTRA_KEYWORDS:
            static_cast<ExtraKeywords*>(pextra)->SaveGame(apSaveGameBuffer);
            break;
        case EXTRA_POWER_ARMOR:
            static_cast<ExtraPowerArmor*>(pextra)->SaveGame(apSaveGameBuffer);
            break;
        case EXTRA_INPUT_ENABLE_LAYER:
            static_cast<ExtraInputEnableLayer*>(pextra)->SaveGame(apSaveGameBuffer);
            break;
        case EXTRA_BENDABLE_SPLINE_PARAMS:
            static_cast<ExtraBendableSplineParams*>(pextra)->SaveGame(apSaveGameBuffer);
            break;
        case EXTRA_WORKSHOP:
            static_cast<Workshop::ExtraData*>(pextra)->SaveGame(apSaveGameBuffer);
            break;
        case EXTRA_POWER_LINKS:
            static_cast<ExtraPowerLinks*>(pextra)->SaveGame(apSaveGameBuffer);
            break;
        case EXTRA_RADIO_RECEIVER:
            static_cast<ExtraRadioReceiver*>(pextra)->SaveGame(apSaveGameBuffer);
            break;
        case EXTRA_RADIO_REPEATER:
            static_cast<ExtraRadioRepeater*>(pextra)->SaveGame(apSaveGameBuffer);
            break;
        case EXTRA_CREATURE_AWAKE_SOUND:
            static_cast<ExtraCreatureAwakeSound*>(pextra)->SaveGame(apSaveGameBuffer);
            break;
        case EXTRA_CULLED_BONE:
            static_cast<ExtraCulledBone*>(pextra)->SaveGame(apSaveGameBuffer);
            break;
        case EXTRA_ACTOR_VALUE_STORAGE:
            static_cast<ExtraActorValueStorage*>(pextra)->SaveGame(apSaveGameBuffer);
            break;
        case EXTRA_DIRECT_AT_TARGET:
            static_cast<ExtraDirectAtTarget*>(pextra)->SaveGame(apSaveGameBuffer);
            break;
        case EXTRA_OBJECT_BREAKABLE:
            static_cast<ExtraObjectBreakable*>(pextra)->SaveGame(apSaveGameBuffer);
            break;
        case EXTRA_IGNORED_ATTRACT_KEYWORDS:
            static_cast<ExtraIgnoredAttractKeywords*>(pextra)->SaveGame(apSaveGameBuffer);
            break;
        case EXTRA_ANIM_SOUNDS:
            static_cast<ExtraAnimSounds*>(pextra)->SaveGame(apSaveGameBuffer);
            break;
        case EXTRA_ESSENTIAL_PROTECTED:
            static_cast<ExtraEssentialProtected*>(pextra)->SaveGame(apSaveGameBuffer);
            break;
        case EXTRA_REF_INVESTED_GOLD:
            static_cast<ExtraInvestedGold*>(pextra)->SaveGame(apSaveGameBuffer);
            break;
        case EXTRA_VOICE_TYPE:
            static_cast<ExtraVoiceType*>(pextra)->SaveGame(apSaveGameBuffer);
            break;
        case EXTRA_PRIMITIVE:
            static_cast<ExtraPrimitive*>(pextra)->SaveGame(apSaveGameBuffer);
            break;
        default:
            SaveGameWarning("Unknown extra data type %u found in ExtraDataList::SaveGame", cextraType);
            break;
        }
        ++uicount;
    }

    apSaveGameBuffer->SaveVariableSizedValue(uicount, uiposition);
}
