// Functions of shared/tesforms/gameplay/BGSCameraPath in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include <new>
#include <stddef.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "shared/BucketNode.h"
#include "shared/HashMapCtl.h"
#include "shared/HashNode.h"
#include "shared/IFormFactory.h"
#include "shared/KeyReference.h"
#include "shared/ListNode.h"
#include "shared/ScrapBuffer.h"
#include "shared/TESCondition.h"
#include "shared/TESModel.h"
#include "BSFixedString.h"
#include "shared/NiTMallocInterface.h"
#include "shared/TargetStruct.h"
#include "fields/BGSCameraPath.h"
#include "types/TESConditionItem.h"
#include "types/BGSCameraPath.h"
#include "types/PATH_DATA.h"

// @f4 0x14049f320  shared/tesforms/gameplay/BGSCameraPath.cpp:49
namespace ns_BGSCameraPath_ctor {
struct BGSCameraPath;

class BGSCameraShot;
class NiFormArray;
struct BGSCameraPath
{
    void* m0; // +0x0
    uint8_t pad8[0x12];
    unsigned char cFormType; // +0x1a
    uint8_t pad1b[0x5];
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    BGSCameraShot* ShotList_m_item; // +0x28
    void* ShotList_m_pkNext; // +0x30
    unsigned char data; // +0x38
    uint8_t pad39[0x7];
    NiFormArray* pChildPaths; // +0x40
    BGSCameraPath* pParentPath; // +0x48
    BGSCameraPath* pPrevPath; // +0x50
};

extern unsigned char BGSCameraPath_vftable[];
void TESForm_ctor(void*);
void TESCondition_ctor(void*);

void* BGSCameraPath_ctor(BGSCameraPath* apArg1)
{
    TESForm_ctor(apArg1);
    apArg1->m0 = BGSCameraPath_vftable;
    TESCondition_ctor(&apArg1->m20);
    apArg1->ShotList_m_item = 0;
    apArg1->ShotList_m_pkNext = 0;
    apArg1->pChildPaths = 0;
    apArg1->data = 0;
    (&apArg1->pParentPath)[0] = 0;
    apArg1->pPrevPath = 0;
    apArg1->cFormType = 0x64;
    return apArg1;
}
}   // namespace ns_BGSCameraPath_ctor

// @f4 0x14049f4d0  shared/tesforms/gameplay/BGSCameraPath.cpp:121
namespace ns_BGSCameraPath_InitializeData {
// Sets a camera path form's data to its defaults: no path flags, no parent or previous path.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
// src: RTTI (BGSCameraPath)
class BGSCameraPath
{
public:
    void InitializeData();

    unsigned char unknown000[0x38];
    int8_t dataFlags;                    // data.flags (PATH_DATA)
    unsigned char unknown039[0xF];
    BGSCameraPath* parentPath;
    BGSCameraPath* prevPath;
};

void BGSCameraPath::InitializeData()
{
    dataFlags = 0;
    parentPath = 0;
    prevPath = 0;
}
}   // namespace ns_BGSCameraPath_InitializeData

// @f4 0x14049f4f0  shared/tesforms/gameplay/BGSCameraPath.cpp:133
namespace ns_BGSCameraPath_ClearData {
extern unsigned char MemoryManager_Instance_cbuffer[];     // MemoryManager cbuffer
extern unsigned MemoryManager_Instance_uiinitFence;            // MemoryManager uiinitFence
extern "C" __declspec(thread) unsigned char TESDataHandler_bSaveLoad;

void MemoryManager_UpdateInitState(void* manager, unsigned* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

class BGSCameraShot;
class BGSCameraPath;
typedef BSSimpleList<BGSCameraShot*> ShotNode;
void BSSimpleList_BGSCameraShot_RemoveAll(ShotNode* list, void (*func)(BGSCameraShot*, void*), void* arg);

class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void v5(); virtual void v6(); virtual void InitializeData();
    virtual void ClearData();    // slot 8

    char pad08[8];
    uint32_t flags;              // 0x10
    char pad14[0x20 - 0x14];
    bool IsFlagBit3() const { return (flags >> 3) & 1; }
};

class NiFormArray
{
public:
    int GetIndexForForm(TESForm* form);
};


class BGSCameraPath : public TESForm
{
public:
    virtual void ClearData();
    void RemoveChildAtIndex(unsigned int idx);

    TESCondition Conditions;        // 0x20
    ShotNode ShotList;              // 0x28
    char pad38[8];
    NiFormArray* pChildPaths;       // 0x40
    BGSCameraPath* pParentPath;     // 0x48
};

// src: PC_PDB_2019 0x14049f4f0
void BGSCameraPath::ClearData()
{
    if (TESDataHandler_bSaveLoad && IsFlagBit3())
    {
        BGSCameraPath* parent = pParentPath;
        if (parent && parent->pChildPaths)
            parent->RemoveChildAtIndex(parent->pChildPaths->GetIndexForForm(this));
    }
    Conditions.ClearAllConditionItems();
    while (ShotList.m_pkNext)
    {
        ShotNode* node = ShotList.m_pkNext;
        ShotNode* next = node->m_pkNext;
        node->m_pkNext = 0;
        ShotNode* cur = ShotList.m_pkNext;
        if (cur)
        {
            BSSimpleList_BGSCameraShot_RemoveAll(cur, 0, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, cur, false);
        }
        ShotList.m_pkNext = next;
    }
    ShotList.m_item = 0;
}
}   // namespace ns_BGSCameraPath_ClearData

