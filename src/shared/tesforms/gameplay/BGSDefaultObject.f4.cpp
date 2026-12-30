// Functions of shared/tesforms/gameplay/BGSDefaultObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include "shared/BGSLocalizedString.h"
#include "shared/BGSNavmeshableObject.h"
#include "shared/BGSOpenCloseForm.h"
#include "shared/TESMagicTargetForm.h"
#include "BaseFormComponent.h"
#include "IKeywordFormBase.h"
#include "BSReadWriteLock.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "types/TESFullName.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/DestructibleObjectData.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSPropertySheet.h"
#include "types/BGSLocationRefType.h"
#include "types/BGSForcedLocRefType.h"
#include "types/BGSNativeTerminalForm.h"

// @f4 0x1402d1b70  shared/tesforms/gameplay/BGSDefaultObject.cpp:52
namespace ns_BGSDefaultObject_ctor {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESForm();
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    // The forms by editor ID.  src: PC_PDB_2019 (class name)
    class AllFormsByEditorID;
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[5];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
    uint8_t pad20[0x48];
};
// A form with bounds and animations.  src: PC_PDB_2019 (class name)
class TESBoundAnimObject : public TESBoundObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundAnimObject();
    virtual ~TESBoundAnimObject();
};
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSTerminal;

// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }
    // src: PC_PDB_2019 (bound names)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* block, bool aligned);
protected:
    // src: PC_PDB_2019 (bound name)
    static void UpdateInitState(char* instance, unsigned int* state);
    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;
// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};
// A shared, case-insensitive string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound names)
    BSFixedString();
    BSFixedString(const char* text);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString&& other);
    const char* data;
};
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);
// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    PointerArray() { BSTArrayHeapAllocator_ctor(static_cast<BSTArrayHeapAllocator*>(this)); BSTArrayBase_ctor(static_cast<BSTArrayBase*>(this)); }
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
    uint32_t Add(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != uint32_t(-1)) {
            new (&static_cast<T*>(data)[index]) T(item);
        }
        return index;
    }
};

class TESForm::AllFormsByEditorID {
public:
    // src: PC_PDB_2019 (bound name)
    bool SetAt(const char* editorID, TESForm* form);
};
// The editor ID map and its lock.  src: reasoned
extern TESForm::AllFormsByEditorID* TESForm_pAllFormsByEditorID;
extern BSReadWriteLock TESForm_AllFormsEditorIDMapLock;

// A named slot for a default form (a sound, a keyword, a race...).  src: PC_PDB_2019 (class name and layout)
class BGSDefaultObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    BGSDefaultObject(const char* apEditorID, uint8_t aeType, const char* apDescription);
    virtual ~BGSDefaultObject();

    TESForm* pForm;                // +20
    uint8_t eType;                 // +28
    BSFixedString cFormEditorID;   // +30
};
// Every default object.  src: reasoned
extern PointerArray<BGSDefaultObject*>* BGSDefaultObject_pAllObjectsA;

// Builds a default object with its name, adds it to the list of default objects and to the editor ID map.
// src: PC_PDB_2019 0x1402d1b70
BGSDefaultObject::BGSDefaultObject(const char* apEditorID, uint8_t aeType, const char* apDescription)
    : pForm(0), eType(aeType)
{
    MemoryContextScope scope(0x62);
    cFormEditorID = BSFixedString(apEditorID);
    formType = 0x6f;
    if (!BGSDefaultObject_pAllObjectsA)
        BGSDefaultObject_pAllObjectsA = new PointerArray<BGSDefaultObject*>;
    BGSDefaultObject_pAllObjectsA->Add(this);
    TESForm_AllFormsEditorIDMapLock.LockForWrite();
    TESForm_pAllFormsByEditorID->SetAt(apEditorID, this);
    TESForm_AllFormsEditorIDMapLock.UnlockWrite();
}
}   // namespace ns_BGSDefaultObject_ctor

// @f4 0x1402d1cf0  shared/tesforms/gameplay/BGSDefaultObject.cpp:74
namespace ns_BGSDefaultObject_dtor {
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};
class BGSDefaultObject;
struct DefaultObjectList : BSTArrayHeapAllocator, BSTArrayBase {
    __forceinline void Remove(BGSDefaultObject* object) {
        const unsigned int& count=size;
        unsigned int found=~0u;
        for (unsigned int i=0; i<count && found==~0u; ++i) {
            if (static_cast<BGSDefaultObject**>(data)[i]==object) found=i;
        }
        if(found!=~0u) {
            if(count==1) {
                if(data) size=0;
            } else {
                MoveItems(data,found,found+1,count-found-1,sizeof(void*));
                --size;
            }
        }
    }
};
extern DefaultObjectList* BGSDefaultObject_pAllObjectsA;
class BGSDefaultObject : public TESForm {
public:
    virtual ~BGSDefaultObject();
    TESForm* pForm;
    unsigned char eType;
    BSFixedString cFormEditorID;
};
// src: PC_PDB_2019 0x1402d1cf0
BGSDefaultObject::~BGSDefaultObject() {
    if(BGSDefaultObject_pAllObjectsA) BGSDefaultObject_pAllObjectsA->Remove(this);
}


}   // namespace ns_BGSDefaultObject_dtor

