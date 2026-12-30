// Functions of shared/tesforms/gameplay/BGSFootstepSet in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include <new>
#include "TESForm.h"
#include <utility>
#include "Setting.h"
#include "shared/FormFactoryBase.h"
#include "MemoryManager.h"
#include "types/BGSFootstep.h"
#include "types/FORM.h"
#include "types/TESObjectCELL.h"

// @f4 0x1404aa850  shared/tesforms/gameplay/BGSFootstepSet.cpp:44
namespace ns_BGSFootstepSet_Load {
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's allocation context for the lifetime of the scope.
struct Unknown_ContextScope {
    explicit Unknown_ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~Unknown_ContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

// A plugin chunk type.  src: PC_PDB_2019 (CHUNK_ID)
enum CHUNK_ID {
    CHUNK_OBND = 0x444e424f,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414d56,
    CHUNK_OBTE = 0x4554424f,
    CHUNK_OBTL = 0x544c424f,
    CHUNK_OBML = 0x4c4d424f,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4e525450,
    CHUNK_DATA = 0x41544144,
    CHUNK_XCNT = 0x544e4358
};

// A form type.  src: PC_PDB_2019 (ENUM_FORM_ID); the footstep set value is read from the code.
enum ENUM_FORM_ID {
    Unknown_FootstepSetFormType = 0x73
};


// The thread-safe file map of a plugin file: a BSTHashMap<unsigned int, TESFile*>.  src: PC_PDB_2019 (48 bytes)
struct Unknown_FileMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    void* unk20;
    void* unk28;
};

// The plugin file being read.  src: PC_PDB_2019 TESFile, f4decomp_symbols.json (TESFile methods)
class BSFile;
class TESFile {
public:
    ENUM_FORM_ID GetTESForm();
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* apData, uint32_t auiSize);

    uint32_t m_lastError;
    TESFile* pThreadSafeParent;
    Unknown_FileMap ThreadSafeFileMap;
    void* spPageCache;
    BSFile* m_pLockedFile;
    BSFile* m_pFile;
    void* pFormUserDataBitArray;
    void* pFormVersionBitArray;
    void* pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
    char* m_pBuffer;
    uint32_t m_uiBufferAllocSize;
    uint32_t m_firstCellOffset;
    uint32_t m_currCellOffset;
    TESObjectCELL* m_pCurrCell;
    uint32_t m_currRefOffset;
    FORM m_currentform;
    uint32_t m_currentchunkID;
    uint32_t m_actualChunkSize;
};


namespace BGSMod {
namespace Template {
// src: f4decomp_symbols.json (BGSMod::Template::Items::Load)
class Items {
public:
    void Load(TESFile* apFile);
};
}
}

// A form read from a plugin.  src: PC_PDB_2019 TESForm, f4decomp_symbols.json (methods)
class TESForm {
public:
    virtual void Unk000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk028();
    virtual void Unk030();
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
    virtual void LoadObjectBound(TESFile* apFile);
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(TESFile* apFile);
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk190();
    virtual void Unk198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID(const char* apEditorID);
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual BGSMod::Template::Items* GetObjectTemplate();

    void LoadForm(TESFile* apFile);
    void SetInitialized(bool abInit);
    void LoadVMData(TESFile* apFile) const;
    void LoadSoundTagComponent(TESFile* apFile);

    uint64_t SourceFiles_pArray;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};


// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, const Unknown_Functor& functor, uint32_t capacity, uint32_t newSize, uint32_t itemSize);


