// Functions of shared/tesforms/gameplay/BGSMessage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <stddef.h>
#include "BSSimpleList.h"
#include "TESForm.h"
#include <new>
#include <Windows.h>
#include <windows.h>
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/FixedString.h"
#include "shared/IFormFactory.h"
#include "shared/ListNode.h"
#include "shared/ValueChainNode.h"
#include "shared/TargetStruct.h"
#include "types/BGSMenuIcon.h"
#include "types/TESFullName.h"
#include "types/TESDescription.h"
#include "enums/BSContainer.h"
#include "enums/OBJECT_TYPE.h"

// @f4 0x1404b4d30  bsmain/Setting.h:704
namespace ns_BGSMessage_lambda_b4f61d57_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSMessage_lambda_b4f61d57_ctor(PairB220* self, void* _Bres, void* _This)
{
    self->first = _Bres;
    self->second = _This;
    return self;
}
}   // namespace ns_BGSMessage_lambda_b4f61d57_ctor

// @f4 0x1404b4d50  bsmain/Setting.h:704
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int BGSMessage_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}

// @f4 0x1404b4db0  bsmain/Setting.h:728
// BGSMessage_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item;

class Checker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item* a_item);  // 20
};

struct Callback {
    bool*              result;   // 00
    Checker* checker;  // 08

