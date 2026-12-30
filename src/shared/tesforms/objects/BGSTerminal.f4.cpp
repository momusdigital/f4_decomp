// Functions of shared/tesforms/objects/BGSTerminal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "ActorValueOwner.h"
#include "BaseFormComponent.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include "BSTArray.h"
#include "Setting.h"
#include "shared/FormFactoryBase.h"
#include "TESForm.h"
#include "shared/BGSOpenCloseForm.h"
#include "IKeywordFormBase.h"
#include "CHUNK_ID.h"
#include "types/TESTexture.h"
#include "types/TESConditionItem.h"
#include "types/BGSKeyword.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/BGSEquipType.h"
#include "types/BGSAttackDataForm.h"
#include "types/BGSForcedLocRefType.h"
#include "types/FORM.h"
#include "types/BGSMaterialSwap.h"
#include "types/DestructibleObjectData.h"
#include "types/TBO_InstanceData.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/BGSMessageIcon.h"
#include "types/BGSSkinForm.h"
#include "types/BGSPerkRankArray.h"
#include "types/BGSNativeTerminalForm.h"

// @f4 0x140306f60  shared/tesforms/objects/BGSTerminal.cpp:641
namespace ns_BGSTerminal_MenuItem_ctor_2 {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void* Allocate(unsigned __int64 stSize, unsigned int uiAlignment, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

class BSFixedStringCS
{
public:
    BSFixedStringCS(const BSFixedStringCS& arString);

    void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    void operator delete(void* pMemory);

    const char* pString;
};

class BGSLocalizedString : public BSFixedStringCS
{
public:
    BGSLocalizedString(const BGSLocalizedString& arString) : BSFixedStringCS(arString) {}
};

class BGSTerminal;

class TESCondition
{
public:
    TESCondition();
    void Copy(const TESCondition* apSource, TESForm* apOwner);

    TESConditionItem* pHead;
};

class BGSTerminal
{
public:
    class MenuItem
    {
    public:
        enum
        {
            SUBMENU = 4,
            DISPLAY_TEXT = 8,
            DISPLAY_IMAGE = 16,
            FORM = 32,
            RESULT_MASK = SUBMENU | DISPLAY_TEXT | DISPLAY_IMAGE | FORM
        };

        union USelectionResult
        {
            BGSTerminal* pSubmenu;
            BGSLocalizedString* pDisplayText;
            TESTexture* pDisplayImage;
            TESForm* pForm;
        };

        MenuItem(const MenuItem& arSourceItem);

        void ClearExistingResult();
        void SetDisplayResult(const TESTexture* apTexture);

        void SetSubmenu(BGSTerminal* apSubmenu)
        {
            ClearExistingResult();
            ucFlags = (unsigned char)((ucFlags & ~RESULT_MASK) | SUBMENU);
            unSelectionResult.pSubmenu = apSubmenu;
        }

        void SetForm(TESForm* apForm)
        {
            ClearExistingResult();
            ucFlags = (unsigned char)((ucFlags & ~RESULT_MASK) | FORM);
            unSelectionResult.pForm = apForm;
        }

        BGSLocalizedString ItemText;
        BGSLocalizedString ResponseText;
        USelectionResult unSelectionResult;
        TESCondition Conditions;
        unsigned short usID;
        unsigned char ucFlags;
    };
};

// src: PC_PDB_2019 0x140306f60
BGSTerminal::MenuItem::MenuItem(const MenuItem& arSourceItem) :
    ItemText(arSourceItem.ItemText),
    ResponseText(arSourceItem.ResponseText),
    usID(arSourceItem.usID),
    ucFlags(0)
{
    Conditions.Copy(&arSourceItem.Conditions, 0);

    if (arSourceItem.ucFlags & SUBMENU)
    {
        SetSubmenu(arSourceItem.unSelectionResult.pSubmenu);
    }
    else if (arSourceItem.ucFlags & DISPLAY_TEXT)
    {
        if (arSourceItem.unSelectionResult.pDisplayText)
            unSelectionResult.pDisplayText = new BGSLocalizedString(*arSourceItem.unSelectionResult.pDisplayText);
        else
            unSelectionResult.pDisplayText = 0;
    }
    else if (arSourceItem.ucFlags & DISPLAY_IMAGE)
    {
        SetDisplayResult(arSourceItem.unSelectionResult.pDisplayImage);
    }
    else if (arSourceItem.ucFlags & FORM)
    {
        SetForm(arSourceItem.unSelectionResult.pForm);
    }

    ucFlags = arSourceItem.ucFlags;
}
}   // namespace ns_BGSTerminal_MenuItem_ctor_2

// @f4 0x1403071f0  shared/tesforms/objects/BGSTerminal.cpp:743
namespace ns_BGSTerminal_MenuItem_SetDisplayResult_TESTexture {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);
    const char* QString() const;

