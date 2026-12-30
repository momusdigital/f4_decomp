// Functions of shared/tesforms/objects/TESObjectARMA in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "CHUNK_ID.h"
#include "ENUM_FORM_ID.h"
#include "TESFileContainer.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include <new>
#include <string.h>
#include "Setting.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/FormFactoryBase.h"
#include "TESObjectREFR.h"
#include "SEX.h"
#include "BaseFormComponent.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/BGSSaveFormBuffer.h"
#include "types/BGSPreviewTransform.h"
#include "types/BGSBipedObjectForm.h"
#include "types/BGSListForm.h"
#include "types/BGSFootstepSet.h"
#include "types/BGSMaterialSwap.h"
#include "types/BGSSoundTagComponent.h"

// @f4 0x14032e1d0  shared/tesforms/objects/TESObjectARMA.cpp:191
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESObjectARMA_Load {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS

extern char BSTScatterTableKernel_deadbeef_BSFixedString_NiPoint3;
void* AllocateDefaultAlignedBytes(size_t auiSize);

extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}

class TESFile;
class TBO_InstanceData;
class TESBoundObject;
class TESRace;
struct FORM;
struct FORM_GROUP;
template<class T0, class T1> struct BSTDefaultScatterTable;
template<class T0, class T1, template<class, class> class T2> class BSTHashMap;
namespace BGSMod { namespace Template {
class Items;
}}


class TESForm;

// src: PDB 1.10.155 (class TESForm: its virtuals in slot order and its members)
class TESForm : public BaseFormComponent
{
public:
    virtual ~TESForm();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent *apCopyFC);
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile *formal);
    virtual bool LoadPartial(TESFile *formal);
    virtual bool LoadEdit(TESFile *apFile);
    virtual TESForm *CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm *, TESForm *, BSTDefaultScatterTable> *apCopyMap);
    virtual bool AddChange(int aiChangeFlags);
    virtual void RemoveChange(int aiChangeFlags);
    virtual bool FindInFileFast(TESFile *apFile);
    virtual bool CheckSaveGame(BGSSaveFormBuffer *formal) const;
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer *apBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer *formal);
    virtual void Revert(BGSLoadFormBuffer *formal);
    virtual void InitItemImpl();
    virtual TESFile *GetRevertFile() const;
    virtual TESFile *GetDescriptionOwnerFile() const;
    virtual ENUM_FORM_ID GetSavedFormType() const;
    virtual void GetFormDetailedString(char *apDest, unsigned int auiSize) const;
    virtual bool GetKnown() const;
    virtual bool GetRandomAnim() const;
    virtual bool GetPlayable(const TBO_InstanceData *formal) const;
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
    virtual void LoadObjectBound(TESFile *formal);
    virtual void SavePreviewTransform(CHUNK_ID formal);
    virtual void LoadPreviewTransform(TESFile *formal);
    virtual bool IsBoundObject() const;
    virtual bool IsObject() const;
    virtual bool IsMagicItem() const;
    virtual bool IsWater() const;
    virtual TESObjectREFR *IsReference();
    virtual const TESObjectREFR *IsReference() const;
    virtual unsigned int GetRefCount() const;
    virtual const char *GetTextForParsedSubTag(const BSFixedString &aSubTag) const;
    virtual void Copy(TESForm *apCopy);
    virtual bool BelongsInGroup(FORM *, bool, bool);
    virtual void CreateGroupData(FORM *apOutGroupFORM, FORM_GROUP *apParentGroup);
    virtual unsigned int GetFormEditorIDLength() const;
    virtual const char *GetFormEditorID() const;
    virtual bool SetFormEditorID(const char *formal);
    virtual bool IsParentForm();
    virtual bool IsParentFormTree();
    virtual bool IsFormTypeChild(unsigned char formal);
    virtual bool LoopingActivate(TESObjectREFR *apItemActivated, TESObjectREFR *apActionRef);
    virtual bool Activate(TESObjectREFR *, TESObjectREFR *, TESBoundObject *, int);
    virtual void SetFormID(unsigned int aiID, bool abUpdateFile);
    virtual const char *GetObjectTypeName() const;
    virtual bool QAvailableInGame() const;
    virtual BGSMod::Template::Items *GetObjectTemplate();
    virtual BGSPreviewTransform *GetPreviewTransform();
    virtual BGSSoundTagComponent *GetSoundTagComponent();
    virtual unsigned int GetFilledSlots() const;
    virtual unsigned int GetFilledSlotsImpl() const;
    virtual float GetDesirability(TBO_InstanceData *, const TESForm *) const;

    void LoadForm(TESFile *apFile);
    void LoadData(TESFile *apFile, void *data, unsigned short size);
    void LoadVMData(TESFile *apFile) const;
    void LoadSoundTagComponent(TESFile *apFile);
    void SetInitialized(bool value);

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    unsigned char unknown001b[0x5];
};