    uint32_t BGSMessage_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::BGSMessage_lambda_8070c6ed_operator_call(void* a_key, Item* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}

// @f4 0x1404b4df0  shared/tesforms/gameplay/BGSMessage.cpp:55
namespace ns_BGSMessage_ctor {
// src: PC_PDB_2019 0x1404b4df0
extern "C" void TESForm_ctor(void* self);
extern "C" void BGSLocalizedString_ctor(void* self);
extern "C" void TESDescription_ctor(void* self);
extern "C" void BSFixedStringCS_ctor(void* self);
extern uint8_t TESFullName_vftable[];
extern uint8_t BGSMessage_vftable_TESForm[];
extern uint8_t BGSMessage_vftable_TESFullName[];
extern uint8_t BGSMessage_vftable_TESDescription[];
struct Msg {
    void* vtable;
    char pad[0x18]; void* p1;
    char pad2[0x24]; void* p2;
    char pad3[0x10]; void* p3;
    char pad4[0xc]; unsigned char b1;
    char pad5[1]; unsigned int flags;
    unsigned int displayTime;
    Msg();
};
Msg::Msg() {
    uint64_t* tail58 = (uint64_t*)((char*)this + 0x58);
    TESForm_ctor(this);
    *(void**)((char*)this + 0x20) = TESFullName_vftable;
    BGSLocalizedString_ctor((char*)this + 0x28);
    TESDescription_ctor((char*)this + 0x30);
    *(void**)this = BGSMessage_vftable_TESForm;
    *(void**)((char*)this + 0x20) = BGSMessage_vftable_TESFullName;
    *(void**)((char*)this + 0x30) = BGSMessage_vftable_TESDescription;
    *tail58 = 0;
    *(uint64_t*)((char*)this + 0x60) = 0;
    BSFixedStringCS_ctor((char*)this + 0x68);
    BGSLocalizedString_ctor((char*)this + 0x70);
    *(uint64_t*)((char*)this + 0x48) = 0;
    *(unsigned int*)((char*)this + 0x78) = 0;
    *(uint64_t*)((char*)this + 0x50) = 0;
    *(unsigned char*)((char*)this + 0x1a) = 0x6c;
    *(unsigned int*)((char*)this + 0x7c) = 2;
}
}   // namespace ns_BGSMessage_ctor

// @f4 0x1404b4e90  shared/tesforms/gameplay/BGSMessage.cpp:61
namespace ns_BGSMessage_dtor {
// BGSMessage (src: RTTI)
struct BGSMessage {
    const void* const* vtable;
    char unknown08[0x18];
    const void* const* vtableTESFullName;
    char member28[8];
    const void* const* vtableTESDescription;
    char unknown38[0x20];
    char member58[8];
    char unknown60[0x08];
    char member68[8];
    char member70[8];
};

// src: RTTI vtable ??_7BaseFormComponent@@6B@
extern const void* const BaseFormComponent_vftable[];
// src: RTTI vtable ??_7BGSMessage@@6B@
extern const void* const BGSMessage_vftable_TESForm[];
// src: RTTI vtable ??_7BGSMessage@@6BTESFullName@@@
extern const void* const BGSMessage_vftable_TESFullName[];
// src: RTTI vtable ??_7BGSMessage@@6BTESDescription@@@
extern const void* const BGSMessage_vftable_TESDescription[];
void TESForm_dtor(void* object);
void BGSMessage_ClearData(void* object);
void BSSimpleList_MESSAGEBOX_BUTTON_dtor(void* object);
void BSFixedStringCS_dtor(void* object);

// src: RTTI (destructor of BGSMessage; the scalar deleting destructor in vtable slot 0 calls it)
void BGSMessage_Destructor(BGSMessage* object)
{
    object->vtable = BGSMessage_vftable_TESForm;
    object->vtableTESFullName = BGSMessage_vftable_TESFullName;
    object->vtableTESDescription = BGSMessage_vftable_TESDescription;
    BGSMessage_ClearData(object);
    BSFixedStringCS_dtor(object->member70);
    BSFixedStringCS_dtor(object->member68);
    BSSimpleList_MESSAGEBOX_BUTTON_dtor(object->member58);
    object->vtableTESDescription = BaseFormComponent_vftable;
    BSFixedStringCS_dtor(object->member28);
    object->vtableTESFullName = BaseFormComponent_vftable;
    TESForm_dtor(object);
}
}   // namespace ns_BGSMessage_dtor

// @f4 0x1404b4f10  shared/tesforms/gameplay/BGSMessage.cpp:127
namespace ns_BGSMessage_Load {
// src: RTTI (BGSMessage). Loads a message record from the plugin file:
// reads every chunk, including the list of buttons with their conditions.

struct TESFile
{
    uint64_t unk000[86];
    uint16_t version;            // +0x2b0
    uint16_t m_currentform_sVCVersion;
    uint32_t m_currentchunkID;
    uint32_t chunkSize;          // +0x2b8
};

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave
{
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct ScrapBuffer
{
    char* data;
};

class TESForm
{
public:
    virtual void V00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void V05(); virtual void V06(); virtual void InitializeData(); virtual void ClearData(); virtual void Load();
    virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange();
    virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable();
    virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle();
    virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadBounds(TESFile* file); virtual void SavePreviewTransform();
    virtual void LoadPattern(TESFile* file); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater();
    virtual void V50(); virtual void V51(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy();
    virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual const char* GetFormEditorID(); virtual bool SetFormEditorID(const char* id);
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate();
    virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void* GetObjectTemplate();

    uint64_t unk08[3];
};



struct MESSAGEBOX_BUTTON
{
    uint64_t Text;               // +0x00
    uint64_t Conditions;         // +0x08
};

class BGSMessage : public TESForm, public TESFullName, public TESDescription
{
public:
    bool Load(TESFile* file);

    uint64_t icon;               // +0x48  INAM
    uint64_t quest;              // +0x50  QNAM
    uint64_t unk58[2];
    uint64_t shortName;          // +0x68  SNAM
    uint64_t swfFile;            // +0x70  NNAM
    uint32_t flags;              // +0x78  DNAM
    uint32_t displayTime;        // +0x7c  TNAM
};

void    TESForm_LoadForm(BGSMessage* form, TESFile* file);
void    TESForm_SetInitialized(BGSMessage* form, uint32_t value);
int32_t TESFile_GetTESChunk(TESFile* file);
bool    TESFile_NextChunk(TESFile* file);
bool    TESFile_GetChunkData_uint(TESFile* file, void* buffer, uint32_t size);
void    TESDescription_LoadDescriptionData(TESDescription* description, TESFile* file);
void    TESForm_LoadVMData(BGSMessage* form, TESFile* file);
void    MemoryManager_AutoScrapBuffer_ctor_uint64(ScrapBuffer* buffer, uint32_t size, uint32_t align);
void    MemoryManager_AutoScrapBuffer_dtor(ScrapBuffer* buffer);
void    BGSLocalizedString_LoadChunk(void* text, TESFile* file);
void    TESFullName_LoadFullNameChunk(TESFullName* fullName, TESFile* file);
void    TESCondition_Load(uint64_t* conditions, TESFile* file);
void    BSFixedStringCS_operator_shl(uint64_t* text, const char* value);
void    MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void    BGSLocalizedString_ctor(void* text);
void    TESCondition_ctor(uint64_t* conditions);
void    BGSMessage_AddButton(BGSMessage* form, MESSAGEBOX_BUTTON* button);
void    BGSMod_Template_Items_Load(void* objectTemplate, TESFile* file);
void    TESForm_LoadSoundTagComponent(BGSMessage* form, TESFile* file);
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

bool BGSMessage::Load(TESFile* apFile)
{
    TESForm_LoadForm(this, apFile);
    TESForm_SetInitialized(this, 0);
    MESSAGEBOX_BUTTON* button = 0;
    int32_t chunk = TESFile_GetTESChunk(apFile);
    while (chunk) {
        {
            switch (chunk) {
            case 'DIDE':
                {
                    ContextSave context(0x62);
                    ScrapBuffer buffer;
                    MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, apFile->chunkSize, 8);
                    char* cfile = buffer.data;
                    TESFile_GetChunkData_uint(apFile, cfile, apFile->chunkSize);
                    SetFormEditorID(cfile);
                    MemoryManager_AutoScrapBuffer_dtor(&buffer);
                    context.Restore();
                }
                break;
            case 'DAMV':
                TESForm_LoadVMData(this, apFile);
                break;
            case 'CSED':
                TESDescription_LoadDescriptionData(this, apFile);
                break;
            case 'ADTC':
                if (button)
                    TESCondition_Load(&button->Conditions, apFile);
                break;
            case 'DNBO':
                LoadBounds(apFile);
                break;
            case 'LLUF':
                TESFullName_LoadFullNameChunk(this, apFile);
                break;
            case 'MAND':
                TESFile_GetChunkData_uint(apFile, &flags, 4);
                break;
            case 'MANI':
                {
                    uint32_t iid = 0;
                    TESFile_GetChunkData_uint(apFile, &iid, 4);
                    icon = iid;
                }
                break;
            case 'MANT':
                TESFile_GetChunkData_uint(apFile, &displayTime, 4);
                break;
            case 'MANS':
                {
                    char cfile[0x104];
                    TESFile_GetChunkData_uint(apFile, cfile, 0x104);
                    BSFixedStringCS_operator_shl(&shortName, cfile);
                }
                break;
            case 'MANQ':
                {
                    uint32_t iid = 0;
                    TESFile_GetChunkData_uint(apFile, &iid, 4);
                    quest = iid;
                }
                break;
            case 'MANN':
                BGSLocalizedString_LoadChunk(&swfFile, apFile);
                break;
            case 'NRTP':
                LoadPattern(apFile);
                break;
            case 'TXTI':
                {
                    ContextSave context(0x57);
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MESSAGEBOX_BUTTON* created = (MESSAGEBOX_BUTTON*)MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false);
                    if (created) {
                        BGSLocalizedString_ctor(&created->Text);
                        TESCondition_ctor(&created->Conditions);
                    } else {
                        created = 0;
                    }
                    button = created;
                    BGSLocalizedString_LoadChunk(button, apFile);
                    BGSMessage_AddButton(this, button);
                    context.Restore();
                }
                break;
            case 'ETBO':
            case 'LMBO':
            case 'TLBO':
                {
                    void* objectTemplate = GetObjectTemplate();
                    if (objectTemplate)
                        BGSMod_Template_Items_Load(objectTemplate, apFile);
                }
                break;
            case 'PCTS':
                TESForm_LoadSoundTagComponent(this, apFile);
                break;
            }
        }
        if (!TESFile_NextChunk(apFile))
            break;
        chunk = TESFile_GetTESChunk(apFile);
    }
    return true;
}
}   // namespace ns_BGSMessage_Load

// @f4 0x1404b5310  shared/tesforms/gameplay/BGSMessage.cpp:85
namespace ns_BGSMessage_InitItemImpl {
// src: checked FO4 form resolution reference. BGSMenuIcon/TESQuest bindings recovered from target RTTI; embedded list and component offsets independently reconstructed.
class TESForm{public:virtual ~TESForm();unsigned field8,fieldc,flags,field14;void* GetFile(int);void SetInitialized(bool);bool IsDeleted()const{return (flags>>3)&1;}};class TESQuest:public TESForm{};TESForm* TESForm_GetFormByNumericID(unsigned);void TESForm_AddCompileIndex(unsigned&,void*);
struct Part{void* value;void TESCondition_InitItem(TESForm*);};struct Element{void* field0;Part component;};struct Node{Element* value;Node* next;};
struct BGSMessage:TESForm{void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;BGSMenuIcon* icon;TESQuest* quest;Node list;void BGSMessage_InitItemImpl();};
void BGSMessage::BGSMessage_InitItemImpl(){if(IsDeleted())return;unsigned itempInt=(unsigned)(size_t)icon;if(itempInt){TESForm_AddCompileIndex(itempInt,GetFile(-1));icon=dynamic_cast<BGSMenuIcon*>(TESForm_GetFormByNumericID(itempInt));}itempInt=(unsigned)(size_t)quest;if(itempInt){TESForm_AddCompileIndex(itempInt,GetFile(-1));quest=dynamic_cast<TESQuest*>(TESForm_GetFormByNumericID(itempInt));}Node* n=&list;while(n){if(!n->next&&!n->value)break;Element* value=n->value;n=n->next;value->component.TESCondition_InitItem(this);}SetInitialized(true);}
}   // namespace ns_BGSMessage_InitItemImpl

// @f4 0x1404b5410  shared/tesforms/gameplay/BGSMessage.cpp:76
namespace ns_BGSMessage_ClearData {
// Static empty string BSFixedStringCS::QEmptyString returns, its initialization guard,
// and the empty string literal both it and ClearData pass as the source.
extern unsigned char BSFixedStringCS_QEmptyString_empty[];
extern unsigned int BSFixedStringCS_QEmptyString_local_static_guard;
extern const char str_empty[]; // ""

// BGSMessage // src: PDB 1.10.155 (class layout; RTTI: BGSMessage, vtable slot 8)
class TESQuest;
class BGSMessage
{
public:
    unsigned char baseComponents[0x48]; // TESForm, TESFullName and TESDescription data
    BGSMenuIcon* pIcon;                        // BGSMenuIcon* // src: PDB 1.10.155
    TESQuest* pOwnerQuest;                  // TESQuest* // src: PDB 1.10.155
    void* buttonList[2];                // BSSimpleList<MESSAGEBOX_BUTTON *> // src: PDB 1.10.155
    unsigned char swfFile[8];           // BSFixedStringCS SWFFile // src: PDB 1.10.155
    unsigned char shortName[8];         // BGSLocalizedString ShortName // src: PDB 1.10.155