// @f4 0x1402d1db0  shared/tesforms/gameplay/BGSDefaultObject.cpp:81
namespace ns_BGSDefaultObject_Load {
// src: PC_PDB_2019 0x1402d1db0
class TESFile{public:void*f0;void*f8;void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void*f40;void*f48;void*f50;void*f58;void*f60;void*f68;void*f70;void*f78;void*f80;void*f88;void*f90;void*f98;void*fa0;void*fa8;void*fb0;void*fb8;void*fc0;void*fc8;void*fd0;void*fd8;void*fe0;void*fe8;void*ff0;void*ff8;void*f100;void*f108;void*f110;void*f118;void*f120;void*f128;void*f130;void*f138;void*f140;void*f148;void*f150;void*f158;void*f160;void*f168;void*f170;void*f178;void*f180;void*f188;void*f190;void*f198;void*f1a0;void*f1a8;void*f1b0;void*f1b8;void*f1c0;void*f1c8;void*f1d0;void*f1d8;void*f1e0;void*f1e8;void*f1f0;void*f1f8;void*f200;void*f208;void*f210;void*f218;void*f220;void*f228;void*f230;void*f238;void*f240;void*f248;void*f250;void*f258;void*f260;void*f268;void*f270;void*f278;void*f280;void*f288;void*f290;void*f298;void*f2a0;void*f2a8;void*f2b0;unsigned m_actualChunkSize;};
unsigned int TESFile_GetTESForm(TESFile*);int TESFile_GetTESChunk(TESFile*);bool TESFile_NextChunk(TESFile*);bool TESFile_GetChunkData_uint(TESFile*,void*,unsigned);
class TESForm{public:virtual void slot0();virtual void GetFormComponentType();virtual void InitializeDataComponent();virtual void ClearDataComponent();virtual void InitComponent();virtual void slot5();virtual void slot6();virtual void InitializeData();virtual void ClearData();virtual void Load();virtual void LoadPartial();virtual void LoadEdit();virtual void CreateDuplicateForm();virtual void AddChange();virtual void RemoveChange();virtual void FindInFileFast();virtual void CheckSaveGame();virtual void SaveGame();virtual void LoadGame();virtual void InitLoadGame();virtual void FinishLoadGame();virtual void Revert();virtual void InitItemImpl();virtual void GetRevertFile();virtual void GetDescriptionOwnerFile();virtual void GetSavedFormType();virtual void GetFormDetailedString();virtual void GetKnown();virtual void GetRandomAnim();virtual void GetPlayable();virtual void IsHeadingMarker();virtual void IsHeadtrackMarker();virtual void GetDangerous();virtual void QHasCurrents();virtual void GetObstacle();virtual void QIsLODLandObject();virtual void GetOnLocalMap();virtual void GetMustUpdate();virtual void SetOnLocalMap();virtual void GetIgnoredBySandbox();virtual void SetDelete();virtual void SetAltered();virtual void SaveObjectBound();virtual void ReadBounds(TESFile*);virtual void SavePreviewTransform();virtual void ReadPattern(TESFile*);virtual void IsBoundObject();virtual void IsObject();virtual void IsMagicItem();virtual void IsWater();virtual void slot50();virtual void slot51();virtual void GetRefCount();virtual void GetTextForParsedSubTag();virtual void Copy();virtual void BelongsInGroup();virtual void CreateGroupData();virtual void GetFormEditorIDLength();virtual void GetFormEditorID();virtual void SetEditorID(const char*);virtual void IsParentForm();virtual void IsParentFormTree();virtual void IsFormTypeChild();virtual void LoopingActivate();virtual void Activate();virtual void SetFormID();virtual void GetObjectTypeName();virtual void QAvailableInGame();virtual void*GetObjectTemplate();void*f8;void*f10;void*f18;};
void TESForm_LoadForm(TESForm*,TESFile*);void TESForm_SetInitialized(TESForm*,bool);void TESForm_LoadVMData(TESForm*,TESFile*);void TESForm_LoadSoundTagComponent(TESForm*,TESFile*);void BGSMod_Template_Items_Load(void*,TESFile*);
extern __declspec(thread) int etMemContextS;class AllocationContext{public:int previous;AllocationContext():previous(etMemContextS){etMemContextS=98;}~AllocationContext(){etMemContextS=previous;}};
class MemoryManager{public:class AutoScrapBuffer{public:void*data;AutoScrapBuffer(size_t,size_t);~AutoScrapBuffer();};};
bool TESFile_GetChunkData_char(TESFile*,char*);
class BGSDefaultObject:public TESForm{public:TESForm*pForm;unsigned char eType;BSFixedString cFormEditorID;virtual bool Load(TESFile*);};
bool BGSDefaultObject::Load(TESFile*apFile){if(apFile){TESForm_LoadForm(this,apFile);int chunk=TESFile_GetTESChunk(apFile);while(chunk){switch(chunk){
case 0x44494445:{AllocationContext context;MemoryManager::AutoScrapBuffer buffer(apFile->m_actualChunkSize,8);char*name=(char*)buffer.data;TESFile_GetChunkData_uint(apFile,name,apFile->m_actualChunkSize);SetEditorID(name);break;}
case 0x44414d56:TESForm_LoadVMData(this,apFile);break;
case 0x444e424f:ReadBounds(apFile);break;
case 0x41544144:{unsigned uitempID=0;TESFile_GetChunkData_uint(apFile,&uitempID,4);pForm=(TESForm*)(size_t)uitempID;break;}
case 0x4e525450:ReadPattern(apFile);break;
case 0x4554424f:case 0x4c4d424f:case 0x544c424f:{void*objectTemplate=GetObjectTemplate();if(objectTemplate)BGSMod_Template_Items_Load(objectTemplate,apFile);break;}
case 0x50435453:TESForm_LoadSoundTagComponent(this,apFile);break;

}if(!TESFile_NextChunk(apFile))break;chunk=TESFile_GetTESChunk(apFile);}}return true;}
}   // namespace ns_BGSDefaultObject_Load