// @f4 0x14049f5f0  shared/tesforms/gameplay/BGSCameraPath.cpp:156
namespace ns_BGSCameraPath_CreateDuplicateForm {
class BGSCameraPath;
class NiFormArray;
class TESForm;
class TESFile;
class BGSCameraShot;
struct BSTDefaultScatterTable;
extern class TESForm * TESForm_CreateDuplicateForm(TESForm *self, bool abCreateEditorID, void * apCopyMap);
extern void BSCRC32_GenerateCRC_uint64(unsigned int & aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
extern void NiTLargeArray_TESForm_NiTMallocInterface_TESForm_Compact(void *self);
extern class NiFormArray * BGSCameraPath_CreateChildArray(BGSCameraPath *self);
extern void NiTLargeArray_TESForm_NiTMallocInterface_TESForm_SetSize(void *self, unsigned int uiMaxSize);

template<class K, class V, class Traits> class BSTHashMap {
    struct Entry { K key; V value; Entry* next; };
    unsigned header[3], capacity, freeCount, lastFree;
    Entry* sentinel;
    void* allocator;
    Entry* entries;
public:
    bool GetAt(K key, V& value) const {
        unsigned hash;
        BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<uintptr_t>(key), 0);
        Entry* found = 0;
        if (entries) {
            Entry* entry = entries + (hash & (capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool exists = found != 0;
        if (exists)
            value = found->value;
        return exists;
    }
};
typedef BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable> CopyMap;
class TESForm {
public:
    virtual ~TESForm();
    virtual unsigned GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(void*);
    virtual void CopyComponent(void*, TESForm*);
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile*);
    virtual bool LoadPartial(TESFile*);
    virtual bool LoadEdit(TESFile*);
    virtual TESForm* CreateDuplicateForm(bool, CopyMap*);
    unsigned char formState[24];
};

class NiFormArray {
public:
    void* vtable;
    TESForm** data;
    unsigned capacity, size, effectiveSize;
    void SetAt(unsigned index, TESForm* form) {
        if (index >= size) {
            size = index + 1;
            if (form)
                ++effectiveSize;
        } else if (form) {
            if (!data[index])
                ++effectiveSize;
        } else if (data[index]) {
            --effectiveSize;
        }
        data[index] = form;
    }
};

class BGSCameraPath : public TESForm {
public:
    TESConditionItem* Conditions;
    BSSimpleList<BGSCameraShot*> ShotList;
    unsigned char data;
    NiFormArray* pChildPaths;
    BGSCameraPath *pParentPath, *pPrevPath;
    virtual TESForm* CreateDuplicateForm(bool abCreateEditorID, CopyMap* apCopyMap);
};

// src: PC_PDB_2019 0x14049f5f0
TESForm* BGSCameraPath::CreateDuplicateForm(bool abCreateEditorID, CopyMap* apCopyMap)
{
    BGSCameraPath* duplicate = dynamic_cast<BGSCameraPath*>(TESForm_CreateDuplicateForm(this, abCreateEditorID, apCopyMap));
    TESForm* mapped = 0;
    if (!apCopyMap->GetAt(pParentPath, mapped) || !mapped)
        mapped = pParentPath;
    duplicate->pParentPath = static_cast<BGSCameraPath*>(mapped);
    mapped = 0;
    if (!apCopyMap->GetAt(pPrevPath, mapped) || !mapped)
        mapped = pPrevPath;
    duplicate->pPrevPath = static_cast<BGSCameraPath*>(mapped);
    if (pChildPaths) {
        NiTLargeArray_TESForm_NiTMallocInterface_TESForm_Compact(pChildPaths);
        unsigned count = pChildPaths->size;
        NiFormArray* children = BGSCameraPath_CreateChildArray(duplicate);
        NiTLargeArray_TESForm_NiTMallocInterface_TESForm_SetSize(children, count);
        for (unsigned i = 0; i < count; ++i) {
            TESForm* child = pChildPaths->data[i]->CreateDuplicateForm(abCreateEditorID, apCopyMap);
            children->SetAt(i, child);
        }
    }
    return duplicate;
}
}   // namespace ns_BGSCameraPath_CreateDuplicateForm

// @f4 0x14049f810  shared/tesforms/gameplay/BGSCameraPath.cpp:206
namespace ns_BGSCameraPath_Load {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DATA = 0x41544144,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_DNAM = 0x4D414E44,
    CHUNK_CTDA = 0x41445443,
    CHUNK_SNAM = 0x4D414E53,
    CHUNK_ANAM = 0x4D414E41,
};

class TESFile
{
public:
    uint32_t GetTESForm();                                      // form type of the current record
    ChunkID GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void TESFile_GetChunkData_char(char* buffer);                             // reads the chunk as a string
    bool GetChunkData(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void BGSMod_Template_Items_Load(TESFile* file);                            // loads an object template chunk
};

extern __declspec(thread) uint32_t etMemContextS;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf005();
    virtual void vf006();
    virtual void InitializeData();
    virtual void ClearData();                                     // slot 8
    virtual bool Load(TESFile* file);                             // slot 9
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
    virtual void LoadBoundData(TESFile* file);
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf032();
    virtual void vf033();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void LoadForm(TESFile* file);                            // loads the record header
    void TESForm_SetInitialized(bool initialized);                         // sets the initialized flag (0x8)
    void LoadVMData(TESFile* file);                            // loads VMAD
    void LoadSoundTagComponent(TESFile* file);                            // loads STCP
    void LoadData(TESFile* file, void* data, uint16_t size); // copies the chunk into data
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);                           // looks a form up by its form ID



class TESTexture
{
public:
    virtual ~TESTexture();
    void TESTexture_LoadTextureChunk(TESFile* file);                            // loads a texture path

    BSFixedString m_textureName;    // 08
};

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void fn05();
    virtual void fn06();
    virtual void GetFullNameLength();
    virtual const char* GetFullName();                           // slot 8
    void TESFullName_LoadFullNameChunk(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: modding community (BSSimpleList)
template <class T>
class BSSimpleList
{
public:
    struct Node
    {
        Node(T item) : m_item(item), m_next(0) {}
        void* operator new(size_t size) { return GetMemoryManager().Allocate(size, 0, false); }

        T m_item;       // 00
        Node* m_next;   // 08
    };

    __forceinline void PushBack(T item)
    {
        Node* last = &m_head;
        while (last->m_next)
            last = last->m_next;
        if (last->m_item)
            last->m_next = new Node(item);
        else
            last->m_item = item;
    }

    Node m_head;        // 00
};

// src: symbol map (TESCondition::Load)
class TESConditionItem;
class TESCondition
{
public:
    void Load(TESFile* file);

    TESConditionItem* m_head;       // 00
};


// src: symbol map (NiTLargeArray<TESForm*, NiTMallocInterface<TESForm*> >::Compact)
template <class T, class Allocator>
class NiTLargeArray
{
public:
    virtual ~NiTLargeArray();

    void Compact();

    T RemoveAt(uint32_t index)
    {
        T element = 0;
        if (index < m_size) {
            element = m_data[index];
            m_data[index] = 0;
            if (element)
                --m_count;
            if (index == m_size - 1)
                --m_size;
        }
        return element;
    }

    T* m_data;              // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
    uint32_t m_count;       // 18
    uint32_t m_growBy;      // 1c
};

// src: symbol map (NiFormArray)
class NiFormArray : public NiTLargeArray<TESForm*, NiTMallocInterface<TESForm*> >
{
public:
    int32_t GetIndexForForm(TESForm* form);
};

class BGSCameraPath;
class BGSCameraShot;

// src: symbol map (BGSCameraPathManager)
class BGSCameraPathManager
{
public:
    static BGSCameraPath* GetDefaultPath();
    NiFormArray* GetRootPathArray();
    void AddLoadedPath(BGSCameraPath* path);
};

extern BGSCameraPathManager* pCameraPathManager;                      // the camera path manager

// src: RTTI (BGSCameraPath)
class BGSCameraPath : public TESForm
{
public:
    virtual bool Load(TESFile* file);

    TESCondition m_conditions;              // 20 CTDA
    BSSimpleList<BGSCameraShot*> m_shots;   // 28 SNAM
    uint8_t m_flags;                        // 38 DATA
    NiFormArray* m_children;                // 40
    BGSCameraPath* m_parent;                // 48 ANAM
    BGSCameraPath* m_previous;              // 50 ANAM
};

// src: reasoned name (ANAM: parent and previous path form IDs)
union PathIDs { uint64_t all; struct { uint32_t parent; uint32_t previous; } id; };

// src: symbol map (BGSCameraPath::Load)
bool BGSCameraPath::Load(TESFile* apFile)
{
    if (apFile->GetTESForm() != 0x64)
        return false;
    if (this == BGSCameraPathManager::GetDefaultPath()) {
        NiFormArray* roots = pCameraPathManager->GetRootPathArray();
        const int32_t index = roots->GetIndexForForm(this);
        if (index != -1) {
            roots->RemoveAt(index);
            roots->Compact();
        }
    }
    LoadForm(apFile);
    ChunkID chunk = apFile->GetTESChunk();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(apFile);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.MemoryManager_AutoScrapBuffer_ctor_uint64(apFile->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            apFile->GetChunkData(editorID, apFile->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            LoadVMData(apFile);
            break;
        case CHUNK_DATA:
            LoadData(apFile, &m_flags, sizeof(m_flags));
            break;
        case CHUNK_CTDA:
            m_conditions.Load(apFile);
            break;
        case CHUNK_SNAM: {
            uint32_t itempint = 0;
            apFile->GetChunkData(&itempint, sizeof(itempint));
            BGSCameraShot* shot = (BGSCameraShot*)(uintptr_t)itempint;
            if (shot)
                m_shots.PushBack(shot);
            break;
        }
        case CHUNK_ANAM: {
            PathIDs ids;
            memset(&ids, 0, sizeof(ids));
            apFile->GetChunkData(&ids, sizeof(ids));
            m_parent = (BGSCameraPath*)(uintptr_t)ids.id.parent;
            m_previous = (BGSCameraPath*)(uintptr_t)ids.id.previous;
            pCameraPathManager->AddLoadedPath(this);
            break;
        }
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->BGSMod_Template_Items_Load(apFile);
            break;
        }
        case CHUNK_STCP:
            LoadSoundTagComponent(apFile);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(apFile);
            break;
        }
        if (!apFile->NextChunk())
            break;
        chunk = apFile->GetTESChunk();
    }
    return true;
}
}   // namespace ns_BGSCameraPath_Load

// @f4 0x14049fb80  shared/tesforms/gameplay/BGSCameraPath.cpp:291
namespace ns_BGSCameraPath_InitItemImpl {
class TESFile;

class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf05();
    virtual void vf06();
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
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf50();
    virtual void vf51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    TESFile *GetFile(int aiIndex) const;
    void SetInitialized(bool abInit);
    static void AddCompileIndex(unsigned int &aiID, TESFile *apFile);
    static TESForm *GetFormByNumericID(unsigned int aiSearchID);
    bool GetInitialized() const { return ((uiFormFlags >> 3) & 1) != 0; }