    const char* data;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();

struct ScopedMemoryContext_1403071f0
{
    explicit ScopedMemoryContext_1403071f0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_1403071f0() throw() { etMemContextS = saved; }

    uint32_t saved;
};


class TESTexture : public BaseFormComponent
{
public:
    TESTexture() throw();
    BSFixedString TextureName;
};

class BGSTerminal
{
public:
    class MenuItem
    {
    public:
        void ClearExistingResult() throw();
        void SetDisplayResult(const TESTexture* apTexture);

        char ItemText[8];
        char ResponseText[8];
        TESTexture* pDisplayTexture;    // 0x10 (USelectionResult)
        char Conditions[8];
        unsigned short usID;
        unsigned char ucFlags;
    };
};

// src: PC_PDB_2019 0x1403071f0
void BGSTerminal::MenuItem::SetDisplayResult(const TESTexture* apTexture)
{
    ClearExistingResult();
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false);
    pDisplayTexture = memory ? new (memory) TESTexture : 0;
    if (apTexture)
    {
        const char* text = apTexture->TextureName.QString();
        TESTexture* pTexture = pDisplayTexture;
        ScopedMemoryContext_1403071f0 scope(0x62);
        pTexture->TextureName = text;
    }
    ucFlags |= 0x10;
    ucFlags &= 0xd3;
}
}   // namespace ns_BGSTerminal_MenuItem_SetDisplayResult_TESTexture