// A BSTArray<BGSFootstep*, BSTArrayHeapAllocator>.  src: PC_PDB_2019 (BSTArray layout)
struct Unknown_FootstepArray {
    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void SetAllocSize(uint32_t newSize)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_SetAllocSize(&base, functor, allocator.capacity, newSize, sizeof(BGSFootstep*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    }

    void Add(BGSFootstep* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BGSFootstep*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            BGSFootstep** slot = static_cast<BGSFootstep**>(allocator.data) + index;
            if (slot) {
                new (slot) BGSFootstep*(item);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A set of footstep forms, one list per step type.  src: PC_PDB_2019 BGSFootstepSet
class BGSFootstepSet : public TESForm {
public:
    bool Load(TESFile* apFile);

    Unknown_FootstepArray EntriesA[5];
};

// Reads the footstep set: the common form chunks, the step counts and the footstep form IDs.
// src: PC_PDB_2019 0x1404aa850
bool BGSFootstepSet::Load(TESFile* apFile)
{
    uint32_t uistepCountsA[5] = {0};
    if (apFile && apFile->GetTESForm() == Unknown_FootstepSetFormType) {
        LoadForm(apFile);
        for (CHUNK_ID eChunk = apFile->GetTESChunk(); eChunk; eChunk = apFile->GetTESChunk()) {
            switch (eChunk) {
            case CHUNK_EDID: {
                Unknown_ContextScope scope(0x62);
                MemoryManager::AutoScrapBuffer buffer(apFile->m_actualChunkSize, 8);
                char* pEditorID = static_cast<char*>(buffer.pPtr);
                apFile->GetChunkData(pEditorID, apFile->m_actualChunkSize);
                SetFormEditorID(pEditorID);
                break;
            }
            case CHUNK_VMAD:
                LoadVMData(apFile);
                break;
            case CHUNK_OBND:
                LoadObjectBound(apFile);
                break;
            case CHUNK_OBTE:
            case CHUNK_OBTL:
            case CHUNK_OBML: {
                BGSMod::Template::Items* pItems = GetObjectTemplate();
                if (pItems) {
                    pItems->Load(apFile);
                }
                break;
            }
            case CHUNK_STCP:
                LoadSoundTagComponent(apFile);
                break;
            case CHUNK_PTRN:
                LoadPreviewTransform(apFile);
                break;
            case CHUNK_XCNT:
                if (apFile->m_actualChunkSize == sizeof(uistepCountsA)) {
                    apFile->GetChunkData(uistepCountsA, sizeof(uistepCountsA));
                }
                break;
            case CHUNK_DATA: {
                uint32_t uiSize = apFile->m_actualChunkSize;
                if (uiSize) {
                    uint32_t uiCount = uiSize / sizeof(uint32_t);
                    MemoryManager::AutoScrapBuffer buffer(uiSize, 8);
                    uint32_t* buf = static_cast<uint32_t*>(buffer.pPtr);
                    apFile->GetChunkData(buf, uiCount * sizeof(uint32_t));
                    for (uint32_t i = 0; i < 5; ++i) {
                        EntriesA[i].Clear();
                        EntriesA[i].SetAllocSize(uistepCountsA[i]);
                        for (uint32_t j = 0; j < uistepCountsA[i]; ++j) {
                            BGSFootstep* pStep = reinterpret_cast<BGSFootstep*>(static_cast<uintptr_t>(buf[--uiCount]));
                            if (pStep) {
                                EntriesA[i].Add(pStep);
                            }
                        }
                    }
                }
                break;
            }
            }
            if (!apFile->NextChunk()) {
                break;
            }
        }
    }
    return true;
}
}   // namespace ns_BGSFootstepSet_Load

// @f4 0x1404aac10  shared/tesforms/gameplay/BGSFootstepSet.cpp:111
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSFootstepSet_InitItemImpl {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class BGSFootstepSet;
struct lambda_37a9c43331a83d894e0fd8b2f3d41a58;

void TESForm_SetInitialized(TESForm* apForm, bool abInitialized);              // TESForm::SetInitialized
TESFile* TESForm_GetFile(TESForm* apForm, int aiIndex);                 // TESForm::GetFile
void TESForm_AddCompileIndex(uint32_t& aruiFormID, TESFile* apFile);            // TESForm::AddCompileIndex
TESForm* TESForm_GetFormByNumericID(uint32_t auiFormID);                           // TESForm::GetFormByNumericID

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayAllocatorFunctor<Allocator> Functor;

    explicit BSTArray(uint32_t auiReserve) { InitialReserve(Functor(this), auiReserve, sizeof(T)); }
    ~BSTArray()
    {
        if (this->data)
        {
            this->Deallocate();
            size = 0;
        }
    }

    uint32_t Add(const T& arItem)
    {
        uint32_t idx = AddUninitialized(Functor(this), this->capacity, sizeof(T));
        if (idx != 0xFFFFFFFFu)
        {
            T* p = static_cast<T*>(this->data) + idx;
            if (p)
                *p = arItem;
        }
        return idx;
    }

    void Swap(BSTArray& arOther)
    {
        std::swap(size, arOther.size);
        std::swap(this->capacity, arOther.capacity);
        std::swap(this->data, arOther.data);
    }

    // ForEach<lambda_37a9c43331a83d894e0fd8b2f3d41a58> (0x1404aaee0)
    BSContainer::ForEachResult ForEach(const lambda_37a9c43331a83d894e0fd8b2f3d41a58& aFunctor);
};


// src: PC_PDB_2019 (BGSFootstepSet: a TESForm with five footstep arrays)
class BGSFootstepSet : public TESForm
{
public:
    virtual void InitItemImpl();

    BSTArray<BGSFootstep*, BSTArrayHeapAllocator> EntriesA[5];
};

// Closure passed to EntriesA[i].ForEach in InitItemImpl (0x1404aaee0).
struct lambda_37a9c43331a83d894e0fd8b2f3d41a58
{
    BSTArray<BGSFootstep*, BSTArrayHeapAllocator>& initArray;
    BGSFootstepSet* const pThis;
};

template <class T, class Allocator>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(const lambda_37a9c43331a83d894e0fd8b2f3d41a58& aFunctor)
{
    BGSFootstep** begin = static_cast<BGSFootstep**>(this->data);
    BGSFootstep** end = begin + this->size;
    for (BGSFootstep** it = begin; it != end; ++it)
    {
        BGSFootstep* entry = *it;
        uint32_t formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(entry));
        if (formID != 0 && aFunctor.pThis != 0)
        {
            TESFile* file = TESForm_GetFile(aFunctor.pThis, -1);
            TESForm_AddCompileIndex(formID, file);
            TESForm* form = TESForm_GetFormByNumericID(formID);
            entry = dynamic_cast<BGSFootstep*>(form);
            if (!entry)
                continue;
        }
        aFunctor.initArray.Add(entry);
    }
    return BSContainer::kContinue;
}

// src: PC_PDB_2019 0x1404aac10
void BGSFootstepSet::InitItemImpl()
{
    if (!static_cast<bool>((iFormFlags >> 3) & 1))
    {
        for (uint32_t i = 0; i < 5; ++i)
        {
            BSTArray<BGSFootstep*, BSTArrayHeapAllocator> initArray(EntriesA[i].size);
            const lambda_37a9c43331a83d894e0fd8b2f3d41a58 kResolve = { initArray, this };
            EntriesA[i].ForEach(kResolve);
            initArray.Swap(EntriesA[i]);
        }
        TESForm_SetInitialized(this, true);
    }
}
}   // namespace ns_BGSFootstepSet_InitItemImpl
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1404ab1f0  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_BGSFootstepSet_115_74_6_ctor {
// The constructor of ConcreteObjectFormFactory<BGSFootstepSet, 115, 74, 6>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 115 (0x73); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSFootstepSet;  // src: RTTI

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

template ConcreteObjectFormFactory<BGSFootstepSet, 115, 74, 6>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_BGSFootstepSet_115_74_6_ctor

// @f4 0x1404ab2c0
namespace ns_ConcreteObjectFormFactory_BGSFootstepSet_115_74_6_dtor {
// The destructor of ConcreteFormFactory<BGSFootstepSet, 115>: clears the factory slot of form type 115 (0x73), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSFootstepSet;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSFootstepSet_115_74_6_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSFootstepSet_115_74_6_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSFootstepSet, 115>::ConcreteObjectFormFactory_BGSFootstepSet_115_74_6_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSFootstepSet_115_74_6_dtor

// @f4 0x142b6ba00
namespace ns_atexit_sFootstepSetFactory {
// Destroys the global ConcreteFormFactory<BGSFootstepSet, 115>: clears the factory slot of form type 115 (0x73), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSFootstepSet;  // src: RTTI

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

// The global factory for BGSFootstepSet (form type 115).
extern ConcreteFormFactory<BGSFootstepSet, 115> sFootstepSetFactory;

// Destroys the global factory at shutdown.
void atexit_sFootstepSetFactory()
{
    sFootstepSetFactory.ConcreteFormFactory<BGSFootstepSet, 115>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sFootstepSetFactory