    void ClearData();
};

void BGSMessage_ClearButtonList(BGSMessage* message);                // BGSMessage::ClearButtonList // src: PDB 1.10.155
void BSFixedStringCS_ctor_char(void* emptyString, const char* src); // BSFixedStringCS::BSFixedStringCS // src: PDB 1.10.155
void BSFixedStringCS_operator_assign(void* self, const void* other);      // BSFixedStringCS::operator= // src: PDB 1.10.155
void BGSLocalizedString_SetString(void* self, const char* src);        // BGSLocalizedString::SetString // src: PDB 1.10.155
void atexit_atonexit(void (*callback)());                 // atexit // src: PDB 1.10.155
void atexit_BSFixedStringCS_QEmptyString_empty();                                   // dynamic atexit destructor of the static empty string // src: PDB 1.10.155

// Releases everything the message holds: the icon, the buttons, the SWF file name and the short name. // src: PDB 1.10.155
void BGSMessage::ClearData()
{
    pIcon = nullptr;
    BGSMessage_ClearButtonList(this);

    // Build the static empty string once; BSFixedStringCS::QEmptyString hands it out.
    if ((BSFixedStringCS_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedStringCS_QEmptyString_local_static_guard |= 1;
        BSFixedStringCS_ctor_char(BSFixedStringCS_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedStringCS_QEmptyString_empty);
    }

    BSFixedStringCS_operator_assign(swfFile, BSFixedStringCS_QEmptyString_empty);
    BGSLocalizedString_SetString(shortName, str_empty);
}
}   // namespace ns_BGSMessage_ClearData

// @f4 0x1404b5490  shared/tesforms/gameplay/BGSMessage.cpp:67
// Sets a message form's data to its defaults: no icon, no owner quest, no flags, display time 2.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
class TESQuest;

// src: RTTI (BGSMessage)
class BGSMessage
{
public:
    void InitializeData();