    TESFileArray* pSourceFiles;
    unsigned int uiFormFlags;
    unsigned int uiFormID;
    unsigned short usChangeFlags;
    unsigned char cFormType;
    unsigned char cSubTypeID;
};

class TESCondition {
public:
    void InitItem(TESForm *apOwner);
    TESConditionItem* pHead;
};

class BGSCameraShot : public TESForm {};

typedef BSSimpleList<BGSCameraShot *> ShotListT;
extern void BSSimpleList_BGSCameraShot_Remove(ShotListT *self, BGSCameraShot *const &item, void *apDeallocateFn, void *apArg);
extern void BSSimpleList_BGSCameraShot_RemoveAll(ShotListT *self, void *apDeallocateFn, void *apArg);

extern unsigned int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem, bool abAlignmentRequired);
static __forceinline MemoryManager *GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
}

class BGSCameraPath : public TESForm {
public:
    virtual void InitItemImpl();

    TESCondition Conditions;
    ShotListT ShotList;
};

// src: PC_PDB_2019 0x14049fb80
void BGSCameraPath::InitItemImpl() {
    if (GetInitialized())
        return;
    Conditions.InitItem(this);
    ShotListT *pnode = &ShotList;
    ShotListT *pprev = 0;
    while (pnode && (pnode->m_pkNext || pnode->m_item)) {
        unsigned int tempint = static_cast<unsigned int>(reinterpret_cast<unsigned __int64>(pnode->m_item));
        AddCompileIndex(tempint, GetFile(-1));
        BGSCameraShot *pshot = dynamic_cast<BGSCameraShot *>(GetFormByNumericID(tempint));
        if (!pshot) {
            if (pprev) {
                BSSimpleList_BGSCameraShot_Remove(pprev, pnode->m_item, 0, 0);
                pnode = pprev->m_pkNext;
            } else {
                ShotListT *pnext = pnode->m_pkNext;
                if (pnext) {
                    pnode->m_pkNext = pnext->m_pkNext;
                    pnode->m_item = pnext->m_item;
                    pnext->m_pkNext = 0;
                    BSSimpleList_BGSCameraShot_RemoveAll(pnext, 0, 0);
                    MemoryManager_Deallocate(GetMemoryManager(), pnext, false);
                } else {
                    pnode->m_item = 0;
                }
            }
            GetFormEditorIDLength();
        } else {
            pnode->m_item = pshot;
            pprev = pnode;
            pnode = pnode->m_pkNext;
        }
    }
    SetInitialized(true);
}
}   // namespace ns_BGSCameraPath_InitItemImpl

// @f4 0x1404a0100  shared/tesforms/gameplay/BGSCameraPath.cpp:523
namespace ns_BGSCameraPath_CheckParents {
class TESForm {
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Reserved5();
    virtual void Reserved6();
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
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetDebugName(char *text, unsigned size);
    char formState[0x18];
};
class NiFormArray {
public:
    virtual ~NiFormArray();
    TESForm **data;
    unsigned capacity, size, count;
    TESForm * GetAt(unsigned i) const { return data[i]; }
};
class BGSCameraPath : public TESForm {
public:
    char pathState[0x20];
    NiFormArray *pChildPaths;
    BGSCameraPath *pParentPath;
    BGSCameraPath *pPrevPath;
    bool CheckParents(NiFormArray *apParentArray);
};
extern unsigned NiFormArray_GetIndexForForm(NiFormArray const *self, TESForm *apForm);
extern void NiTLargeArray_TESForm_NiTMallocInterface_TESForm_Compact(void *self);

// src: PC_PDB_2019 0x1404a0100
bool BGSCameraPath::CheckParents(NiFormArray *apParentArray) {
  if (!apParentArray)
    return false;
  bool bOK = true;
  char tempstring[512];
  if (pParentPath && pParentPath->pChildPaths != apParentArray) {
    GetDebugName(tempstring, sizeof(tempstring));
    bOK = false;
  }
  unsigned index = NiFormArray_GetIndexForForm(apParentArray, this);
  if (index == ~0u) {
    GetDebugName(tempstring, sizeof(tempstring));
    bOK = false;
  }
  if (pPrevPath && (index == 0 || apParentArray->GetAt(index - 1) != pPrevPath)) {
    GetDebugName(tempstring, sizeof(tempstring));
    pPrevPath = index == 0 ? 0 : static_cast<BGSCameraPath *>(apParentArray->GetAt(index - 1));
    bOK = false;
  }
  if (pChildPaths) {
    NiTLargeArray_TESForm_NiTMallocInterface_TESForm_Compact(pChildPaths);
    const unsigned size = pChildPaths->size;
    for (unsigned i = 0; i < size; ++i) {
      BGSCameraPath *child = dynamic_cast<BGSCameraPath *>(pChildPaths->GetAt(i));
      if (child && !child->CheckParents(pChildPaths))
        bOK = false;
    }
  }
  return bOK;
}
}   // namespace ns_BGSCameraPath_CheckParents

// @f4 0x1404a0280  shared/tesforms/gameplay/BGSCameraPath.cpp:586
namespace ns_BGSCameraPath_CreateChildArray {
extern __declspec(thread) int32_t etMemContextS;

struct AllocContext
{
	AllocContext(int32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = saved; }

	int32_t saved;
};

class MemoryManager  // src: RTTI
{
public:
	void MemoryManager_UpdateInitState(int32_t* a_state);  // initialize
	void* Allocate(size_t a_size, uint32_t a_alignment, bool a_aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

struct FormArrayStorage
{
	FormArrayStorage()
	{
		unk08 = 0;
		size = 0;
		data = 0;
		growBy = 1;
	}

	void*    data;    // 00
	void*    unk08;   // 08
	uint32_t size;    // 10
	uint32_t growBy;  // 14
};

class NiFormArray : public FormArrayStorage  // src: RTTI
{
public:

	virtual void Unk00();

	static void* operator new(size_t a_size)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
		return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
	}
	static void operator delete(void* a_memory);
};

class BGSCameraPath
{
public:
	NiFormArray* BGSCameraPath_CreateChildArray();