// src: PDB 1.10.155 (class TESObject: the primary base)
class TESObject : public TESForm
{
};

// src: PDB 1.10.155 (class TESRaceForm: its member at its offset)
class TESRaceForm
{
public:
    virtual ~TESRaceForm();

    TESRace *pFormRace;
};


class BGSTextureSet;
class BGSArtObject;
class BGSModelMaterialSwap;

namespace BSResource {
class ID;
}

// src: PDB 1.10.155 (class TESModel: its virtuals in slot order and its members)
class TESModel : public BaseFormComponent
{
public:
    virtual ~TESModel();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent *apCopyFC);
    virtual const char *GetModel() const;
    virtual void SetModel(const char *model);
    virtual BGSModelMaterialSwap *GetAsModelMaterialSwap();

    static void LoadFlags(TESModel *model, TESFile *apFile);
    static void LoadModelChildDataChunk(TESModel *model, TESFile *apFile);

    BSFixedString cModel;
    BSResource::ID *pTexturesA;
    BSResource::ID *pMaterialsA;
    unsigned int *pAddonsA;
    unsigned char uiNumTextures;
    unsigned char uiNumTexturesSRGB;
    unsigned char uiNumAddons;
    unsigned char NumMaterials;
    unsigned char cFlags;
    unsigned char unknown02d[0x3];
};

// src: PDB 1.10.155 (class BGSModelMaterialSwap: its virtuals in slot order and its members)
class BGSModelMaterialSwap : public TESModel
{
public:
    virtual ~BGSModelMaterialSwap();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(TESForm *apForm);
    virtual void CopyComponent(BaseFormComponent *apCopyFC);
    virtual BGSModelMaterialSwap *GetAsModelMaterialSwap();

    static void LoadModelMaterialSwapChunk(BGSModelMaterialSwap *model, TESFile *apFile);
    static void LoadColorRemappingIndexChunk(BGSModelMaterialSwap *model, TESFile *apFile);

    BGSMaterialSwap *pSwapForm;
    float fColorRemappingIndex;
};