    unsigned char unknown000[0x48];
    BGSMenuIcon* icon;
    TESQuest* ownerQuest;
    unsigned char unknown058[0x20];
    uint32_t flags;
    uint32_t displayTime;
};

void BGSMessage::InitializeData()
{
    icon = 0;
    flags = 0;
    ownerQuest = 0;
    displayTime = 2;
}

// @f4 0x1404b54b0  shared/tesforms/gameplay/BGSMessage.cpp:211
namespace ns_BGSMessage_ClearButtonList {
extern "C" void BSSimpleList_MESSAGEBOX_BUTTON_RemoveAll(void* self, void* a, void* b);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void TESCondition_dtor(void* self);
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

class MESSAGEBOX_BUTTON;
struct BGSMessage {
    uint8_t unk00[0x58];
    void* ButtonList_m_item;
    void* ButtonList_m_pkNext;
};

extern "C" void BGSMessage_ClearButtonList(BGSMessage* self)
{
    for (;;) {
        void* rbx = self->ButtonList_m_pkNext;
        if (rbx == nullptr && self->ButtonList_m_item == nullptr) {
            break;
        }
        void* rsi = self->ButtonList_m_item;
        if (rbx != nullptr) {
            void* rax = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 8);
            self->ButtonList_m_pkNext = rax;
            void* rax2 = *reinterpret_cast<void**>(rbx);
            self->ButtonList_m_item = rax2;
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 8) = nullptr;
            BSSimpleList_MESSAGEBOX_BUTTON_RemoveAll(rbx, nullptr, nullptr);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
        } else {
            self->ButtonList_m_item = nullptr;
        }
        if (rsi != nullptr) {
            TESCondition_dtor(reinterpret_cast<uint8_t*>(rsi) + 8);
            BSFixedStringCS_dtor(rsi);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rsi, false);
        }
    }
}
}   // namespace ns_BGSMessage_ClearButtonList

// @f4 0x1404b55b0  shared/tesforms/gameplay/BGSMessage.cpp:224
namespace ns_BGSMessage_AddButton {
extern MemoryManager MemoryManager_Instance_cbuffer;extern int MemoryManager_Instance_uiinitFence;void MemoryManager_UpdateInitState(MemoryManager*,int*);
struct List{void* item;List* next;List(void* value):item(value),next(0){}static void* operator new(size_t size) throw(){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);return MemoryManager_Instance_cbuffer.Allocate(size,0,false);}};
struct BGSMessage{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;List head;void BGSMessage_AddButton(void*);};void BGSMessage::BGSMessage_AddButton(void* apItem){if(!apItem)return;List* node=&head;while(node->next)node=node->next;if(node->item)node->next=new List(apItem);else node->item=apItem;}
}   // namespace ns_BGSMessage_AddButton

// @f4 0x1404b5670  shared/tesforms/gameplay/BGSMessage.cpp:238
namespace ns_BGSMessage_InsertButtonAfter {
extern char MemoryManager_Instance_cbuffer[];            // the memory manager's storage
extern unsigned int MemoryManager_Instance_uiinitFence;      // its init fence

// src: PC_PDB_2019 0x1404b5670 (MemoryManager::Allocate, MemoryManager::UpdateInitState)
class MemoryManager
{
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned) throw();

    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

struct MESSAGEBOX_BUTTON;

typedef BSSimpleList<MESSAGEBOX_BUTTON*> ButtonNode;

static __forceinline ButtonNode* NewButtonNode(MESSAGEBOX_BUTTON* const& arItem)
{
    ButtonNode* pNode = static_cast<ButtonNode*>(MemoryManager::GetSingleton().Allocate(sizeof(ButtonNode), 0, false));
    if (pNode) {
        pNode->m_item = arItem;
        pNode->m_pkNext = 0;
        return pNode;
    }
    return 0;
}

static __forceinline void AddButtonHead(ButtonNode* apList, MESSAGEBOX_BUTTON* apItem)
{
    if (apList->m_item) {
        ButtonNode* pNode = NewButtonNode(apList->m_item);
        pNode->m_pkNext = apList->m_pkNext;
        apList->m_pkNext = pNode;
        apList->m_item = apItem;
    } else {
        apList->m_item = apItem;
    }
}

// src: PC_PDB_2019 (class layout: TESForm 0x20 bytes, TESFullName 0x10, TESDescription 0x18)
class BGSMenuIcon;
class TESQuest;
class BGSMessage
{
public:
    void InsertButtonAfter(MESSAGEBOX_BUTTON* apItem, MESSAGEBOX_BUTTON* apAfterItem);