	uint8_t      unk00[0x40];
	NiFormArray* pChildPaths;  // 40
};

NiFormArray* BGSCameraPath::BGSCameraPath_CreateChildArray()
{
	AllocContext context(7);
	NiFormArray* result = pChildPaths;
	if (!result) {
		result = new NiFormArray();
		pChildPaths = result;
	}
	context.Restore();
	return result;
}
}   // namespace ns_BGSCameraPath_CreateChildArray

// @f4 0x1404a0340  shared/tesforms/gameplay/BGSCameraPath.cpp:595
struct RecordFlags
{
    bool : 7;
    bool highFlag : 1;
};

bool BGSCameraPath_GetAllowNoShots(const void* record)
{
    const char* data = static_cast<const char*>(record);
    const RecordFlags* flags = reinterpret_cast<const RecordFlags*>(data + 0x38);
    return flags->highFlag;
}

// @f4 0x1404a0350  shared/tesforms/gameplay/BGSCameraPath.cpp:605
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt38Mask80(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[56] |= 0x80;
    } else {
        fields[56] &= ~0x80;
    }
}

// @f4 0x1404a0370  shared/tesforms/gameplay/BGSCameraPath.cpp:615
namespace ns_BGSCameraPath_GetRandomPaths {
struct BGSCameraPath
{
	char pad00[0x38];
	unsigned char ucLow : 6;
	unsigned char ucField : 1;
    bool GetRandomPaths() const;
};

bool BGSCameraPath::GetRandomPaths() const
{
	return ucField;
}
}   // namespace ns_BGSCameraPath_GetRandomPaths

// @f4 0x1404a0380  shared/tesforms/gameplay/BGSCameraPath.cpp:625
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt38Mask40(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[56] |= 0x40;
    } else {
        fields[56] &= ~0x40;
    }
}

// @f4 0x1404a03a0  shared/tesforms/gameplay/BGSCameraPath.cpp:635
namespace ns_BGSCameraPath_GetZoomDefault {
struct BGSCameraPath {
    uint8_t unk00[0x38];
    uint8_t data;
    bool GetZoomDefault();
};

// True when neither of the two low flag bits is set.
bool BGSCameraPath::GetZoomDefault()
{
    return !(data & 1) && !(data & 2);
}
}   // namespace ns_BGSCameraPath_GetZoomDefault

// @f4 0x1404a03c0  shared/tesforms/gameplay/BGSCameraPath.cpp:644
// Clears two flag bits in a byte field. // src: reasoned name

void BGSCameraPath_SetZoomDefault(void* self)
{
    ((fields::BGSCameraPath *)self)->data_cFlags &= 0xfc;
}

// @f4 0x1404a03d0  shared/tesforms/gameplay/BGSCameraPath.cpp:652
namespace ns_BGSCameraPath_GetZoomDisable {
struct BGSCameraPath
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char cFormType;
    unsigned char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
    unsigned char unk1e;
    unsigned char unk1f;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    unsigned char unk24;
    unsigned char unk25;
    unsigned char unk26;
    unsigned char unk27;
    unsigned char unk28;
    unsigned char unk29;
    unsigned char unk2a;
    unsigned char unk2b;
    unsigned char unk2c;
    unsigned char unk2d;
    unsigned char unk2e;
    unsigned char unk2f;
    unsigned char unk30;
    unsigned char unk31;
    unsigned char unk32;
    unsigned char unk33;
    unsigned char unk34;
    unsigned char unk35;
    unsigned char unk36;
    unsigned char unk37;
    bool flag : 1;
    bool GetZoomDisable() const;
};
bool BGSCameraPath::GetZoomDisable() const
{
    return flag;
}
}   // namespace ns_BGSCameraPath_GetZoomDisable

// @f4 0x1404a03e0  shared/tesforms/gameplay/BGSCameraPath.cpp:661
// Reasoned: two flags in the byte at 0x38: sets bit 0, clears bit 1.
struct BGSCameraPath_SetZoomDisable_Object
{
    void BGSCameraPath_SetZoomDisable();

    uint8_t unk00[0x38];
    uint8_t enabled : 1; // 0x38
    uint8_t pending : 1;
    uint8_t unkHigh : 6;
};

void BGSCameraPath_SetZoomDisable_Object::BGSCameraPath_SetZoomDisable()
{
    enabled = 1;
    pending = 0;
}

// @f4 0x1404a0400  shared/tesforms/gameplay/BGSCameraPath.cpp:669
namespace ns_BGSCameraPath_GetZoomShotList {
struct BGSCameraPath
{
	char pad00[0x38];
	unsigned char ucLow : 1;
	unsigned char ucField : 1;
    bool GetZoomShotList() const;
};

bool BGSCameraPath::GetZoomShotList() const
{
	return ucField;
}
}   // namespace ns_BGSCameraPath_GetZoomShotList

// @f4 0x1404a0410  shared/tesforms/gameplay/BGSCameraPath.cpp:678
struct Record
{
    unsigned __int64 field00, field08, field10, field18, field20, field28, field30;
    unsigned char flags;
};

// src: reasoned - clears flag bit zero and sets flag bit one.
void SetSecondAndClearFirstFlag(Record* record)
{
    record->flags &= 0xfe;
    record->flags |= 2;
}

// @f4 0x1404a06e0  shared/tesforms/gameplay/BGSCameraPath.cpp:878
namespace ns_BGSCameraPath_GetChildByIndex {

TESForm* NiFormArray_GetFormAt(void* p);

class NiFormArray;
struct BGSCameraPath
{
    char pad[0x40];
    NiFormArray* pChildPaths;

    BGSCameraPath* BGSCameraPath_GetChildByIndex();
};

BGSCameraPath* BGSCameraPath::BGSCameraPath_GetChildByIndex()
{
    if (pChildPaths)
        return dynamic_cast<BGSCameraPath*>(NiFormArray_GetFormAt(pChildPaths));
    return 0;
}
}   // namespace ns_BGSCameraPath_GetChildByIndex

// @f4 0x1404a0750  shared/tesforms/gameplay/BGSCameraPath.cpp:907
namespace ns_BGSCameraPath_InsertChildAtIndex {
// src: PC_PDB_2019 0x1404a0750 (Shared/TESForms/Gameplay/BGSCameraPath.cpp)
// BGSCameraPath::InsertChildAtIndex: links a child camera path into this path's child list at the given index
// (-1 appends), creating the list on first use and fixing up the parent and previous-path links.

extern char MemoryManager_Instance_cbuffer[];          // MemoryManager storage (cbuffer)
extern unsigned int MemoryManager_Instance_uiinitFence;    // its initialisation fence (uiinitFence)

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

// src: PC_PDB_2019 (NiFormArray : NiTLargePrimitiveArray<TESForm*>)
class NiFormArray
{
public:
    NiFormArray(unsigned int auiMaxSize = 0, unsigned int auiGrowBy = 1)
    {
        m_uiMaxSize = auiMaxSize;
        m_uiGrowBy = auiGrowBy;
        m_uiSize = 0;
        m_uiESize = 0;
        m_pBase = 0;
    }
    virtual ~NiFormArray();

    static void* operator new(unsigned __int64 auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory);

    unsigned int GetSize() const { return m_uiSize; }
    TESForm* GetFormAt(unsigned int auiIndex) const;
    void InsertFormAt(unsigned int auiIndex, TESForm* apForm);

    TESForm** m_pBase;           // 08
    unsigned int m_uiMaxSize;    // 10
    unsigned int m_uiSize;       // 14
    unsigned int m_uiESize;      // 18
    unsigned int m_uiGrowBy;     // 1C
};

class BGSCameraShot;


// src: PC_PDB_2019 (BGSCameraPath, 88 bytes)
class BGSCameraPath : public TESForm
{
public:
    BGSCameraPath* GetChildAt(unsigned int auiIndex) const
    {
        BGSCameraPath* pChild = 0;
        if (pChildPaths)
            pChild = dynamic_cast<BGSCameraPath*>(pChildPaths->GetFormAt(auiIndex));
        return pChild;
    }