// @f4 0x140307480  shared/tesforms/objects/BGSTerminal.cpp:90
namespace ns_BGSTerminal_dtor {
// Reference: FNV tesobjectclot.cpp and local task-0981 component adapters. src: this target RTTI/vtables identify TESActorBase and each component.
// Inline constructor adapters invoke the separately verified original component constructors; novtable avoids duplicating their vptr initialization.
template<class T>struct BSScrapArray;
struct __declspec(novtable) TESFurniture:BaseFormComponent {virtual ~TESFurniture();unsigned __int64 field8,field10;unsigned short field18;unsigned char formType,field1b;unsigned int field1c;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 field30;
unsigned __int64 ObjectTemplate_ItemA_pBuffer;
unsigned __int64 field40;
unsigned __int64 field48;
unsigned __int64 field50;
unsigned __int64 PreviewTransform_pTransform;
unsigned __int64 SoundTagComponent;
};
struct __declspec(novtable) TESIcon:BaseFormComponent {virtual ~TESIcon();
unsigned __int64 TextureName_pData;
void TESIcon_ctor();TESIcon(){TESIcon_ctor();}};
struct __declspec(novtable) TESWeightForm:BaseFormComponent {virtual ~TESWeightForm();
unsigned __int64 field8;
void TESWeightForm_ctor();TESWeightForm(){TESWeightForm_ctor();}};
struct __declspec(novtable) TESValueForm:BaseFormComponent {virtual ~TESValueForm();
unsigned __int64 field8;
void TESValueForm_ctor();TESValueForm(){TESValueForm_ctor();}};
struct BGSPropertySheet:BaseFormComponent {virtual ~BGSPropertySheet();void* field8;BGSPropertySheet():field8(0){}};
// BGSKeywordForm is a vptr-prefix view, not a complete class-size declaration.
// KeywordComponent holds the complete verified 0x20-byte layout and invokes its original constructor.
struct __declspec(novtable) BGSKeywordForm {virtual ~BGSKeywordForm();};
struct __declspec(novtable) KeywordComponent:BGSKeywordForm,IKeywordFormBase {void* keywords;unsigned int numKeywords,field1c;void BGSKeywordForm_ctor();KeywordComponent(){BGSKeywordForm_ctor();}};
struct LocalizedString {void* value;void BGSLocalizedString_ctor();void BGSLocalizedString_SetString(unsigned int);LocalizedString(){BGSLocalizedString_ctor();}};
struct TESFullName:BaseFormComponent {virtual ~TESFullName();LocalizedString name;TESFullName(){}};
struct __declspec(novtable) TESActorBaseData:BaseFormComponent {virtual ~TESActorBaseData();
unsigned __int64 field8;
unsigned __int64 field10;
unsigned __int64 field18;
unsigned __int64 pDeathItem;
unsigned __int64 pVoiceType;
unsigned __int64 pBaseTemplateForm;
unsigned __int64 ppTemplateFormA;
unsigned __int64 pLegendChance;
unsigned __int64 pLegendTemplate;
unsigned __int64 FactionsA_pBuffer;
unsigned __int64 field58;
unsigned __int64 field60;
void TESActorBaseData_ctor();TESActorBaseData(){TESActorBaseData_ctor();}};
struct __declspec(novtable) TESContainer:BaseFormComponent {virtual ~TESContainer();
unsigned __int64 pContainerObjectsA;
unsigned __int64 field10;
void TESContainer_ctor();TESContainer(){TESContainer_ctor();}};
struct __declspec(novtable) TESSpellList:BaseFormComponent {virtual ~TESSpellList();
unsigned __int64 pSpellData;
void TESSpellList_ctor();TESSpellList(){TESSpellList_ctor();}};
struct __declspec(novtable) TESAIForm:BaseFormComponent {virtual ~TESAIForm();
unsigned __int64 field8;
unsigned __int64 field10;
unsigned __int64 AIPackList_listPackages_m_item;
unsigned __int64 AIPackList_listPackages_m_pkNext;
void TESAIForm_ctor();TESAIForm(){TESAIForm_ctor();}};
// TESFurniture above is a primary-prefix view; this adapter stores the complete 0x1a0-byte layout.
// Own target RTTI confirms TESFurniture as direct base. Address suffix binds its verified external destructor.
struct TESFurniture_dtor_:TESFurniture,TESFullName,BGSModelMaterialSwap,BGSDestructibleObjectForm,BGSOpenCloseForm,KeywordComponent,BGSPropertySheet,BGSForcedLocRefType,BGSNativeTerminalForm {
unsigned __int64 field120;
unsigned __int64 field128;
unsigned __int64 field130;
unsigned __int64 field138;
unsigned __int64 field140;
unsigned __int64 field148;
unsigned __int64 field150;
unsigned __int64 field158;
unsigned __int64 field160;
unsigned __int64 field168;
unsigned __int64 field170;
unsigned __int64 field178;
unsigned __int64 field180;
unsigned __int64 field188;
unsigned __int64 field190;
unsigned __int64 field198;
virtual ~TESFurniture_dtor_();};
struct Member_BSTArray_BGSTerminal_BodyTextItem_BSTArrayHeapAllocator_dtor {void* field0;void* field8;void* field10;~Member_BSTArray_BGSTerminal_BodyTextItem_BSTArrayHeapAllocator_dtor();};
struct Member_BSTArray_BGSTerminal_MenuItem_BSTArrayHeapAllocator_dtor {void* field0;void* field8;void* field10;~Member_BSTArray_BGSTerminal_MenuItem_BSTArrayHeapAllocator_dtor();};
struct String_BSFixedStringCS_dtor {void* value;~String_BSFixedStringCS_dtor();};
struct BGSTerminal:TESFurniture_dtor_ {Member_BSTArray_BGSTerminal_BodyTextItem_BSTArrayHeapAllocator_dtor field1a0;Member_BSTArray_BGSTerminal_MenuItem_BSTArrayHeapAllocator_dtor field1b8;String_BSFixedStringCS_dtor field1d0,field1d8;void BGSTerminal_ClearData();virtual ~BGSTerminal();};
BGSTerminal::~BGSTerminal(){BGSTerminal_ClearData();}
}   // namespace ns_BGSTerminal_dtor