    void* TESFormData[4];
    void* TESFullNameData[2];
    void* TESDescriptionData[3];
    BGSMenuIcon* pIcon;
    TESQuest* pOwnerQuest;
    ButtonNode ButtonList;
};

static __forceinline void AddButtonTail(ButtonNode* apList, MESSAGEBOX_BUTTON* apItem)
{
    ButtonNode* pLast = apList;
    while (pLast->m_pkNext) {
        pLast = pLast->m_pkNext;
    }
    if (pLast->m_item) {
        pLast->m_pkNext = NewButtonNode(apItem);
    } else {
        pLast->m_item = apItem;
    }
}

// src: PC_PDB_2019 0x1404b5670
void BGSMessage::InsertButtonAfter(MESSAGEBOX_BUTTON* apItem, MESSAGEBOX_BUTTON* apAfterItem)
{
    if (!apItem) {
        return;
    }
    if (!apAfterItem) {
        AddButtonHead(&ButtonList, apItem);
        return;
    }

    bool bInserted = false;
    for (ButtonNode* pNode = &ButtonList; pNode; pNode = pNode->m_pkNext) {
        ButtonNode* pNext = pNode->m_pkNext;
        if (!pNext && !pNode->m_item) {
            break;
        }
        if (bInserted) {
            return;
        }
        if (pNode->m_item == apAfterItem) {
            bInserted = true;
            if (pNext) {
                AddButtonHead(pNext, apItem);
            } else {
                AddButtonTail(pNode, apItem);
            }
        }
    }

    if (!bInserted) {
        AddButtonHead(&ButtonList, apItem);
    }
}
}   // namespace ns_BGSMessage_InsertButtonAfter

// @f4 0x1404b58f0  shared/tesforms/gameplay/BGSMessage.cpp:279
namespace ns_BGSMessage_RemoveButton {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char MemoryManager_Instance_uiinitFence[];
__declspec(noalias) void BSSimpleList_MESSAGEBOX_BUTTON_Remove(__int64, void* __restrict, int, int);
void TESCondition_dtor(__int64);
void MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);
void BSFixedStringCS_dtor(__int64);

void BGSMessage_RemoveButton(__int64 self, __int64 apItem)
{
    __int64 v1002;
    __int64 v1003;
    __int64 v1004;
    unsigned int v1005;
    unsigned int v1006;
    __int64 v1020;
    __int64 v1034;
    __int64 v1048;
    __int64 v1049;
    __int64 v1063;
    unsigned int v1064;
    __int64 v1065;
    v1002 = (__int64)((__int64)(apItem));
    v1003 = (__int64)((__int64)&apItem);
    v1004 = (__int64)((__int64)(self) + (__int64)88);
    v1005 = (unsigned int)((unsigned int)0);
    v1006 = (unsigned int)((unsigned int)0);
    BSSimpleList_MESSAGEBOX_BUTTON_Remove((__int64)(v1004), (void*)((__int64)(v1003)), (int)((int)(v1006)), (int)((int)(v1005)));
    if (v1002 != (__int64)0) {
        v1020 = (__int64)(v1002 + (__int64)8);
        TESCondition_dtor((__int64)(v1020));
        v1034 = (__int64)(v1002);
        BSFixedStringCS_dtor((__int64)(v1034));
        if ((int)(*(int*)MemoryManager_Instance_uiinitFence) != (int)2) {
            v1048 = (__int64)((__int64)MemoryManager_Instance_uiinitFence);
            v1049 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
            MemoryManager_UpdateInitState((__int64)(v1049), (__int64)(v1048));
        }
        v1063 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
        v1064 = (unsigned int)((unsigned int)0);
        v1065 = (__int64)(v1002);
        MemoryManager_Deallocate((__int64)(v1063), (__int64)(v1065), (int)((int)(v1064)));
        return;
    }
    return;
}
}   // namespace ns_BGSMessage_RemoveButton

// @f4 0x1404b5cf0  shared/tesforms/gameplay/BGSMessage.cpp:333
extern "C" __declspec(dllimport) int isdigit(int c);

// src: PC_PDB_2019 0x1404b5cf0
bool BGSMessage_IsValidMessageText(const char* apText)
{
    uint32_t count = 0;
    const char* text = apText;
    bool valid = true;
    uint32_t state = 0;
    int8_t ch;

loopTop:
    if (text == 0)
        goto endCheck;
    ch = (int8_t)*text;
    if (ch == 0)
        goto endCheck;

    if (state == 0)
    {
        if (ch == '%')
            state = 1;
        goto increment;
    }
    if (state == 1)
    {
        if (ch == '%')
        {
            state = 0;
            goto increment;
        }
        switch (ch)
        {
        case ' ':
        case '#':
        case '+':
        case '-':
        case '0':
            goto increment;
        }
        state = 2;
    }
    if (state == 2)
    {
        if (isdigit(ch) != 0)
            goto increment;
        if (ch == '.')
        {
            state = 3;
            goto increment;
        }
        if (ch == '*')
        {
            valid = false;
            goto increment;
        }
        state = 5;
    }
    if (!valid)
        goto increment;
    if ((uint32_t)(state - 3) <= 1)
    {
        if (isdigit(ch) != 0)
        {
            state = 4;
            goto increment;
        }
        if (ch == '*')
        {
            valid = false;
            goto increment;
        }
        if (state == 3)
        {
            valid = false;
            goto increment;
        }
    }
    else
    {
        if (state != 5)
            goto increment;
    }
    valid = (ch == 'f');
    state = 0;
    ++count;

increment:
    ++text;
    if (valid)
        goto loopTop;
    return false;

endCheck:
    if (!valid)
        goto falseReturn;
    if (state != 0)
        goto falseReturn;
    if (count > 10)
        goto falseReturn;
    goto trueReturn;
falseReturn:
    return false;
trueReturn:
    return true;
}