    void InsertChildAtIndex(unsigned int aiIndex, BGSCameraPath* apNewChild);

    TESCondition Conditions;                 // 20
    BSSimpleList<BGSCameraShot*> ShotList;   // 28
    PATH_DATA data;                          // 38
    NiFormArray* pChildPaths;                // 40
    BGSCameraPath* pParentPath;              // 48
    BGSCameraPath* pPrevPath;                // 50
};

void BGSCameraPath::InsertChildAtIndex(unsigned int aiIndex, BGSCameraPath* apNewChild)
{
    if (!apNewChild)
        return;

    if (!pChildPaths)
        pChildPaths = new NiFormArray;

    if (aiIndex == -1)
        aiIndex = pChildPaths->GetSize() + 1;

    apNewChild->pParentPath = this;
    if (aiIndex)
        apNewChild->pPrevPath = GetChildAt(aiIndex - 1);
    else
        apNewChild->pPrevPath = 0;

    BGSCameraPath* pNext = GetChildAt(aiIndex);
    if (pNext)
        pNext->pPrevPath = apNewChild;

    pChildPaths->InsertFormAt(aiIndex, apNewChild);
}
}   // namespace ns_BGSCameraPath_InsertChildAtIndex

// @f4 0x1404a0890  shared/tesforms/gameplay/BGSCameraPath.cpp:941
namespace ns_BGSCameraPath_InsertChildAfterPath {
struct ItemList;
struct Item;
struct Entry;

int NiFormArray_GetIndexForForm(ItemList* list, Item* item);

struct BGSCameraPath
{
    uint8_t unk00[0x40];
    ItemList* pChildPaths;  // 0x40

    int IndexOf(Item* item) const
    {
        int index = -1;
        if (pChildPaths)
            index = NiFormArray_GetIndexForForm(pChildPaths, item);
        return index;
    }

    void BGSCameraPath_InsertChildAtIndex(int position, Entry* entry);
    void BGSCameraPath_InsertChildAfterPath(Item* after, Entry* entry);
};

// Inserts the entry just after the given item (at the front when there is none).
void BGSCameraPath::BGSCameraPath_InsertChildAfterPath(Item* apPrevPath, Entry* apNewChild)
{
    if (apNewChild)
    {
        int position = 0;
        if (apPrevPath)
        {
            position = IndexOf(apPrevPath);
            if (position != -1)
                ++position;
        }
        BGSCameraPath_InsertChildAtIndex(position, apNewChild);
    }
}
}   // namespace ns_BGSCameraPath_InsertChildAfterPath

// @f4 0x1404a08f0  shared/tesforms/gameplay/BGSCameraPath.cpp:962
namespace ns_BGSCameraPath_RemoveChildAtIndex {
extern "C" void* NiFormArray_GetFormAt(void* self, uint32_t index);
extern "C" void* RTDynamicCast(void* obj, void* typeInfo, void* srcType, void* targetType, int flags);
extern "C" void NiTLargeArray_TESForm_NiTMallocInterface_TESForm_Compact(void* self);
extern "C" void* BGSCameraPath_RTTI_Type_Descriptor;
extern "C" void* TESForm_RTTI_Type_Descriptor;

class NiFormArray;
struct BGSCameraPath {
    uint8_t unk00[0x40];
    void* pChildPaths;
};

struct Array {
    uint8_t unk00[8];
    void** data;
    uint32_t capacity;
    uint32_t size;
    uint32_t unk18;
};

struct CameraPath {
    uint8_t unk00[0x50];
    void* unk50;
};

extern "C" void BGSCameraPath_RemoveChildAtIndex(BGSCameraPath* self, uint32_t aiIndex)
{
    void* arr = self->pChildPaths;
    if (arr == nullptr) {
        return;
    }

    void* obj1 = NiFormArray_GetFormAt(arr, aiIndex + 1);
    CameraPath* path1 = static_cast<CameraPath*>(
        RTDynamicCast(obj1, nullptr, &TESForm_RTTI_Type_Descriptor, &BGSCameraPath_RTTI_Type_Descriptor, 0));

    void* arr2 = self->pChildPaths;
    void* obj2 = nullptr;
    void* path2raw = nullptr;
    if (arr2 != nullptr) {
        obj2 = NiFormArray_GetFormAt(arr2, aiIndex - 1);
        path2raw = RTDynamicCast(obj2, nullptr, &TESForm_RTTI_Type_Descriptor, &BGSCameraPath_RTTI_Type_Descriptor, 0);
    }
    CameraPath* path2 = static_cast<CameraPath*>(path2raw);

    if (path1 != nullptr) {
        path1->unk50 = path2;
    }

    Array* a = static_cast<Array*>(self->pChildPaths);
    if (aiIndex < a->size) {
        void* old = a->data[aiIndex];
        a->data[aiIndex] = nullptr;
        if (old != nullptr) {
            a->unk18--;
        }
        uint32_t newSize = a->size - 1;
        if (aiIndex == newSize) {
            a->size = newSize;
        }
    }

    NiTLargeArray_TESForm_NiTMallocInterface_TESForm_Compact(self->pChildPaths);
}
}   // namespace ns_BGSCameraPath_RemoveChildAtIndex

// @f4 0x1404a09d0  shared/tesforms/gameplay/BGSCameraPath.cpp:983
uint64_t NiFormArray_GetIndexForForm(uint64_t);
uint64_t BGSCameraPath_RemoveChildAtIndex(uint64_t, uint32_t);

void BGSCameraPath_RemoveChild(uint64_t self, uint64_t apChild)
{
    if (!(apChild == 0)) {
        const uint64_t value131 = *reinterpret_cast<const uint64_t*>(self + 0x40);
        if (!(value131 == 0)) {
            const uint64_t callResult221 = NiFormArray_GetIndexForForm(value131);
            BGSCameraPath_RemoveChildAtIndex(self, static_cast<uint32_t>(callResult221));
        }
    }
}

// @f4 0x1404a0a10  shared/tesforms/gameplay/BGSCameraPath.cpp:999
namespace ns_BGSCameraPath_ContainsChild {
// src: reasoned name. True when the given camera path is this path or (recursively) one of the paths in its child
// list (+0x40; entries are TESForms cast to BGSCameraPath through RTTI).

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
};

class NiFormArray;
TESForm* NiFormArray_GetFormAt(NiFormArray* list, uint32_t index);   // GetAt (null past the end)

class NiFormArray
{
public:
    char unk00[0x14];
    uint32_t m_uiSize;   // 14
};

// src: RTTI (BGSCameraPath)
class BGSCameraPath : public TESForm
{
public:
    bool ContainsPath(BGSCameraPath* path);

    char unk08[0x40 - 0x08];
    NiFormArray* children;   // 40
};

bool BGSCameraPath::ContainsPath(BGSCameraPath* apChild)
{
    if (apChild) {
        if (apChild == this)
            return true;
        uint32_t count = 0;
        if (children)
            count = children->m_uiSize;
        for (uint32_t i = 0; i < count; i++) {
            BGSCameraPath* child = children ? dynamic_cast<BGSCameraPath*>(NiFormArray_GetFormAt(children, i)) : 0;
            if (child && child->ContainsPath(apChild))
                return true;
        }
        return false;
    }
    return false;
}
}   // namespace ns_BGSCameraPath_ContainsChild