namespace BGSMod { namespace Template {
// src: PDB 1.10.155 (class BGSMod::Template::Items: the load operation used here)
class Items
{
public:
    void Load(TESFile *apFile);
};
}}

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }

    void clear()
    {
        if (this->data)
            this->size = 0;
    }

    void Add(const T& item)
    {
        uint32_t index;
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kAllocator(this);
            index = AddUninitialized(kAllocator, this->capacity, sizeof(T));
        }
        new (&(*this)[index]) T(item);
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !pNext; }
    const K& GetKey() const { return first; }
    V& GetValue() { return second; }
    BSTScatterTableEntry* GetNext() const { return pNext; }
    void SetNext(BSTScatterTableEntry* apEntry) { pNext = apEntry; }
    void Construct(const K& aKey, const V& aValue, BSTScatterTableEntry* apNext)
    {
        new (&first) K(aKey);
        V& rValue = second;
        rValue = aValue;
        pNext = apNext;
    }
    void Relocate(const BSTScatterTableEntry& arOther) { memcpy_s(this, sizeof(BSTScatterTableEntry), &arOther, sizeof(arOther)); }

    K first;
    V second;
    BSTScatterTableEntry* pNext;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy;

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString> {
    static bool Equal(const BSFixedString& aLeft, const BSFixedString& aRight) { return aLeft.pData == aRight.pData; }
    static unsigned int Hash(const BSFixedString& aKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<uint64_t>(aKey.pData), 0);
        return uiHash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    BSTScatterTableHeapAllocator() {}

    uint64_t unk00;
    E* pEntries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef HashPolicy Hasher;
    typedef Allocator AllocatorType;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    BSTScatterTableKernel(Entry* apTerminator) : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(apTerminator) {}

    Entry* GetEntry(Entry* apTable, unsigned int auiHash) const { return apTable + (auiHash & (uiSize - 1)); }

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& aKey, const Value& aValue);
    Entry* GetNewEntry(Entry* apTable);

    template <class F>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, F& arPreviousValueHandler);

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pTerminator;
};