// @f4 0x1404b5e30  shared/tesforms/character/BGSBaseAlias.h:166
namespace ns_BGSMessage_lambda_8117d819_operator_call {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct BGSBaseAlias {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int BGSMessage_lambda_8117d819_operator_call(void* self, BGSBaseAlias* apAlias)
{
    if (apAlias != NULL) {
        apAlias->close();
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSMessage_lambda_8117d819_operator_call

// @f4 0x1404b5e60  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int BGSMessage_lambda_8117d819_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x1404b5ee0  shared/formcomponents/TESForm.h:1165
class TESFile;



TESForm* TESForm_GetFormByNumericID(unsigned int aFormID);

bool TESForm_InitItemTT_BGSMenuIcon_TESForm_DefaultFormIDResolver_BGSMenuIcon(BGSMenuIcon** apSlot, unsigned int& aFormID, TESForm* apOwner)
{
    aFormID = *reinterpret_cast<unsigned int*>(apSlot);
    if (aFormID && apOwner) {
        TESForm::AddCompileIndex(aFormID, apOwner->GetFile(-1));
        TESForm* pForm = TESForm_GetFormByNumericID(aFormID);
        *apSlot = dynamic_cast<BGSMenuIcon*>(pForm);
        return *apSlot ? true : false;
    }
    return true;
}

// @f4 0x1404b5f90  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSMessage_108_ctor {
class BGSMessage;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSMessage, 108>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(108, this);
}
}   // namespace ns_ConcreteFormFactory_BGSMessage_108_ctor

// @f4 0x1404b6000  shared/tesforms/gameplay/BGSMessage.h:51
namespace ns_MESSAGEBOX_BUTTON_ctor {
// MESSAGEBOX_BUTTON_ctor: runs BGSLocalizedString_ctor on itself and TESCondition_ctor on its part at +0x08; returns itself.
// src: reasoned (name unknown)
struct TESCondition {
    uint64_t pHead;  // 00

    void TESCondition_ctor();
};

struct MESSAGEBOX_BUTTON {
    uint64_t Text;  // 00
    TESCondition part;  // 08

    void BGSLocalizedString_ctor();
    MESSAGEBOX_BUTTON* MESSAGEBOX_BUTTON_ctor();
};

MESSAGEBOX_BUTTON* MESSAGEBOX_BUTTON::MESSAGEBOX_BUTTON_ctor()
{
    BGSLocalizedString_ctor();
    part.TESCondition_ctor();
    return this;
}
}   // namespace ns_MESSAGEBOX_BUTTON_ctor

// @f4 0x1404b6020  bscore/BSSimpleList.inl:40
namespace ns_BSSimpleList_MESSAGEBOX_BUTTON_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_MESSAGEBOX_BUTTON_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_MESSAGEBOX_BUTTON_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace ns_BSSimpleList_MESSAGEBOX_BUTTON_dtor

// @f4 0x1404b60c0  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSMessage_108_dtor {
class BGSMessage;


// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSMessage, 108>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(108);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSMessage_108_dtor

// @f4 0x1404b6120
namespace ns_MESSAGEBOX_BUTTON_dtor {
// BSFixedString destructor.
void BSFixedStringCS_dtor(FixedString* string);
// Destructor of the member at +8.
void TESCondition_dtor(void* member);

// A named entry: the name, then its data.
struct MESSAGEBOX_BUTTON {
    FixedString name;  // 00
    char data[8];               // 08

    void MESSAGEBOX_BUTTON_dtor();
};

// Destructor: destroy the data, then the name.
void MESSAGEBOX_BUTTON::MESSAGEBOX_BUTTON_dtor()
{
    TESCondition_dtor(data);
    BSFixedStringCS_dtor(&name);
}
}   // namespace ns_MESSAGEBOX_BUTTON_dtor

// @f4 0x1404b6140  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_BGSMenuIcon_operator_call {

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSMenuIcon.
BGSMenuIcon* TESForm_DefaultFormIDResolver_BGSMenuIcon_operator_call(Context* context, const uint32_t* auiID)
{
    return dynamic_cast<BGSMenuIcon*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSMenuIcon_operator_call

// @f4 0x1404b6190
namespace ns_BSSimpleList_MESSAGEBOX_BUTTON_scalar_deleting_dtor {
typedef struct BSSimpleList_MESSAGEBOX_BUTTON BSSimpleList_MESSAGEBOX_BUTTON;

void BSSimpleList_MESSAGEBOX_BUTTON_RemoveAll(BSSimpleList_MESSAGEBOX_BUTTON *thisPtr, int64_t arg2, int64_t arg3);
void MemoryManager_UpdateInitState(unsigned char *initFlag, unsigned int *fence);
void MemoryManager_Deallocate(unsigned char *cbuffer, void *ptr, int64_t isVirtual);

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

BSSimpleList_MESSAGEBOX_BUTTON * BSSimpleList_MESSAGEBOX_BUTTON_scalar_deleting_dtor(BSSimpleList_MESSAGEBOX_BUTTON *thisPtr, int shouldDeallocate)
{
	BSSimpleList_MESSAGEBOX_BUTTON_RemoveAll(thisPtr, 0, 0);
	if (shouldDeallocate & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
		{
			MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		}
		MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, thisPtr, 0);
	}
	return thisPtr;
}
}   // namespace ns_BSSimpleList_MESSAGEBOX_BUTTON_scalar_deleting_dtor

// @f4 0x1404b61f0
namespace ns_ConcreteFormFactory_BGSMessage_108_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for BGSMessage (form type 0x6c).
struct BGSMessageFormFactory {
    const void* vtable;
};

extern const void* const ConcreteFormFactory_BGSMessage_108_vftable; // ConcreteFormFactory<BGSMessage, 108> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(BGSMessageFormFactory* factory);

// src: RTTI ConcreteFormFactory<BGSMessage,108> (scalar deleting destructor)
BGSMessageFormFactory* BGSMessageFormFactory_DeletingDestructor(BGSMessageFormFactory* factory, unsigned int flags)
{
    factory->vtable = &ConcreteFormFactory_BGSMessage_108_vftable;
    IFormFactory_UnregisterFormFactory(0x6c);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, 0);
    }
    return factory;
}
}   // namespace ns_ConcreteFormFactory_BGSMessage_108_scalar_deleting_dtor