// @f4 0x1404a0ae0  shared/tesforms/gameplay/BGSCameraPath.cpp:1030
namespace ns_BGSCameraPath_DetachFromParent {
class TESForm;
struct Parent;

// src: symbol map (?GetIndexForForm@NiFormArray@@QEAAHPEAVTESForm@@@Z)
class NiFormArray
{
public:
    int GetIndexForForm(TESForm* form);

    void* vptr;
    TESForm** data;     // 0x08
    uint32_t capacity;  // 0x10
    uint32_t size;      // 0x14
    uint32_t used;      // 0x18
};

struct Parent
{
    char pad00[0x40];
    NiFormArray* array; // 0x40
};

class TESForm
{
public:
    char pad00[0x48];
    Parent* parent;   // 0x48
    void* link;                 // 0x50
};

extern void* pCameraPathManager;
NiFormArray* BGSCameraPathManager_GetRootPathArray(void* owner);
void NiTLargeArray_TESForm_NiTMallocInterface_TESForm_Compact(NiFormArray* array);

void BGSCameraPath_DetachFromParent(TESForm* form)
{
    NiFormArray* array;
    if (form->parent)
        array = form->parent->array;
    else
        array = BGSCameraPathManager_GetRootPathArray(pCameraPathManager);
    if (array)
    {
        uint32_t index = array->GetIndexForForm(form);
        if (index != (uint32_t)-1)
        {
            if (index < array->size)
            {
                TESForm* old = array->data[index];
                array->data[index] = 0;
                if (old)
                    --array->used;
                if (index == array->size - 1)
                    --array->size;
            }
            NiTLargeArray_TESForm_NiTMallocInterface_TESForm_Compact(array);
            form->parent = 0;
            TESForm* entry = array->data[index];
            if (entry)
            {
                entry->link = form->link;
                form->link = 0;
            }
        }
    }
}
}   // namespace ns_BGSCameraPath_DetachFromParent

// @f4 0x1404a0ba0  shared/tesforms/gameplay/BGSCameraPath.cpp:687
namespace ns_BGSCameraPath_InsertShotAfter {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *) throw();
extern void *MemoryManager_Allocate(MemoryManager *, size_t, size_t, bool) throw();

static void ensureMemoryManager() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
}

template <class T> struct BSSimpleList {
  T item;
  BSSimpleList *next;
  BSSimpleList(T entry = 0) : item(entry), next(0) {}

  static void *operator new(size_t n) throw() {
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, n, 0, false);
  }
  BSSimpleList *nextNode() { return next; }
  bool atEnd() const { return !next && !item; }
};
struct Entry;
typedef BSSimpleList<Entry *> EntryList;
struct BGSCameraPath {
  char recordState[0x28];
  EntryList entries;
    void InsertShotAfter(Entry *item, Entry *after);
};
void BGSCameraPath::InsertShotAfter(Entry *apShot, Entry *apAfterShot) {
  if (!apShot)
    return;
  if (!apAfterShot) {
    EntryList *head = &entries;
    if (head->item) {
      ensureMemoryManager();
      EntryList *displaced = new EntryList(head->item);
      displaced->next = head->next;
      head->next = displaced;
      head->item = apShot;
    } else {
      head->item = apShot;
    }
    return;
  }
  EntryList *first = &entries;
  bool found = false;
  for (EntryList *node = first; node && !node->atEnd() && !found;
       node = node->next) {
    if (node->item == apAfterShot) {
      found = true;
      if (EntryList *head = node->nextNode()) {
        if (head->item) {
          ensureMemoryManager();
          EntryList *displaced = new EntryList(head->item);
          displaced->next = head->next;
          head->next = displaced;
          head->item = apShot;
        } else {
          head->item = apShot;
        }
      } else {
        EntryList *tail = node;
        while (tail->next)
          tail = tail->nextNode();
        if (tail->item) {
          ensureMemoryManager();
          tail->next = new EntryList(apShot);
        } else
          tail->item = apShot;
      }
    }
  }
  if (!found) {
    EntryList *head = first;
    if (head->item) {
      ensureMemoryManager();
      EntryList *displaced = new EntryList(head->item);
      displaced->next = head->next;
      head->next = displaced;
      head->item = apShot;
    } else {
      head->item = apShot;
    }
  }
}
}   // namespace ns_BGSCameraPath_InsertShotAfter

// @f4 0x1404a0ea0  shared/tesforms/gameplay/BGSCameraPath.cpp:769
namespace ns_BGSCameraPath_CheckShotConditions {
class BGSCameraPath;
class TESObjectREFR;
extern "C" bool TESCondition_IsTrue_TESObjectREFR(void* self, void* a, void* b);

struct Node {
    void* unk00;
    Node* next;
};

extern "C" bool BGSCameraPath_CheckShotConditions(BGSCameraPath* a, TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef, Node* apShotList)
{
    if (apShotList != nullptr) {
        do {
            if (apShotList->next == nullptr && apShotList->unk00 == nullptr) {
                break;
            }
            void* p = apShotList->unk00;
            if (p != nullptr) {
                if (TESCondition_IsTrue_TESObjectREFR(static_cast<uint8_t*>(p) + 0xa0, apActionRef, apTargetRef)) {
                    break;
                }
            }
            apShotList = apShotList->next;
        } while (apShotList != nullptr);
    }
    if (apShotList != nullptr && (apShotList->next != nullptr || apShotList->unk00 != nullptr)) {
        return true;
    }
    return false;
}
}   // namespace ns_BGSCameraPath_CheckShotConditions

// @f4 0x1404a0f40  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSCameraPath_lambda_ff519182_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSCameraPath_lambda_ff519182_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSCameraPath_lambda_ff519182_operator_call

// @f4 0x1404a0fd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSCameraPath_lambda_7a185656_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSCameraPath_lambda_7a185656_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSCameraPath_lambda_7a185656_operator_call

// @f4 0x1404a0ff0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSCameraPath_lambda_7a185656_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSCameraPath_lambda_7a185656_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSCameraPath_lambda_7a185656_helper_func_cdecl

// @f4 0x1404a1020  bscore/BSTScatterTable.h:342
bool BSTScatterTableKernel_GetAt_BGSCameraPath(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}

// @f4 0x1404a10c0  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSCameraPath_100_ctor {
class BGSCameraPath;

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
ConcreteFormFactory<BGSCameraPath, 100>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(100, this);
}
}   // namespace ns_ConcreteFormFactory_BGSCameraPath_100_ctor

// @f4 0x1404a10f0  gamebryo/corelibs/nimain/NiTLargeArray.inl:20
namespace ns_NiTLargeArray_TESForm_NiTMallocInterface_TESForm_ctor {

extern void* NiMalloc_uint64(size_t bytes);

template<class T, class Allocator>
class NiTLargeArray {
public:
    NiTLargeArray(uint32_t initialCapacity, uint32_t growBy);
    virtual ~NiTLargeArray();

private:
    T* entries;
    uint32_t capacity;
    uint32_t size;
    uint32_t occupied;
    uint32_t growth;
};

// src: RTTI identifies the TESForm pointer array specialization; initialization identifies its constructor.
template<>
NiTLargeArray<TESForm*, NiTMallocInterface<TESForm*> >::NiTLargeArray(
    uint32_t initialCapacity, uint32_t growBy)
    : capacity(initialCapacity), size(0), occupied(0), growth(growBy) {
    if (initialCapacity)
        entries = static_cast<TESForm**>(NiMalloc_uint64(sizeof(*entries) * initialCapacity));
    else
        entries = 0;
}
}   // namespace ns_NiTLargeArray_TESForm_NiTMallocInterface_TESForm_ctor