// @f4 0x140307650  shared/tesforms/objects/BGSTerminal.cpp:212
namespace ns_BGSTerminal_Load {

class TESFile {
public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    void TESRewindChunk();
    bool GetChunkData(void*, unsigned int);

    char fileState[0x29c];
    FORM m_currentform;
    CHUNK_ID m_currentchunkID;
    unsigned int m_actualChunkSize;
};

namespace BGSMod {
namespace Template {
class Items {
public:
    void Load(TESFile*);
};
}
}

class TESForm {
public:
    virtual void Slot00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot05();
    virtual void Slot06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile*);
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
    virtual void LoadObjectBound(TESFile*);
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(TESFile*);
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Slot32();
    virtual void Slot33();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual bool SetFormEditorID(const char*);
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual BGSMod::Template::Items* GetObjectTemplate();

    void LoadForm(TESFile*);
    void SetInitialized(bool);
    void LoadVMData(TESFile*) const;
    void LoadSoundTagComponent(TESFile*);
};

class TESBoundAnimObject : public TESForm {
    char boundObjectData[0x60];
};

class TESFullName {
public:
    static void LoadFullNameChunk(TESFullName*, TESFile*);
    void* componentVtable;
    void* fullName;
};

class TESModel {
public:
    static void LoadModelChunk(TESModel*, TESFile*);
    char modelData[0x30];
};

class BGSModelMaterialSwap : public TESModel {
public:
    BGSMaterialSwap* pSwapForm;
    float fColorRemappingIndex;
    unsigned int modelFlags;
};

class BGSDestructibleObjectForm {
public:
    static void LoadChunk(BGSDestructibleObjectForm*, TESFile*);
    void* componentVtable;
    DestructibleObjectData* destructibleData;
};

class TESFurniture : public TESBoundAnimObject, public TESFullName,
                     public BGSModelMaterialSwap, public BGSDestructibleObjectForm {
public:
    void LoadFurnitureData(TESFile*);
    char furnitureData[0xd8];
};

class BGSLocalizedString {
public:
    void LoadChunk(TESFile&);
    void* text;
};

class TESCondition {
public:
    void Load(TESFile*);
    TESConditionItem* head;
};

class TESTexture {
public:
    TESTexture();
    virtual ~TESTexture();
    static void LoadTextureChunk(TESTexture*, TESFile*);
    void* fileName;
};


bool BSTArrayBase_SetAllocSize(BSTArrayBase*, const BSTArrayBase::IAllocatorFunctor&, unsigned int,
                   unsigned int, unsigned int);

// Vtables of IAllocatorFunctor and its heap-allocator implementation. src: PDB 1.10.155
extern const unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];
extern const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

// Heap allocator callback layout, including the base vtable restored at destruction.
struct HeapAllocatorCallback {
    const unsigned char* vftable;
    BSTArrayHeapAllocator* allocator;

    explicit HeapAllocatorCallback(BSTArrayHeapAllocator* allocator)
        : vftable(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable), allocator(allocator) {}
    ~HeapAllocatorCallback() { vftable = BSTArrayBase_IAllocatorFunctor_vftable; }
};

template <class Item, class Allocator>
class BSTArray {
public:
    unsigned int Add();

    Item& operator[](unsigned int index) {
        return static_cast<Item*>(allocator.data)[index];
    }

    bool empty() const { return base.size == 0; }
    Item& back() { return (*this)[base.size - 1]; }

    void SetAllocSize(unsigned int count) {
        HeapAllocatorCallback functor(&allocator);
        BSTArrayBase_SetAllocSize(&base, reinterpret_cast<const BSTArrayBase::IAllocatorFunctor&>(functor),
                      allocator.capacity, count, sizeof(Item));
    }

    Allocator allocator;
    BSTArrayBase base;
};

class BGSTerminal : public TESFurniture {
public:
    bool BGSTerminal_Load(TESFile*);

    class BodyTextItem {
    public:
        BGSLocalizedString ItemText;
        TESCondition Conditions;
    };

    class MenuItem {
    public:
        enum Flag {
            TMIFLAG_NONE = -1,
            TMIFLAG_SUBMENU = 2,
            TMIFLAG_TEXT,
            TMIFLAG_IMAGE,
            TMIFLAG_HOLOTAPE
        };