// @f4-second-body 0x14032fd40
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, F& arPreviousValueHandler)
{
    if (apTable) {
        Entry* pEntry = GetEntry(apTable, auiHashValue);
        if (pEntry->IsEmpty()) {
            pEntry->Construct(aKey, aValue, pTerminator);
            --uiFree;
            return true;
        }

        Entry* pCurrent = pEntry;
        do {
            if (Traits::Hasher::Equal(pCurrent->GetKey(), aKey)) {
                arPreviousValueHandler(pCurrent->GetValue());
                pCurrent->GetValue() = aValue;
                return true;
            }
            pCurrent = pCurrent->GetNext();
        } while (pCurrent != pTerminator);

        Entry* pNew = GetNewEntry(apTable);
        if (pNew) {
            Entry* pHome = GetEntry(apTable, Traits::Hasher::Hash(pEntry->GetKey()));
            if (pEntry == pHome) {
                ConstructEntry(pNew, pEntry->GetNext(), aKey, aValue);
                pEntry->SetNext(pNew);
            } else {
                while (pHome->GetNext() != pEntry)
                    pHome = pHome->GetNext();
                pNew->Relocate(*pEntry);
                pHome->SetNext(pNew);
                ConstructEntry(pEntry, pTerminator, aKey, aValue);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    BSTScatterTableBase() : Kernel(reinterpret_cast<typename Kernel::Entry*>(&BSTScatterTableKernel_deadbeef_BSFixedString_NiPoint3)) { this->pEntries = 0; }

    __forceinline void SetAt(const typename Kernel::Key& aKey, const typename Kernel::Value& aValue)
    {
        unsigned int uiHash = Traits::Hasher::Hash(aKey);
        typename Kernel::NoOpPreviousValueFunctor kFunctor;
        while (!Kernel::SetAt(this->pEntries, uiHash, aKey, aValue, kFunctor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V>
struct BSTDefaultScatterTable;

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    static void* operator new(size_t auiSize) { return AllocateDefaultAlignedBytes(auiSize); }

    void SetAt(const K& aKey, const V& aValue) { kTable.SetAt(aKey, aValue); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > kTable;
};

class TESFile {
public:
    ENUM_FORM_ID GetTESForm();
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* apData, unsigned int auiSize);

    uint8_t unknown000[0x2b8];
    unsigned int m_actualChunkSize;
    uint8_t unknown2bc[0x104];
};

struct OBJ_ARMA_OLD {
    unsigned char cPriority;
    unsigned char cModelRange[0x2];
    unsigned char cUnused[0x2];
    unsigned char cSoundValue;
    unsigned char unknown006[0x2];
    float fWeaponAdjust;
};

struct OBJ_ARMA {
    OBJ_ARMA(OBJ_ARMA_OLD aOAO)
    {
        cPriorityA[0] = cPriorityA[1] = aOAO.cPriority;
        cModelRange[0] = aOAO.cModelRange[0];
        cModelRange[1] = aOAO.cModelRange[1];
        cUnused[0] = aOAO.cUnused[0];
        cUnused[1] = aOAO.cUnused[1];
        cSoundValue = aOAO.cSoundValue;
        fWeaponAdjust = aOAO.fWeaponAdjust;
    }

    unsigned char cPriorityA[0x2];
    unsigned char cModelRange[0x2];
    unsigned char cUnused[0x2];
    unsigned char cSoundValue;
    unsigned char unknown007;
    float fWeaponAdjust;
};

typedef BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable> ScaleModifierMap;

class TESObjectARMA : public TESObject, public TESRaceForm, public BGSBipedObjectForm {
public:
    virtual bool Load(TESFile* apFile);
    void UpdateBipedFacebonesModel(SEX eSex, bool abUpdate);

    OBJ_ARMA data;
    BGSModelMaterialSwap bipedModel[0x2];
    BGSModelMaterialSwap bipedModelFacebones[0x2];
    BGSModelMaterialSwap bipedModel1stPerson[0x2];
    BGSTextureSet* pSkinTexturesA[0x2];
    BGSListForm* pSkinTextureSwapListsA[0x2];
    BSTArray<TESRace*> AdditionalRaces;
    BGSFootstepSet* pFootstepSet;
    BGSArtObject* pArtObject;
    ScaleModifierMap* pScaleModifiers[0x2];
};

// src: PC_PDB_2019 0x14032e1d0
bool TESObjectARMA::Load(TESFile* apFile)
{
    ENUM_FORM_ID eFormType = apFile->GetTESForm();
    unsigned int currentBoneScaleSex = 0;
    BSFixedString currentBoneScaleBone;
    if ((unsigned char)eFormType != 0x69)
        return false;

    AdditionalRaces.clear();
    LoadForm(apFile);
    SetInitialized(false);

    CHUNK_ID eChunk = apFile->GetTESChunk();
    while (eChunk) {
        char stringBuf[260];
        unsigned int id;
        OBJ_ARMA_OLD oldData;
        NiPoint3 scales;
        switch (eChunk) {
        case NAM0_ID:
            apFile->GetChunkData(&id, sizeof(id));
            pSkinTexturesA[0] = reinterpret_cast<BGSTextureSet*>(static_cast<uintptr_t>(id));
            break;
        case NAM1_ID:
            apFile->GetChunkData(&id, sizeof(id));
            pSkinTexturesA[1] = reinterpret_cast<BGSTextureSet*>(static_cast<uintptr_t>(id));
            break;
        case NAM2_ID:
            apFile->GetChunkData(&id, sizeof(id));
            pSkinTextureSwapListsA[0] = reinterpret_cast<BGSListForm*>(static_cast<uintptr_t>(id));
            break;
        case NAM3_ID:
            apFile->GetChunkData(&id, sizeof(id));
            pSkinTextureSwapListsA[1] = reinterpret_cast<BGSListForm*>(static_cast<uintptr_t>(id));
            break;
        case BOD2_ID:
            apFile->GetChunkData(&bipedModelData.iBipedObjectSlots, sizeof(bipedModelData.iBipedObjectSlots));
            break;
        case MOD2_ID:
            apFile->GetChunkData(stringBuf, sizeof(stringBuf));
            bipedModel[0].SetModel(stringBuf);
            break;
        case MOD3_ID:
            apFile->GetChunkData(stringBuf, sizeof(stringBuf));
            bipedModel[1].SetModel(stringBuf);
            break;
        case MOD4_ID:
            apFile->GetChunkData(stringBuf, sizeof(stringBuf));
            bipedModel1stPerson[0].SetModel(stringBuf);
            break;
        case MOD5_ID:
            apFile->GetChunkData(stringBuf, sizeof(stringBuf));
            bipedModel1stPerson[1].SetModel(stringBuf);
            break;
        case MO2F_ID:
            TESModel::LoadFlags(&bipedModel[0], apFile);
            break;
        case MO3F_ID:
            TESModel::LoadFlags(&bipedModel[1], apFile);
            break;
        case MO4F_ID:
            TESModel::LoadFlags(&bipedModel1stPerson[0], apFile);
            break;
        case MO5F_ID:
            TESModel::LoadFlags(&bipedModel1stPerson[1], apFile);
            break;
        case MO2C_ID:
            BGSModelMaterialSwap::LoadColorRemappingIndexChunk(&bipedModel[0], apFile);
            break;
        case MO3C_ID:
            BGSModelMaterialSwap::LoadColorRemappingIndexChunk(&bipedModel[1], apFile);
            break;
        case MO4C_ID:
            BGSModelMaterialSwap::LoadColorRemappingIndexChunk(&bipedModel1stPerson[0], apFile);
            break;
        case MO5C_ID:
            BGSModelMaterialSwap::LoadColorRemappingIndexChunk(&bipedModel1stPerson[1], apFile);
            break;
        case MO2S_ID:
            BGSModelMaterialSwap::LoadModelMaterialSwapChunk(&bipedModel[0], apFile);
            break;
        case MO3S_ID:
            BGSModelMaterialSwap::LoadModelMaterialSwapChunk(&bipedModel[1], apFile);
            break;
        case MO4S_ID:
            BGSModelMaterialSwap::LoadModelMaterialSwapChunk(&bipedModel1stPerson[0], apFile);
            break;
        case MO5S_ID:
            BGSModelMaterialSwap::LoadModelMaterialSwapChunk(&bipedModel1stPerson[1], apFile);
            break;
        case MO2T_ID:
            TESModel::LoadModelChildDataChunk(&bipedModel[0], apFile);
            break;
        case MO3T_ID:
            TESModel::LoadModelChildDataChunk(&bipedModel[1], apFile);
            break;
        case MO4T_ID:
            TESModel::LoadModelChildDataChunk(&bipedModel1stPerson[0], apFile);
            break;
        case MO5T_ID:
            TESModel::LoadModelChildDataChunk(&bipedModel1stPerson[1], apFile);
            break;
        case DATA_ID:
            LoadData(apFile, &oldData, sizeof(oldData));
            // Q14: the first eight bytes of the old record are copied in before the conversion (the game keeps this store)
            *reinterpret_cast<uint64_t*>(&data) = *reinterpret_cast<uint64_t*>(&oldData);
            data = OBJ_ARMA(oldData);
            break;
        case DNAM_ID:
            apFile->GetChunkData(&data, sizeof(data));
            break;
        case BSMB_ID:
            apFile->GetChunkData(stringBuf, sizeof(stringBuf));
            currentBoneScaleBone = stringBuf;
            break;
        case BSMS_ID:
            apFile->GetChunkData(&scales, sizeof(scales));
            if (!pScaleModifiers[currentBoneScaleSex])
                pScaleModifiers[currentBoneScaleSex] = new ScaleModifierMap;
            pScaleModifiers[currentBoneScaleSex]->SetAt(currentBoneScaleBone, scales);
            break;
        case BSMP_ID:
            apFile->GetChunkData(&currentBoneScaleSex, sizeof(currentBoneScaleSex));
            break;
        case MODL_ID:
            apFile->GetChunkData(&id, sizeof(id));
            AdditionalRaces.Add(reinterpret_cast<TESRace*>(static_cast<uintptr_t>(id)));
            break;
        case EDID_ID: {
            AutoMemContext kContext(0x62);
            MemoryManager::AutoScrapBuffer buffer(apFile->m_actualChunkSize, 8);
            char* pBuffer = static_cast<char*>(buffer.pPtr);
            apFile->GetChunkData(pBuffer, apFile->m_actualChunkSize);
            SetFormEditorID(pBuffer);
        } break;
        case OBND_ID:
            LoadObjectBound(apFile);
            break;
        case OBTE_ID:
        case OBML_ID:
        case OBLT_ID: {
            BGSMod::Template::Items* pItems = GetObjectTemplate();
            if (pItems)
                pItems->Load(apFile);
        } break;
        case VMAD_ID:
            LoadVMData(apFile);
            break;
        case SNDD_ID:
            apFile->GetChunkData(&id, sizeof(id));
            pFootstepSet = reinterpret_cast<BGSFootstepSet*>(static_cast<uintptr_t>(id));
            break;
        case ONAM_ID:
            apFile->GetChunkData(&id, sizeof(id));
            pArtObject = reinterpret_cast<BGSArtObject*>(static_cast<uintptr_t>(id));
            break;
        case RNAM_ID: {
            unsigned int tempint = 0;
            apFile->GetChunkData(&tempint, sizeof(tempint));
            pFormRace = reinterpret_cast<TESRace*>(static_cast<uintptr_t>(tempint));
        } break;
        case PTRN_ID:
            LoadPreviewTransform(apFile);
            break;
        case STCP_ID:
            LoadSoundTagComponent(apFile);
            break;
        default:
            break;
        }

        if (!apFile->NextChunk())
            break;
        eChunk = apFile->GetTESChunk();
    }

    UpdateBipedFacebonesModel(SEX_MALE, false);
    UpdateBipedFacebonesModel(SEX_FEMALE, false);
    return true;
}
}   // namespace ns_TESObjectARMA_Load
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14032fd40  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_NiPoint3_NoOpPreviousValueFunctor {
// Source: disassembly of 0x14032fd40; PC_PDB_2019 function facts (SetAt parameter names) and class layouts of
// BSTScatterTableKernel (uiSize 4, uiFree 8, uiLastFree 0xc, pTerminator 0x10), BSTScatterTableEntry,
// BSTScatterTableDefaultKVStorage; shared NiPoint3.h; decorated names of every callee.

namespace BSStringPool {
    class Entry;
}

// Q5: private copy of the layout-only shared BSFixedString (the shared header declares no members yet)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& arString);   // src: PC_PDB_2019 BSFixedString::BSFixedString (copy)
    ~BSFixedString();   // src: PC_PDB_2019 BSFixedString::~BSFixedString (map 0x141b41e60); the key's real destructor, it shapes the no-free-entry branch
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }   // src: reasoned (interned handles compare by pointer, disasm +0x80)
    BSStringPool::Entry* pData;   // 0x0
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 aValue, unsigned int auiSeed);
}

// src: PC_PDB_2019 struct BSTScatterTableDefaultKVStorage (Key, Value)
template<class K, class V> struct BSTScatterTableDefaultKVStorage {
    BSTScatterTableDefaultKVStorage(const K& aKey, const V& aValue) : Key(aKey) {   // src: reasoned (key copy then value copy, disasm +0x43)
        CopyValue(Value, aValue);
    }
    static void CopyValue(V& arDest, const V& arSource) {   // src: reasoned (member-wise value copy, disasm +0x53); Q14: copy through its own reference, as the game's NiPoint3 copy does
        arDest.x = arSource.x;
        arDest.y = arSource.y;
        arDest.z = arSource.z;
    }
    K Key;
    V Value;
};

// src: PC_PDB_2019 struct BSTScatterTableEntry (pNext after the storage)
template<class K, class V, template<class, class> class S> struct BSTScatterTableEntry : public S<K, V> {
    BSTScatterTableEntry(const K& aKey, const V& aValue, BSTScatterTableEntry* apNext) : S<K, V>(aKey, aValue), pNext(apNext) {}   // src: reasoned (storage then link, disasm +0x43)
    BSTScatterTableEntry* pNext;
};

// src: PC_PDB_2019 struct BSTScatterTableDefaultHashPolicy<BSFixedString>
template<class K> struct BSTScatterTableDefaultHashPolicy {
    unsigned int operator()(const K& arKey) const {   // src: reasoned (CRC32 of the handle, disasm +0xac)
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        return uiCRC;
    }
};


// src: PC_PDB_2019 struct BSTScatterTableTraits
template<class K, class V, template<class, class> class S, class H, class A, int N> struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef H hasher;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
};

// src: PC_PDB_2019 class BSTScatterTableKernel (24 bytes)
template<class Traits> class BSTScatterTableKernel : public Traits, public Traits::hasher {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor {
        void operator()(const mapped_type&) {}   // src: reasoned (no-op handler, nothing emitted)
    };

    entry_type* GetNewEntry(entry_type* apTable);   // src: PDB function facts (BSTScatterTableKernel::GetNewEntry; exe call target at +0x9b)
    static void ConstructEntry(entry_type* apEntry, entry_type* apNext, const key_type& aKey, const mapped_type& aValue) {   // src: reasoned (key copy, value copy, link, disasm +0x3f)
        new (apEntry) entry_type(aKey, aValue, apNext);
    }

    template<class F> bool SetAt(entry_type* apTable, unsigned int auiHashValue, const key_type& aKey, const mapped_type& aValue, F& arPreviousValueHandler);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

// src: PC_PDB_2019 0x14032fd40
template<class Traits> template<class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apTable, unsigned int auiHashValue, const key_type& aKey, const mapped_type& aValue, F& arPreviousValueHandler)
{
    bool bResult = false;   // Q14: one result flag with a loop that stops on it, as the matched twin SetAt does
    if (apTable) {
        entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
        if (!pEntry->pNext) {
            ConstructEntry(pEntry, pTerminator, aKey, aValue);
            --uiFree;
            bResult = true;
        } else {
            entry_type* pIter = pEntry;
            do {
                if (pIter->Key == aKey) {
                    arPreviousValueHandler(pIter->Value);
                    pIter->Value = aValue;
                    bResult = true;
                } else {
                    pIter = pIter->pNext;
                }
            } while (!bResult && pIter != pTerminator);   // Q14: loop tests the result flag
            if (!bResult) {
                entry_type* pFree = GetNewEntry(apTable);
                if (pFree) {
                    entry_type* pHome = &apTable[Traits::hasher::operator()(pEntry->Key) & (uiSize - 1)];
                    if (pEntry == pHome) {
                        ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                        pEntry->pNext = pFree;
                    } else {
                        while (pHome->pNext != pEntry)
                            pHome = pHome->pNext;
                        memcpy_s(pFree, sizeof(entry_type), pEntry, sizeof(entry_type));
                        pHome->pNext = pFree;
                        ConstructEntry(pEntry, pTerminator, aKey, aValue);
                    }
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}

typedef BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage> >, 8> > FixedStringPointKernel;   // src: reasoned (typedef only)
template bool FixedStringPointKernel::SetAt<FixedStringPointKernel::NoOpPreviousValueFunctor>(FixedStringPointKernel::entry_type*, unsigned int, const BSFixedString&, const NiPoint3&, FixedStringPointKernel::NoOpPreviousValueFunctor&);
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_NiPoint3_NoOpPreviousValueFunctor

// @f4 0x140330110  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_TESObjectARMA_105_57_1_ctor {
// The constructor of ConcreteObjectFormFactory<TESObjectARMA, 105, 57, 1>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 105 (0x69); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESObjectARMA;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) LocalIFormFactory {
public:
    LocalIFormFactory(const char* a_name) : name(a_name) {}
    virtual ~LocalIFormFactory();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, LocalIFormFactory* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public LocalIFormFactory {
public:
    ConcreteFormFactory(const char* a_name) : LocalIFormFactory(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<TESObjectARMA, 105, 57, 1>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_TESObjectARMA_105_57_1_ctor

// @f4 0x140330220
namespace ns_ConcreteObjectFormFactory_TESObjectARMA_105_57_1_dtor {
// The destructor of ConcreteFormFactory<TESObjectARMA, 105>: clears the factory slot of form type 105 (0x69), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESObjectARMA;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_TESObjectARMA_105_57_1_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_TESObjectARMA_105_57_1_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESObjectARMA, 105>::ConcreteObjectFormFactory_TESObjectARMA_105_57_1_dtor();
}   // namespace ns_ConcreteObjectFormFactory_TESObjectARMA_105_57_1_dtor

// @f4 0x1403304f0  bscore/BSTScatterTable.h:209

// Three dwords copied into the object.
struct Values
{
    unsigned int value00; // +0x00
    unsigned int value04; // +0x04
    unsigned int value08; // +0x08
};

// Record initialized in place. The destination fields are volatile so the
// stores keep their source order, as in the original.
struct Object
{
    BSFixedString name;            // +0x00
    volatile unsigned int field08; // +0x08
    volatile unsigned int field0C; // +0x0c
    volatile unsigned int field10; // +0x10
    void* volatile field18;        // +0x18
};

void BSTScatterTableKernel_ConstructEntry_NiPoint3(Object* self, void* p,
                   const BSFixedString& name,
                   const Values* values)
{
    if (!self)
        return;

    new (&self->name) BSFixedString(name);

    self->field08 = values->value00;
    self->field0C = values->value04;
    self->field10 = values->value08;
    self->field18 = p;
}

// @f4 0x1429c4f50  shared/tesforms/objects/TESObjectARMA.cpp:40
namespace ns_init_bCalculateArmorMeshAndTextureFileCounts {
// src: PC_PDB_2019 0x1429c4f50: bCalculateArmorMeshAndTextureFileCounts. One definition, two functions: its dynamic initializer 0x1429c4f50 and its atexit
// destructor 0x142b649d0.
SettingT<INISettingCollection> bCalculateArmorMeshAndTextureFileCounts("bCalculateArmorMeshAndTextureFileCounts:General", true);
}   // namespace ns_init_bCalculateArmorMeshAndTextureFileCounts

// @f4 0x1429c4fb0  shared/tesforms/objects/TESObjectARMA.cpp:96
namespace ns_init_bUseLooseScalingFiles {
// src: PC_PDB_2019 0x1429c4fb0: bUseLooseScalingFiles. One definition, two functions: its dynamic initializer 0x1429c4fb0 and its atexit
// destructor 0x142b64a10.
SettingT<INISettingCollection> bUseLooseScalingFiles("bUseLooseScalingFiles:General", false);
}   // namespace ns_init_bUseLooseScalingFiles

// @f4 0x142b649d0
namespace ns_atexit_bCalculateArmorMeshAndTextureFileCounts {
// src: PC_PDB_2019 0x1429c4f50: bCalculateArmorMeshAndTextureFileCounts. One definition, two functions: its dynamic initializer 0x1429c4f50 and its atexit
// destructor 0x142b649d0.
SettingT<INISettingCollection> bCalculateArmorMeshAndTextureFileCounts("bCalculateArmorMeshAndTextureFileCounts:General", true);
}   // namespace ns_atexit_bCalculateArmorMeshAndTextureFileCounts

// @f4 0x142b64a10
// src: PC_PDB_2019 0x1429c4fb0: bUseLooseScalingFiles. One definition, two functions: its dynamic initializer 0x1429c4fb0 and its atexit
// destructor 0x142b64a10.
SettingT<INISettingCollection> bUseLooseScalingFiles("bUseLooseScalingFiles:General", false);

// @f4 0x142b64a50
namespace ns_atexit_sArmorAddOnFactory {
// Destroys the global ConcreteFormFactory<TESObjectARMA, 105>: clears the factory slot of form type 105 (0x69), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESObjectARMA;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESObjectARMA (form type 105).
extern ConcreteFormFactory<TESObjectARMA, 105> sArmorAddOnFactory;

// Destroys the global factory at shutdown.
void atexit_sArmorAddOnFactory()
{
    sArmorAddOnFactory.ConcreteFormFactory<TESObjectARMA, 105>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sArmorAddOnFactory