// @f4 0x1404a1140  gamebryo/corelibs/nimain/NiTLargeArray.inl:399
namespace ns_NiTLargePrimitiveArray_TESForm_ctor {
extern "C" void* NiTLargeArray_TESForm_NiTMallocInterface_TESForm_vftable;
extern "C" void* NiTLargePrimitiveArray_TESForm_vftable;
extern "C" void* NiMalloc_uint64(uint64_t size);

struct NiTLargePrimitiveArray {
    void* vtable;
    void* data;
    uint32_t count;
    uint32_t pad14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" NiTLargePrimitiveArray* NiTLargePrimitiveArray_TESForm_ctor(NiTLargePrimitiveArray* self, uint32_t uiMaxSize, uint32_t uiGrowBy)
{
    self->vtable = &NiTLargeArray_TESForm_NiTMallocInterface_TESForm_vftable;
    self->count = uiMaxSize;
    self->unk1c = uiGrowBy;
    self->unk18 = 0;
    self->pad14 = 0;
    if (uiMaxSize != 0) {
        self->data = NiMalloc_uint64(static_cast<uint64_t>(uiMaxSize) << 3);
    } else {
        self->data = nullptr;
    }
    self->vtable = &NiTLargePrimitiveArray_TESForm_vftable;
    return self;
}
}   // namespace ns_NiTLargePrimitiveArray_TESForm_ctor

// @f4 0x1404a11d0  bscore/BSSimpleList.inl:40
namespace ns_BSSimpleList_BGSCameraShot_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_BGSCameraShot_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_BGSCameraShot_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace ns_BSSimpleList_BGSCameraShot_dtor

// @f4 0x1404a1270  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSCameraPath_100_dtor {
class BGSCameraPath;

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
ConcreteFormFactory<BGSCameraPath, 100>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(100);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSCameraPath_100_dtor

// @f4 0x1404a1300
namespace ns_BSSimpleList_BGSCameraShot_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_BGSCameraShot_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls* BSSimpleList_BGSCameraShot_scalar_deleting_dtor(int flags);
};