        void SetDisplayResult(BGSTerminal*);
        void SetDisplayResult(const TESTexture*);

        Flag GetResultType() const {
            if (ucFlags & (1 << TMIFLAG_SUBMENU))
                return TMIFLAG_SUBMENU;
            if (ucFlags & (1 << TMIFLAG_TEXT))
                return TMIFLAG_TEXT;
            if (ucFlags & (1 << TMIFLAG_IMAGE))
                return TMIFLAG_IMAGE;
            return ucFlags & (1 << TMIFLAG_HOLOTAPE) ? TMIFLAG_HOLOTAPE : TMIFLAG_NONE;
        }

        BGSLocalizedString ItemText;
        BGSLocalizedString ResponseText;
        void* unSelectionResult;
        TESCondition Conditions;
        uint16_t usID;
        uint8_t ucFlags;

    private:
        friend class BGSTerminal;
        void LoadDisplayResultString(TESFile&);
    };

    BSTArray<BodyTextItem, BSTArrayHeapAllocator> BodyTextItemA;
    BSTArray<MenuItem, BSTArrayHeapAllocator> MenuItemA;
    BGSLocalizedString HeaderTextOverride;
    BGSLocalizedString WelcomeText;
};

extern "C" __declspec(thread) int etMemContextS;

struct LoadTagScope {
    int previous;
    explicit LoadTagScope(int tag) : previous(etMemContextS) { etMemContextS = tag; }
    ~LoadTagScope() { etMemContextS = previous; }
};