// @f4 0x1404b6260
namespace ns_ConcreteObjectFormFactory_BGSMessage_108_62_4_scalar_deleting_dtor {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const ConcreteFormFactory_BGSMessage_108_vftable[];
void IFormFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfBGSMessage; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfBGSMessage(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ConcreteFormFactory_BGSMessage_108_vftable;
    IFormFactory_UnregisterFormFactory(108);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSMessage_108_62_4_scalar_deleting_dtor

// @f4 0x1404b62d0
namespace ns_BGSMessage_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSMessage_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSMessage_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSMessage_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSMessage_scalar_deleting_dtor

// @f4 0x1404b6330
namespace ns_MESSAGEBOX_BUTTON_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void TESCondition_dtor(void*, int);
void BSFixedStringCS_dtor(void*);

void* MESSAGEBOX_BUTTON_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    TESCondition_dtor((char*)apArg1 + 8, apArg2);
    BSFixedStringCS_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_MESSAGEBOX_BUTTON_scalar_deleting_dtor

// @f4 0x1404b63a0  bscore/BSSimpleList.inl:93
namespace ns_BSSimpleList_MESSAGEBOX_BUTTON_AddHead {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_MESSAGEBOX_BUTTON_AddHead(ValueChainNode* head, void** item, ValueChainNode* (*apAllocateFn)(void* value, void* apArg),
                   void* apArg)
{
    void* value = *item;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (apAllocateFn != 0) {
        node = apAllocateFn(head->value, apArg);
    } else {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *item;
}
}   // namespace ns_BSSimpleList_MESSAGEBOX_BUTTON_AddHead

// @f4 0x1404b6440  bscore/BSSimpleList.inl:237
namespace ns_BSSimpleList_MESSAGEBOX_BUTTON_AddTail {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode {
    explicit ListNode(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode* next;  // 08

    void BSSimpleList_MESSAGEBOX_BUTTON_AddTail(void* const& value, ListNode* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode::BSSimpleList_MESSAGEBOX_BUTTON_AddTail(void* const& value, ListNode* (*apAllocateFn)(void* value, void* apArg), void* apArg)
{
    if (value == NULL)
    {
        return;
    }
    ListNode* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (apAllocateFn != NULL)
        {
            node->next = apAllocateFn(value, apArg);
            return;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(ListNode), 0, false);
        node->next = memory ? new (memory) ListNode(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace ns_BSSimpleList_MESSAGEBOX_BUTTON_AddTail

// @f4 0x1404b6510  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSMessage_108_Create {
class MemoryManager;
class BGSMessage;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSMessage* BGSMessage_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSMessage, static_cast<ENUM_FORM_ID>(108)> {
public:
    virtual ~ConcreteFormFactory();
    virtual BGSMessage* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
BGSMessage* ConcreteFormFactory<BGSMessage, static_cast<ENUM_FORM_ID>(108)>::DoCreate()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0x80;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return BGSMessage_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_BGSMessage_108_Create

// @f4 0x1404b6570  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSMessage_108_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSMessage factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSMessageFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x6c);
}
}   // namespace ns_ConcreteFormFactory_BGSMessage_108_GetFormID

// @f4 0x1404b6580  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSMessage_108_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSMessage_108_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSMessage_108_GetFormName

// @f4 0x1404b6590  bscore/BSSimpleList.inl:80
// Returns the object itself.
void* BSSimpleList_MESSAGEBOX_BUTTON_GetItem(void* self) { return self; }

// @f4 0x1404b65a0  bscore/BSSimpleList.inl:86
namespace ns_BSSimpleList_MESSAGEBOX_BUTTON_GetNext {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSSimpleList_MESSAGEBOX_BUTTON_GetNext(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_BSSimpleList_MESSAGEBOX_BUTTON_GetNext

// @f4 0x1404b65b0  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_BGSMessage_108_62_4_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSMessage factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSMessageFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSMessage_108_62_4_GetObjectCategory

// @f4 0x1404b65c0  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_BGSMessage_108_62_4_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSMessage_108_62_4_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSMessage_108_62_4_GetObjectName

// @f4 0x1404b65d0  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_BGSMessage_108_62_4_GetObjectType {
class BGSMessage;

template <class Form, unsigned FormType, unsigned ObjectType, unsigned ObjectCategory>
class ConcreteObjectFormFactory;

template <>
class ConcreteObjectFormFactory<BGSMessage, 108, 62, 4> {
public:
    virtual unsigned GetObjectType() const;
};

unsigned ConcreteObjectFormFactory<BGSMessage, 108, 62, 4>::GetObjectType() const
{
    return OBJECT_MESSAGE;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSMessage_108_62_4_GetObjectType

// @f4 0x1404b65e0  bscore/BSSimpleList.inl:46

extern "C" bool BSSimpleList_MESSAGEBOX_BUTTON_IsEmpty(TargetStruct* self)
{
    if (self->unk08 != 0 || self->unk00 != 0)
    {
        return false;
    }
    return true;
}

// @f4 0x1404b6600  bscore/bsstring.h:509
namespace ns_BSStringT_char_1_DynamicMemoryManagementPol_QByteLengthWithNull {
template <class T, int N, class Alloc>
class BSStringT {
public:
    size_t QByteLengthWithNull() const;
private:
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

// src: PC_PDB_2019 0x1404b6600
size_t BSStringT<char, -1, DynamicMemoryManagementPol>::QByteLengthWithNull() const
{
    unsigned int len;
    if (sLen == 0xffff) {
        size_t n = (size_t)-1;
        do { ++n; } while (pString[n] != 0);
        len = (unsigned int)n;
    } else {
        len = sLen;
    }
    return (size_t)len + 1;
}
}   // namespace ns_BSStringT_char_1_DynamicMemoryManagementPol_QByteLengthWithNull

// @f4 0x1404b6630  shared/tesforms/gameplay/BGSMessage.h:98
namespace ns_BGSMessage_QOwnerQuest {
class TESQuest;
struct BGSMessage {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t strFullName;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t pIcon;
    TESQuest* pOwnerQuest;
    TESQuest* QOwnerQuest();
};

TESQuest* BGSMessage::QOwnerQuest() {
    return pOwnerQuest;
}
}   // namespace ns_BGSMessage_QOwnerQuest

// @f4 0x1404b6640  bscore/BSSimpleList.inl:125
namespace ns_BSSimpleList_MESSAGEBOX_BUTTON_Remove {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void BSSimpleList_MESSAGEBOX_BUTTON_RemoveAll(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void BSSimpleList_MESSAGEBOX_BUTTON_Remove(ListNode* list, void* const* item, NodeDeleter apDeallocateFn, void* apArg)
{
    void* value = *item;
    if (!value)
        return;
    ListNode* second = list->next;
    if (!second && !list->item)
        return;
    ListNode* prev = list;
    ListNode* node = list;
    do {
        if (node->item == value)
            break;
        prev = node;
        node = node->next;
    } while (node);
    if (!node)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (apDeallocateFn)
                apDeallocateFn(second, apArg);
            else
            {
                BSSimpleList_MESSAGEBOX_BUTTON_RemoveAll(second, 0);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, second, false);
            }
        } else {
            list->item = 0;
        }
    } else {
        prev->next = node->next;
        node->next = 0;
        if (apDeallocateFn)
            apDeallocateFn(node, apArg);
        else
        {
            BSSimpleList_MESSAGEBOX_BUTTON_RemoveAll(node, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
        }
    }
}
}   // namespace ns_BSSimpleList_MESSAGEBOX_BUTTON_Remove

// @f4 0x1404b6770  bscore/BSSimpleList.inl:19
namespace ns_BSSimpleList_MESSAGEBOX_BUTTON_RemoveAll {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSSimpleList_MESSAGEBOX_BUTTON_RemoveAll(void** self, void (*apDeallocateFn)(void*, void*), void* apArg) {
    if (self[1] != nullptr) {
        void* next;
        do {
            void** node = static_cast<void**>(self[1]);
            next = node[1];
            node[1] = nullptr;
            if (apDeallocateFn != nullptr) {
                apDeallocateFn(self[1], apArg);
            } else {
                void* p = self[1];
                if (p != nullptr) {
                    BSSimpleList_MESSAGEBOX_BUTTON_RemoveAll(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace ns_BSSimpleList_MESSAGEBOX_BUTTON_RemoveAll

// @f4 0x1404b6840  bscore/BSSimpleList.inl:190
namespace ns_BSSimpleList_MESSAGEBOX_BUTTON_RemoveHead {
struct ListNode
{
    void* item;
    ListNode* next;
};

// Hands out the first node's item and unlinks the node.
struct ItemList
{
    void* current;
    ListNode* head;
};

struct NodePool;

typedef void (*NodeCallback)(ListNode* node, void* context);

void BSSimpleList_MESSAGEBOX_BUTTON_RemoveAll(ListNode* node, int arg1, int arg2);
void MemoryManager_UpdateInitState(NodePool* pool, int* initState);
void MemoryManager_Deallocate(NodePool* pool, void* memory, int flags);

extern NodePool MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSSimpleList_MESSAGEBOX_BUTTON_RemoveHead(ItemList* list, NodeCallback apDeallocateFn, void* apArg)
{
    ListNode* node = list->head;
    if (node != NULL)
    {
        list->head = node->next;
        list->current = node->item;
        node->next = NULL;

        if (apDeallocateFn != NULL)
        {
            apDeallocateFn(node, apArg);
        }
        else
        {
            BSSimpleList_MESSAGEBOX_BUTTON_RemoveAll(node, 0, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
    }
    else
    {
        list->current = NULL;
    }
}
}   // namespace ns_BSSimpleList_MESSAGEBOX_BUTTON_RemoveHead

// @f4 0x1429cffa0  shared/tesforms/gameplay/BGSMessage.cpp:48
namespace ns_init_sMessageFactory {
extern void* sMessageFactory;
extern void* ConcreteObjectFormFactory_BGSMessage_108_62_4_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sMessageFactory();
int atexit_atonexit(void (*apFunc)());

void init_sMessageFactory()
{
	IFormFactory_RegisterFormFactory(0x6c, &sMessageFactory);
	sMessageFactory = ConcreteObjectFormFactory_BGSMessage_108_62_4_vftable;
	atexit_atonexit(atexit_sMessageFactory);
}
}   // namespace ns_init_sMessageFactory