Cls* Cls::BSSimpleList_BGSCameraShot_scalar_deleting_dtor(int flags)
{
    BSSimpleList_BGSCameraShot_RemoveAll(this, 0, 0);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSSimpleList_BGSCameraShot_scalar_deleting_dtor

// @f4 0x1404a1360
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSCameraPath_100_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSCameraPath;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSCameraPath, 100>* ConcreteFormFactory_BGSCameraPath_100_scalar_deleting_dtor(ConcreteFormFactory<BGSCameraPath, 100>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSCameraPath, 100>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSCameraPath_100_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404a13d0
namespace ns_NiTLargeArray_TESForm_NiTMallocInterface_TESForm_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t NiTLargeArray_TESForm_NiTMallocInterface_TESForm_vftable[];
void NiFree_NiMemoryDefines(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiTLargeArray_TESForm_NiTMallocInterface_TESForm_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[0] = NiTLargeArray_TESForm_NiTMallocInterface_TESForm_vftable;
    NiFree_NiMemoryDefines(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_NiTLargeArray_TESForm_NiTMallocInterface_TESForm_scalar_deleting_dtor

// @f4 0x1404a1440
namespace ns_NiTLargePrimitiveArray_TESForm_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t NiTLargeArray_TESForm_NiTMallocInterface_TESForm_vftable[];
void NiFree_NiMemoryDefines(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiTLargePrimitiveArray_TESForm_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[0] = NiTLargeArray_TESForm_NiTMallocInterface_TESForm_vftable;
    NiFree_NiMemoryDefines(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_NiTLargePrimitiveArray_TESForm_scalar_deleting_dtor

// @f4 0x1404a14b0
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSCameraPath_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSCameraPath_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSCameraPath_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x1404a1510
namespace ns_NiFormArray_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t NiTLargeArray_TESForm_NiTMallocInterface_TESForm_vftable[];
void NiFree_NiMemoryDefines(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiFormArray_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[0] = NiTLargeArray_TESForm_NiTMallocInterface_TESForm_vftable;
    NiFree_NiMemoryDefines(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_NiFormArray_scalar_deleting_dtor

// @f4 0x1404a1580  bscore/BSSimpleList.inl:93
namespace ns_BSSimpleList_BGSCameraShot_AddHead {
struct ListItem;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// Allocates from the game heap, setting the heap up first if needed.
inline void* GameHeapAlloc(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Singly linked list node (BSSimpleList).
struct ListNode
{
    ListNode(ListItem* value) : item(value), next(0) {}

    ListItem* item;
    ListNode* next;  // 0x08
};

// Optional node factory: builds a node holding item.
typedef ListNode* (*NodeFactory)(ListItem* item, void* context);

// BSSimpleList<ListItem*> push_front: the head node is embedded, so the old head moves into a new second node.
void BSSimpleList_BGSCameraShot_AddHead(ListNode* list, ListItem* const* item, NodeFactory apAllocateFn, void* apArg)
{
    if (*item)
    {
        if (!list->item)
        {
            list->item = *item;
        }
        else
        {
            ListNode* node;
            if (apAllocateFn)
                node = apAllocateFn(list->item, apArg);
            else
            {
                void* memory = GameHeapAlloc(sizeof(ListNode));
                node = memory ? new (memory) ListNode(list->item) : 0;
            }
            node->next = list->next;
            list->next = node;
            list->item = *item;
        }
    }
}
}   // namespace ns_BSSimpleList_BGSCameraShot_AddHead

// @f4 0x1404a1620  bscore/BSSimpleList.inl:237
namespace ns_BSSimpleList_BGSCameraShot_AddTail {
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

    void BSSimpleList_BGSCameraShot_AddTail(void* const& value, ListNode* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode::BSSimpleList_BGSCameraShot_AddTail(void* const& value, ListNode* (*apAllocateFn)(void* value, void* apArg), void* apArg)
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
}   // namespace ns_BSSimpleList_BGSCameraShot_AddTail

// @f4 0x1404a16f0  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSCameraPath_100_Create {
// The shared memory manager and its initialisation state.  src: shared header note
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" int32_t MemoryManager_Instance_uiinitFence;

extern "C" uint8_t BGSCameraPath_vftable[];  // src: RTTI - BGSCameraPath vtable
extern "C" void MemoryManager_UpdateInitState(void* heap, int32_t* state);
extern "C" void TESForm_ctor(void* form);
extern "C" void TESCondition_ctor(void* subobject);

// A camera path form: the form header, a subobject at +0x20 and the path data.
// src: RTTI (??_7BGSCameraPath@@6B@)
class BGSCameraShot;
class NiFormArray;
struct BGSCameraPath
{
    void* m_pVtable;           // 0x00
    uint8_t m_auGap08[0x12];   // 0x08
    uint8_t m_uFormType;       // 0x1a
    uint8_t m_auGap1b[0x05];   // 0x1b
    TESConditionItem* m_pSubobject20;      // 0x20
    BGSCameraShot* m_pField28;          // 0x28
    void* m_pField30;          // 0x30
    uint8_t m_uField38;        // 0x38
    uint8_t m_auGap39[0x07];   // 0x39
    NiFormArray* m_pField40;          // 0x40
    BGSCameraPath* m_pField48;          // 0x48
    BGSCameraPath* m_pField50;          // 0x50
};

// Allocates and constructs a camera path form, or returns NULL.
// src: RTTI (??_7BGSCameraPath@@6B@)
BGSCameraPath* ConcreteFormFactory_BGSCameraPath_100_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    BGSCameraPath* path = (BGSCameraPath*)((MemoryManager*)MemoryManager_Instance_cbuffer)->Allocate(0x58, 0, false);

    if (path != NULL)
    {
        TESForm_ctor(path);
        path->m_pVtable = BGSCameraPath_vftable;
        TESCondition_ctor(&path->m_pSubobject20);
        path->m_pField28 = NULL;
        path->m_pField30 = NULL;
        path->m_pField40 = NULL;
        path->m_uField38 = 0;
        path->m_pField48 = NULL;
        path->m_pField50 = NULL;
        path->m_uFormType = 0x64;
        return path;
    }

    return NULL;
}
}   // namespace ns_ConcreteFormFactory_BGSCameraPath_100_Create

// @f4 0x1404a1790  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BGSCameraPath_2 {
struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

HashNode* BSTScatterTableKernel_GetAt_BGSCameraPath_2(HashTable* table, HashNode* apTable, uint32_t aHashValue, KeyReference* aKey)
{
    HashNode* found = NULL;
    if (apTable != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & aHashValue;
        HashNode* node = &apTable[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = aKey->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSCameraPath_2

// @f4 0x1404a17f0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_TESForm_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_TESForm_BSTScatterTableHeapAllocator(HashTable *table, const void **aKey, uint64_t *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *aValue = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_TESForm_BSTScatterTableHeapAllocator

// @f4 0x1404a18c0  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSCameraPath_100_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSCameraPath factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSCameraPathFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x64);
}
}   // namespace ns_ConcreteFormFactory_BGSCameraPath_100_GetFormID

// @f4 0x1404a18d0  shared/formcomponents/TESForm.h:215
class BGSCameraPathFactory
{
public:
    virtual ~BGSCameraPathFactory();
    virtual const char* ConcreteFormFactory_BGSCameraPath_100_GetFormName() const;

private:
    const char* formName;
};

const char* BGSCameraPathFactory::ConcreteFormFactory_BGSCameraPath_100_GetFormName() const
{
    return formName;
}

// @f4 0x1404a18e0  bscore/BSSimpleList.inl:80
// Returns the object itself.
void* BSSimpleList_BGSCameraShot_GetItem(void* self) { return self; }

// @f4 0x1404a18f0  bscore/BSSimpleList.inl:86
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSSimpleList_BGSCameraShot_GetNext(UnkObject* self) {
    return self->unk08;
}

// @f4 0x1404a1900  shared/tesforms/gameplay/BGSCameraPath.h:95
namespace ns_BGSCameraPath_GetParentPath {
struct BGSCameraPath {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t Conditions;
    uint64_t ShotList_m_item;
    uint64_t ShotList_m_pkNext;
    uint64_t unk38;
    uint64_t pChildPaths;
    BGSCameraPath* pParentPath;
    BGSCameraPath* GetParentPath();
};

BGSCameraPath* BGSCameraPath::GetParentPath() {
    return pParentPath;
}
}   // namespace ns_BGSCameraPath_GetParentPath

// @f4 0x1404a1910  shared/tesforms/gameplay/BGSCameraPath.h:101
namespace ns_BGSCameraPath_GetPrevPath {
struct BGSCameraPath {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t Conditions;
    uint64_t ShotList_m_item;
    uint64_t ShotList_m_pkNext;
    uint64_t unk38;
    uint64_t pChildPaths;
    uint64_t pParentPath;
    BGSCameraPath* pPrevPath;
    BGSCameraPath* GetPrevPath();
};

BGSCameraPath* BGSCameraPath::GetPrevPath() {
    return pPrevPath;
}
}   // namespace ns_BGSCameraPath_GetPrevPath

// @f4 0x1404a1920  shared/tesforms/gameplay/BGSCameraPath.h:112
namespace ns_BGSCameraPath_GetShotList {
struct BGSCameraPath {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t Conditions;
    uint8_t unk28;
    void* GetShotList();
};

void* BGSCameraPath::GetShotList() {
    return &unk28;
}
}   // namespace ns_BGSCameraPath_GetShotList

// @f4 0x1404a1930  bscore/BSTScatterTable.h:215
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BGSCameraPath(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}

// @f4 0x1404a1950  bscore/BSSimpleList.inl:46

extern "C" bool BSSimpleList_BGSCameraShot_IsEmpty(TargetStruct* self)
{
    if (self->unk08 != 0 || self->unk00 != 0)
    {
        return false;
    }
    return true;
}

// @f4 0x1404a1970  bscore/BSSimpleList.inl:125
namespace ns_BSSimpleList_BGSCameraShot_Remove {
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

void BSSimpleList_BGSCameraShot_RemoveAll(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void BSSimpleList_BGSCameraShot_Remove(ListNode* list, void* const* item, NodeDeleter apDeallocateFn, void* apArg)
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
                BSSimpleList_BGSCameraShot_RemoveAll(second, 0);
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
            BSSimpleList_BGSCameraShot_RemoveAll(node, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
        }
    }
}
}   // namespace ns_BSSimpleList_BGSCameraShot_Remove

// @f4 0x1404a1aa0  bscore/BSSimpleList.inl:19
namespace ns_BSSimpleList_BGSCameraShot_RemoveAll {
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

void BSSimpleList_BGSCameraShot_RemoveAll(void** self, void (*apDeallocateFn)(void*, void*), void* apArg) {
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
                    BSSimpleList_BGSCameraShot_RemoveAll(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace ns_BSSimpleList_BGSCameraShot_RemoveAll

// @f4 0x1404a1b70  gamebryo/corelibs/nimain/NiTLargeArray.inl:226
struct Container {
    uint64_t unk00;
    void** data;
    uint32_t unk10;
    uint32_t count;
    uint32_t unk18;
};

extern "C" void* NiTLargeArray_TESForm_NiTMallocInterface_TESForm_RemoveAt(Container* self, uint32_t index)
{
    void** data = self->data;
    if (index >= self->count) {
        return nullptr;
    }
    void** item = &data[index];
    void* value = *item;
    *item = nullptr;
    if (value != nullptr) {
        self->unk18--;
    }
    uint32_t last = self->count - 1;
    if (index == last) {
        self->count = last;
    }
    return value;
}

// @f4 0x1404a1bb0  bscore/BSSimpleList.inl:190
namespace ns_BSSimpleList_BGSCameraShot_RemoveHead {
struct ListNode
{
    void* value;
    ListNode* next;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSSimpleList_BGSCameraShot_RemoveAll(ListNode* node, void* context, bool releaseValue);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

typedef void (*NodeDisposer)(ListNode*, void*);

inline void FreeNode(ListNode* node)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
}

void BSSimpleList_BGSCameraShot_RemoveHead(ListNode* head, NodeDisposer apDeallocateFn, void* apArg)
{
    ListNode* next = head->next;
    if (next)
    {
        head->next = next->next;
        head->value = next->value;
        next->next = 0;
        if (apDeallocateFn)
        {
            return apDeallocateFn(next, apArg);
        }

        BSSimpleList_BGSCameraShot_RemoveAll(next, 0, false);
        return FreeNode(next);
    }
    head->value = 0;
}
}   // namespace ns_BSSimpleList_BGSCameraShot_RemoveHead

// @f4 0x1429cf640  shared/tesforms/gameplay/BGSCameraPath.cpp:36
extern unsigned char sCameraPathFactory[];
void IFormFactory_RegisterFormFactory(unsigned char, void*);
void atexit_atonexit(void (*)());
void atexit_sCameraPathFactory();

void init_sCameraPathFactory()
{
    IFormFactory_RegisterFormFactory(0x64, sCameraPathFactory);
    atexit_atonexit(atexit_sCameraPathFactory);
}