// BGSTerminal::Load. src: PC_PDB_2019 0x140307650
bool BGSTerminal::BGSTerminal_Load(TESFile* apFile)
{
    float fval;
    struct __declspec(align(8)) ChunkValue {
        unsigned int value;
    } chunkValue;
    bool loadingMenuItem = false;
    LoadForm(apFile);
    SetInitialized(false);

    if (apFile->m_currentform.sFormVersion < 111) {
        unsigned int bodyCount = 0;
        unsigned int menuCount = 0;
        for (int chunk = apFile->GetTESChunk(); chunk; chunk = apFile->GetTESChunk()) {
            if (chunk == 'TXTB')
                ++bodyCount;
            else if (chunk == 'TXTI')
                ++menuCount;
            if (!apFile->NextChunk())
                break;
        }
        apFile->TESRewindChunk();
        BodyTextItemA.SetAllocSize(bodyCount);
        MenuItemA.SetAllocSize(menuCount);
    }

    for (int chunk = apFile->GetTESChunk(); chunk; chunk = apFile->GetTESChunk()) {
        switch (chunk) {
        case 'ADTC':
            if (loadingMenuItem) {
                if (!MenuItemA.empty())
                    MenuItemA.back().Conditions.Load(apFile);
            } else if (!BodyTextItemA.empty()) {
                BodyTextItemA.back().Conditions.Load(apFile);
            }
            break;
        case '0MAN':
            HeaderTextOverride.LoadChunk(*apFile);
            break;
        case 'DIDE': {
            LoadTagScope loadTag(0x62);
            MemoryManager::AutoScrapBuffer buffer(apFile->m_actualChunkSize, 8);
            char* editorID = static_cast<char*>(buffer.pPtr);
            apFile->GetChunkData(editorID, apFile->m_actualChunkSize);
            SetFormEditorID(editorID);
            break;
        }
        case 'DAMV':
            LoadVMData(apFile);
            break;
        case 'DITI':
            if (!MenuItemA.empty())
                apFile->GetChunkData(&MenuItemA.back().usID, sizeof(uint16_t));
            break;
        case 'DNBO':
            LoadObjectBound(apFile);
            break;
        case 'ETBO':
        case 'TLBO':
        case 'LMBO':
            if (BGSMod::Template::Items* objectTemplate = GetObjectTemplate())
                objectTemplate->Load(apFile);
            break;
        case 'LLUF':
            TESFullName::LoadFullNameChunk(this, apFile);
            break;
        case 'MANA':
            if (!MenuItemA.empty()) {
                apFile->GetChunkData(&MenuItemA.back().ucFlags, sizeof(uint8_t));
                if (MenuItemA.back().GetResultType() == MenuItem::TMIFLAG_NONE)
                    MenuItemA.back().ucFlags |= 1 << MenuItem::TMIFLAG_SUBMENU;
            }
            break;
        case 'MANU':
            if (!MenuItemA.empty())
                MenuItemA.back().LoadDisplayResultString(*apFile);
            break;
        case 'MANT':
            if (!MenuItemA.empty()) {
                chunkValue.value = 0;
                apFile->GetChunkData(&chunkValue.value, sizeof(chunkValue.value));
                MenuItemA.back().SetDisplayResult(
                    reinterpret_cast<BGSTerminal*>(static_cast<uintptr_t>(chunkValue.value)));
            }
            break;
        case 'MANR':
            if (!MenuItemA.empty())
                MenuItemA.back().ResponseText.LoadChunk(*apFile);
            break;
        case 'MANV':
            if (!MenuItemA.empty()) {
                TESTexture displayImage;
                TESTexture::LoadTextureChunk(&displayImage, apFile);
                MenuItemA.back().SetDisplayResult(&displayImage);
            }
            break;
        case 'PCTS':
            LoadSoundTagComponent(apFile);
            break;
        case 'NRTP':
            LoadPreviewTransform(apFile);
            break;
        case 'CSED':
        case 'MANW':
            WelcomeText.LoadChunk(*apFile);
            break;
        case 'SDOM':
            chunkValue.value = 0;
            apFile->GetChunkData(&chunkValue.value, sizeof(chunkValue.value));
            static_cast<BGSModelMaterialSwap*>(this)->pSwapForm =
                reinterpret_cast<BGSMaterialSwap*>(static_cast<uintptr_t>(chunkValue.value));
            break;
        case 'CDOM': {
            fval = 0.0f;
            apFile->GetChunkData(&fval, sizeof(fval));
            static_cast<BGSModelMaterialSwap*>(this)->fColorRemappingIndex = fval;
            break;
        }
        case 'CMAD':
        case 'DTSD':
        case 'TSED':
            BGSDestructibleObjectForm::LoadChunk(this, apFile);
            break;
        case 'DDOM':
        case 'DSOM':
        case 'LDOM':
        case 'TDOM':
            TESModel::LoadModelChunk(this, apFile);
            break;
        case 'TXTB':
            loadingMenuItem = false;
            BodyTextItemA.Add();
            BodyTextItemA.back().ItemText.LoadChunk(*apFile);
            break;
        case 'ZISI':
            chunkValue.value = 0;
            apFile->GetChunkData(&chunkValue.value, sizeof(chunkValue.value));
            MenuItemA.SetAllocSize(chunkValue.value);
            break;
        case 'ZISB':
            chunkValue.value = 0;
            apFile->GetChunkData(&chunkValue.value, sizeof(chunkValue.value));
            BodyTextItemA.SetAllocSize(chunkValue.value);
            break;
        case 'TXTI':
            loadingMenuItem = true;
            MenuItemA.Add();
            MenuItemA.back().ItemText.LoadChunk(*apFile);
            break;
        default:
            LoadFurnitureData(apFile);
            break;
        }

        if (!apFile->NextChunk())
            break;
    }
    return true;
}
}   // namespace ns_BGSTerminal_Load

// @f4 0x140308e00  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_BGSTerminal_55_116_3_ctor {
// The constructor of ConcreteObjectFormFactory<BGSTerminal, 55, 116, 3>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 55 (0x37); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSTerminal;  // src: RTTI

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

template ConcreteObjectFormFactory<BGSTerminal, 55, 116, 3>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_BGSTerminal_55_116_3_ctor

// @f4 0x140308fc0
namespace ns_ConcreteObjectFormFactory_BGSTerminal_55_116_3_dtor {
// The destructor of ConcreteFormFactory<BGSTerminal, 55>: clears the factory slot of form type 55 (0x37), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSTerminal;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSTerminal_55_116_3_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSTerminal_55_116_3_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSTerminal, 55>::ConcreteObjectFormFactory_BGSTerminal_55_116_3_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSTerminal_55_116_3_dtor

// @f4 0x1429c2c40  shared/tesforms/objects/BGSTerminal.cpp:47
namespace ns_init_fHackLevelMult {
// src: PC_PDB_2019 0x1429c2c40: fHackLevelMult. One definition, two functions: its dynamic initializer 0x1429c2c40 and its atexit
// destructor 0x142b638a0.
SettingT<GameSettingCollection> fHackLevelMult("fHackLevelMult", 0.25f);
}   // namespace ns_init_fHackLevelMult

// @f4 0x1429c2d30  shared/tesforms/objects/BGSTerminal.cpp:51
namespace ns_init_sHackIneligible {
// src: PC_PDB_2019 0x1429c2d30: sHackIneligible. One definition, two functions: its dynamic initializer 0x1429c2d30 and its atexit
// destructor 0x142b638e0.
SettingT<GameSettingCollection> sHackIneligible("sHackIneligible", "A %s skill of %d is required to hack this terminal.");
}   // namespace ns_init_sHackIneligible

// @f4 0x1429c2d90  shared/tesforms/objects/BGSTerminal.cpp:52
namespace ns_init_sTerminalActivateText {
// src: PC_PDB_2019 0x1429c2d90: sTerminalActivateText. One definition, two functions: its dynamic initializer 0x1429c2d90 and its atexit
// destructor 0x142b63920.
SettingT<GameSettingCollection> sTerminalActivateText("sTerminalActivateText", "$Use");
}   // namespace ns_init_sTerminalActivateText

// @f4 0x1429c2df0  shared/tesforms/objects/BGSTerminal.cpp:50
namespace ns_init_sTerminalHeader {
// src: PC_PDB_2019 0x1429c2df0: sTerminalHeader. One definition, two functions: its dynamic initializer 0x1429c2df0 and its atexit
// destructor 0x142b63960.
SettingT<GameSettingCollection> sTerminalHeader("sTerminalHeader", "Welcome to ROBCO Industries");
}   // namespace ns_init_sTerminalHeader

// @f4 0x142b638a0
namespace ns_atexit_fHackLevelMult {
// src: PC_PDB_2019 0x1429c2c40: fHackLevelMult. One definition, two functions: its dynamic initializer 0x1429c2c40 and its atexit
// destructor 0x142b638a0.
SettingT<GameSettingCollection> fHackLevelMult("fHackLevelMult", 0.25f);
}   // namespace ns_atexit_fHackLevelMult

// @f4 0x142b638e0
namespace ns_atexit_sHackIneligible {
// src: PC_PDB_2019 0x1429c2d30: sHackIneligible. One definition, two functions: its dynamic initializer 0x1429c2d30 and its atexit
// destructor 0x142b638e0.
SettingT<GameSettingCollection> sHackIneligible("sHackIneligible", "A %s skill of %d is required to hack this terminal.");
}   // namespace ns_atexit_sHackIneligible

// @f4 0x142b63920
namespace ns_atexit_sTerminalActivateText {
// src: PC_PDB_2019 0x1429c2d90: sTerminalActivateText. One definition, two functions: its dynamic initializer 0x1429c2d90 and its atexit
// destructor 0x142b63920.
SettingT<GameSettingCollection> sTerminalActivateText("sTerminalActivateText", "$Use");
}   // namespace ns_atexit_sTerminalActivateText

// @f4 0x142b63960
// src: PC_PDB_2019 0x1429c2df0: sTerminalHeader. One definition, two functions: its dynamic initializer 0x1429c2df0 and its atexit
// destructor 0x142b63960.
SettingT<GameSettingCollection> sTerminalHeader("sTerminalHeader", "Welcome to ROBCO Industries");

// @f4 0x142b639a0
namespace ns_atexit_sTreeFactory_BGSTerminal {
// Destroys the global ConcreteFormFactory<BGSTerminal, 55>: clears the factory slot of form type 55 (0x37), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSTerminal;  // src: RTTI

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

// The global factory for BGSTerminal (form type 55).
extern ConcreteFormFactory<BGSTerminal, 55> sTreeFactory_BGSTerminal;

// Destroys the global factory at shutdown.
void atexit_sTreeFactory_BGSTerminal()
{
    sTreeFactory_BGSTerminal.ConcreteFormFactory<BGSTerminal, 55>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sTreeFactory_BGSTerminal
