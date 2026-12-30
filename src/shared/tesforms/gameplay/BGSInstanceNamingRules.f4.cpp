// Functions of shared/tesforms/gameplay/BGSInstanceNamingRules in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include <intrin.h>
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "shared/BSTIteratorBase.h"
#include "shared/FormFactoryBase.h"
#include "ENUM_FORM_ID.h"
#include "shared/BGSLocalizedString.h"
#include "IKeywordFormBase.h"
#include "types/BGSKeyword.h"
#include "types/FORM.h"
#include "types/TBO_InstanceData.h"
#include "types/BSFixedStringCS.h"
#include "types/BGSKeywordForm.h"

// @f4 0x1402d2810  shared/tesforms/gameplay/BGSInstanceNamingRules.cpp:83
namespace ns_BGSInstanceNamingRules_Load {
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
    CHUNK_UNAM = 0x4d414e55,
    CHUNK_VNAM = 0x4d414e56,
    CHUNK_WNAM = 0x4d414e57,
    CHUNK_XNAM = 0x4d414e58,
    CHUNK_YNAM = 0x4d414e59,
    CHUNK_KSIZ = 0x5a49534b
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
class TESObjectCELL;
class TESFile {
public:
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

// src: f4decomp_symbols.json (BSTArrayBase::SetAllocSize)
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newCapacity, uint32_t itemSize);

// The localized text of a rule.  src: PC_PDB_2019 BGSLocalizedString
class Unknown_Name {
public:
    void* unk00;
};

// A keyword list component.  src: PC_PDB_2019 BGSKeywordForm, f4decomp_symbols.json (BGSKeywordForm::Load)
class BGSKeywordForm {
public:
    virtual ~BGSKeywordForm();

    void Load(TESFile* apFile);

    uint64_t unk08;
    uint64_t pKeywordsA;
    uint64_t unk18;
};

// One naming rule.  src: PC_PDB_2019 BGSInstanceNamingRules::RuleData
struct Unknown_Rule {
    Unknown_Name strText;
    BGSKeywordForm KeywordList;
    float fCompareVal;
    uint8_t ucPropertyBridgeArrayIndex;
    uint8_t ucOperator;
    uint16_t usIndex;
    bool bRevert;
};

// A BSTArray<BGSInstanceNamingRules::RuleData>.  src: PC_PDB_2019 BGSInstanceNamingRules::RuleSet
class Unknown_RuleSet {
public:
    Unknown_Rule& Last() { return static_cast<Unknown_Rule*>(allocator.data)[base.size - 1]; }

    // BSTArray<RuleData>::Add<TESFile&>: adds a rule read from the file.  src: f4decomp_symbols.json
    uint32_t BSTArray_Add_BGSInstanceNamingRules(TESFile& arFile);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The rules that build the names of weapon and armor instances.  src: PC_PDB_2019 BGSInstanceNamingRules
class BGSInstanceNamingRules : public TESForm {
public:
    bool Load(TESFile* apFile);

    ENUM_FORM_ID eType;
    Unknown_RuleSet pRuleSetA[10];
};

// Reads the naming rules: the common form chunks, the form type, then the rule sets and their rules.
// src: PC_PDB_2019 0x1402d2810
bool BGSInstanceNamingRules::Load(TESFile* apFile)
{
    LoadForm(apFile);
    SetInitialized(false);
    uint32_t uiRuleSetCount = 0;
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
        case CHUNK_UNAM: {
            uint32_t uint32IsGoodType = 0;
            apFile->GetChunkData(&uint32IsGoodType, sizeof(uint32IsGoodType));
            eType = static_cast<ENUM_FORM_ID>(uint32IsGoodType);
            break;
        }
        case CHUNK_VNAM: {
            uint32_t isize = 0;
            apFile->GetChunkData(&isize, sizeof(isize));
            if (uiRuleSetCount < 10) {
                Unknown_RuleSet& ruleSet = pRuleSetA[uiRuleSetCount++];
                Unknown_Functor functor;
                functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
                functor.allocator = &ruleSet.allocator;
                BSTArrayBase_SetAllocSize(&ruleSet.base, reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), ruleSet.allocator.capacity, isize, sizeof(Unknown_Rule));
                functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
            }
            break;
        }
        case CHUNK_WNAM:
            if (uiRuleSetCount) {
                pRuleSetA[uiRuleSetCount - 1].BSTArray_Add_BGSInstanceNamingRules(*apFile);
            }
            break;
        case CHUNK_KSIZ:
            if (uiRuleSetCount) {
                pRuleSetA[uiRuleSetCount - 1].Last().KeywordList.Load(apFile);
            }
            break;
        case CHUNK_XNAM:
            if (uiRuleSetCount) {
                Unknown_RuleSet& ruleSet = pRuleSetA[uiRuleSetCount - 1];
                if (apFile->m_actualChunkSize == 6) {
                    apFile->GetChunkData(&ruleSet.Last().fCompareVal, 6);
                }
            }
            break;
        case CHUNK_YNAM:
            if (uiRuleSetCount) {
                apFile->GetChunkData(&pRuleSetA[uiRuleSetCount - 1].Last().usIndex, sizeof(uint16_t));
            }
            break;
        }
        if (!apFile->NextChunk()) {
            break;
        }
    }
    return true;
}
}   // namespace ns_BGSInstanceNamingRules_Load

// @f4 0x1402d2e30  shared/tesforms/gameplay/BGSInstanceNamingRules.cpp:481
extern "C" __declspec(dllimport) int __stdcall DeleteFileA(const char *lpFileName);

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    T *current = ptr;
    if (current)
      current->release();
  }
  T *operator->() const { return ptr; }
  operator bool() const { return ptr != 0; }
};

namespace BSResource {
class Stream {
public:
  virtual ~Stream();
  virtual unsigned DoOpen();
  virtual void DoClose();
  long uiTotalSize;
  long flags;
  unsigned Open() {
    long previous;
    do {
      previous = flags;
    } while (_InterlockedCompareExchange(&flags, previous | 8, previous) != previous);
    return DoOpen();
  }
  void Close() {
    long previous;
    do {
      previous = flags;
    } while (_InterlockedCompareExchange(&flags, previous & ~14, previous) != previous);
    DoClose();
  }
  void release() {
    long value = flags, next, previous;
    do {
      previous = value;
      next = previous - 0x1000;
      value = _InterlockedCompareExchange(&flags, next, previous);
    } while (value != previous);
    if (!(next & 0xfffff000))
      delete this;
  }
};
typedef BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> StreamPtr;
}

extern int BSResource_GetOrCreateStream(const char *apNameText, BSResource::StreamPtr &arpResult, bool abWriteable, void *apOptionalStart);

class BGSInstanceNamingRules;
struct ExportVisitor {
  BSResource::StreamPtr *pStream;
};
extern int BGSInstanceNamingRules_lambda_24a47a5a_operator_call(ExportVisitor *self, const BGSInstanceNamingRules *apRules);

template <class T> struct ArrayIterator : BSTIteratorBase {
  T *current;
  ArrayIterator(T *p) : current(p) {}
  T &operator*() const { return *current; }
  bool operator!=(const ArrayIterator &rhs) const { return current != rhs.current; }
  void operator++() { ++current; }
};
template <class T, class Allocator> class BSTArrayT : public Allocator, public BSTArrayBase {
public:
  ArrayIterator<T> begin() {
    T *first = 0;
    if (size)
      first = static_cast<T *>(data);
    return first;
  }
  ArrayIterator<T> end() { return !size ? 0 : static_cast<T *>(data) + size; }
};

struct DataHandlerState {
  char state[0xe30];
  BSTArrayT<BGSInstanceNamingRules *, BSTArrayHeapAllocator> kNamingRulesA;
};
extern DataHandlerState *BSTSingletonSDMBase_pinstanceS_TESDataHandler;

class BGSInstanceNamingRules {
public:
  static void Export();
};

// src: PC_PDB_2019 0x1402d2e30
void BGSInstanceNamingRules::Export() {
  char pfilename[260];
  strcpy_s(pfilename, sizeof(pfilename), "INRExport.txt");
  DeleteFileA(pfilename);
  BSResource::StreamPtr spStream;
  BSResource_GetOrCreateStream(pfilename, spStream, true, 0);
  if (spStream) {
    if (spStream->Open() == 0) {
      ExportVisitor kVisitor = {&spStream};
      for (BGSInstanceNamingRules *pRules : BSTSingletonSDMBase_pinstanceS_TESDataHandler->kNamingRulesA) {
        if (pRules && !BGSInstanceNamingRules_lambda_24a47a5a_operator_call(&kVisitor, pRules))
          break;
      }
    }
    spStream->Close();
  }
}

// @f4 0x1402d4650  bscore/BSTArray.h:614
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BSTArray_ConditionalRemove_BGSInstanceNamingRules {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (function name and parameters)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and layout of the stand-in types; untouched ranges are gaps named by their offset)

template <class T> class BSScrapArray;

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}





// src: PDB 1.10.155 (class BGSInstanceNamingRules: base, member; the size, 0x130)
class BGSInstanceNamingRules : public TESForm
{
public:
    class RuleData
    {
    public:
        enum Operator
        {
            OP_GTE = 0,
            OP_GT = 1,
            OP_LTE = 2,
            OP_LT = 3,
            OP_EQ = 4,
            OP_COUNT = 5
        };

        Operator QOp() const { return Operator(ucOperator); }

        static const unsigned short usDefaultIndexVal;

        BGSLocalizedString strText;                    // 00
        BGSKeywordForm KeywordList;                    // 08
        float fCompareVal;                             // 28
        unsigned char ucPropertyBridgeArrayIndex;      // 2c
        unsigned char ucOperator;                      // 2d
        unsigned short usIndex;                        // 2e
        bool bRevert;                                  // 30
        uint8_t unknown031[0x7];
    };

    ENUM_FORM_ID eType;       // 20
    uint8_t unknown024[0x10c];
};

// src: PDB 1.10.155 (class template BSTArrayConstIterator: member, protected constructor, copy constructor, destructor, operator!=, operator*, operator++)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& aCIt) const { return pCurrent != aCIt.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class template BSTArrayIterator: base, protected constructor, copy constructor, destructor, operator*, operator++)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

protected:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}

public:
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: begin, end, RemoveAt, RemoveFast, Remove, ConditionalRemove, private GetIndex, DestructItems and MoveItems with their parameters)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aWhere)
    {
        const unsigned int uiIndex = GetIndex(aWhere);
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + uiIndex);
    }

    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany)
    {
        const unsigned int uiTail = size - aiIndex - aiHowMany;  // Q14: the tail length, kept for the bytes (the PDB lists no such local; written into uiMoveCount's initializer the target DIFFERS)
        const unsigned int uiMoveCount = uiTail < aiHowMany ? uiTail : aiHowMany;  // Q14: the move count, kept for the bytes (the PDB lists no such local; written out in the call the target DIFFERS)
        DestructItems(aiIndex, aiHowMany);
        MoveItems(aiIndex, size - uiMoveCount, uiMoveCount);
        size -= aiHowMany;
    }

    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere)
    {
        const unsigned int uiIndex = GetIndex(aWhere);
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + uiIndex);
    }

    void Remove(unsigned int aiIndex, unsigned int aiHowMany);

    template <class TFunctor>
    void ConditionalRemove(const TFunctor& aFunctor, bool abRemoveFast);


private:
    unsigned int GetIndex(BSTArrayIterator<T> aWhere) { return static_cast<unsigned int>(&(*aWhere) - static_cast<T*>(this->QBuffer())); }

    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
    {
        T* pSlot = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int uiDone = 0; uiDone < aiCount; ++uiDone, ++pSlot)
            pSlot->~T();
    }

    void MoveItems(unsigned int aiDestIndex, unsigned int aiSrcIndex, unsigned int aiCount)
    {
        BSTArrayBase::MoveItems(this->QBuffer(), aiDestIndex, aiSrcIndex, aiCount, sizeof(T));
    }
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The function is BGSInstanceNamingRules::Revert. The target is a function-template instance over this lambda type, so it
// stays BSTArray_ConditionalRemove_BGSInstanceNamingRules; the lambda sets arbRemove from the rule's bRevert flag and continues the scan.
// src: PDB 1.10.155 (its class key and size, and the call operator's declaration)
struct lambda_2b4a9a74ecc86f03cf78737459299398
{
    BSContainer::ForEachResult operator()(const BGSInstanceNamingRules::RuleData& arRuleData, bool& arbRemove) const
    {
        arbRemove = arRuleData.bRevert;
        return BSContainer::Continue;
    }
};

// src: PDB 1.10.155 (the ConditionalRemove instance over the lambda)
void BSTArray_ConditionalRemove_BGSInstanceNamingRules(BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>* apArray,
                   const lambda_2b4a9a74ecc86f03cf78737459299398& aFunctor, bool abRemoveFast)
{
    BSTArrayIterator<BGSInstanceNamingRules::RuleData> iter = apArray->begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (iter != apArray->end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*iter, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                iter = apArray->RemoveFast(iter);
            else
                iter = apArray->RemoveAt(iter);
        }
        else
        {
            ++iter;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_BGSInstanceNamingRules
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1402d47d0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_TESFile {
class TESFile;

struct BGSLocalizedString {
    const char* StringData;
};

struct BGSKeywordForm {
    void* formComponentVtable;
    void* keywordBaseVtable;
    BGSKeyword** keywords;
    unsigned numKeywords;
};

extern void BGSLocalizedString_ctor(BGSLocalizedString*);
extern void BGSKeywordForm_ctor(BGSKeywordForm*);
extern void BGSLocalizedString_LoadChunk(BGSLocalizedString*, TESFile&);

class BGSInstanceNamingRules {
public:
    class RuleData {
    public:
        BGSLocalizedString text;
        BGSKeywordForm keywords;
        float compareVal;
        signed char propertyBridgeArrayIndex;
        signed char operatorType;
        unsigned short index;
        bool revert;

        explicit RuleData(TESFile& file)
        {
            BGSLocalizedString_ctor(&text);
            BGSKeywordForm_ctor(&keywords);
            propertyBridgeArrayIndex = -1;
            operatorType = 0;
            index = 10000;
            revert = false;
            compareVal = 0.0f;
            BGSLocalizedString_LoadChunk(&text, file);
        }
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x1402d47d0
void BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>::ConstructItems<TESFile&>(
    unsigned aiStartIndex, unsigned aiCount, TESFile& aP0)
{
    typedef BGSInstanceNamingRules::RuleData RuleData;
    RuleData* next = static_cast<RuleData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) RuleData(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_TESFile

// @f4 0x1402d4860  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BGSInstanceNamingRules_RuleData {

struct BGSLocalizedString {
    const char* StringData;
};

class __declspec(novtable) BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual unsigned GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(const BaseFormComponent*);
    virtual void CopyComponent(const BaseFormComponent*, TESForm*);
};
class __declspec(novtable) BGSKeywordForm : public BaseFormComponent {
public:
    void* keywordBaseVtable;
    BGSKeyword** keywords;
    unsigned numKeywords;
};

extern void BSFixedStringCS_ctor_2(BGSLocalizedString*, const BGSLocalizedString*);
extern void BGSKeywordForm_ctor(BGSKeywordForm*);


class BGSInstanceNamingRules {
public:
    class RuleData {
    public:
        BGSLocalizedString text;
        BGSKeywordForm keywords;
        float compareVal;
        signed char propertyBridgeArrayIndex;
        signed char operatorType;
        unsigned short index;
        bool revert;

        RuleData(const RuleData& other)
        {
            BSFixedStringCS_ctor_2(&text, &other.text);
            BGSKeywordForm_ctor(&keywords);
            compareVal = other.compareVal;
            propertyBridgeArrayIndex = other.propertyBridgeArrayIndex;
            operatorType = other.operatorType;
            index = other.index;
            revert = other.revert;
            keywords.CopyComponent(&other.keywords);
        }
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x1402d4860
void BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>::ConstructItems<const BGSInstanceNamingRules::RuleData&>(
    unsigned aiStartIndex, unsigned aiCount, const BGSInstanceNamingRules::RuleData& aP0)
{
    typedef BGSInstanceNamingRules::RuleData RuleData;
    RuleData* next = static_cast<RuleData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) RuleData(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_BGSInstanceNamingRules_RuleData

// @f4 0x1402d4f00  shared/tesforms/gameplay/BGSInstanceNamingRules.h:133
namespace ns_BGSInstanceNamingRules_ForEachRuleSet_lambda_915ea2a9 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

// Only Remove is a symbol name here; ConditionalRemove, iterator, GetData, begin, end, IteratorAt and RemoveAt are reasoned names.
// The engine's array template; its iterator has a destructor (the loop test keeps a flag for the end() temporary).
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        ~iterator() {}
        bool operator!=(const iterator& aRhs) const { return pEntry != aRhs.pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        T& operator*() const { return *pEntry; }

        T* pEntry;
    };

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
    iterator IteratorAt(uint32_t auiIndex) { return iterator(size == 0 ? 0 : GetData() + auiIndex); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    iterator RemoveAt(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - GetData());
        Remove(uiIndex, 1);
        return IteratorAt(uiIndex);
    }

    template <class Functor>
    void ConditionalRemove(const Functor& aFunctor);
};

template <class T, class Allocator>
template <class Functor>
void BSTArray<T, Allocator>::ConditionalRemove(const Functor& aFunctor)
{
    iterator iter = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (iter != end() && eResult == BSContainer::Continue)
    {
        bool bRemove;
        eResult = aFunctor(*iter, bRemove);
        if (bRemove)
            iter = RemoveAt(iter);
        else
            ++iter;
    }
}


class BGSInstanceNamingRules : public TESForm
{
public:
    class RuleData
    {
    public:
        uint64_t uiUnknown00; // meaning unknown
        uint64_t uiUnknown08; // meaning unknown
        uint64_t uiUnknown10; // meaning unknown
        uint64_t uiUnknown18; // meaning unknown
        uint64_t uiUnknown20; // meaning unknown
        uint64_t uiUnknown28; // meaning unknown
        uint8_t ucRemove;     // +30, entries with it set are dropped (reasoned name)
    };

    class RuleSet
    {
    public:
        BSTArray<RuleData, BSTArrayHeapAllocator> Rules;
    };

    uint32_t eType;                   // +20
    uint32_t uiUnknown24;             // meaning unknown
    RuleSet pRuleSetA[10];

    template <class Functor>
    void ForEachRuleSet(const Functor& arFunctor);
};

namespace
{
    // Reasoned stand-in for the code the lambda calls: marks every flagged rule for removal and never stops the walk.
    struct RemoveFlaggedRules
    {
        BSContainer::ForEachResult operator()(BGSInstanceNamingRules::RuleData& arRule, bool& abRemove) const
        {
            abRemove = arRule.ucRemove != 0;
            return BSContainer::Continue;
        }
    };

    struct lambda_915ea2a94c5821c3c3831bc98b3d0a1c
    {
        BSContainer::ForEachResult operator()(BGSInstanceNamingRules::RuleSet& arRuleSet) const
        {
            arRuleSet.Rules.ConditionalRemove(RemoveFlaggedRules());
            return BSContainer::Continue;
        }
    };
}

// src: PC_PDB_2019 0x1402d4f00
template <class Functor>
void BGSInstanceNamingRules::ForEachRuleSet(const Functor& arFunctor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (uint32_t i = 0; eResult == BSContainer::Continue && i < 10; ++i)
        eResult = arFunctor(pRuleSetA[i]);
}

template void BGSInstanceNamingRules::ForEachRuleSet(const lambda_915ea2a94c5821c3c3831bc98b3d0a1c&);
}   // namespace ns_BGSInstanceNamingRules_ForEachRuleSet_lambda_915ea2a9

// @f4 0x1402d5280  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_BGSInstanceNamingRules_147_114_4_ctor {
// The constructor of ConcreteObjectFormFactory<BGSInstanceNamingRules, 147, 114, 4>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 147 (0x93); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSInstanceNamingRules;  // src: RTTI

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

template ConcreteObjectFormFactory<BGSInstanceNamingRules, 147, 114, 4>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_BGSInstanceNamingRules_147_114_4_ctor

// @f4 0x1402d5400
namespace ns_ConcreteObjectFormFactory_BGSInstanceNamingRules_147_114_4_dtor {
// The destructor of ConcreteFormFactory<BGSInstanceNamingRules, 147>: clears the factory slot of form type 147 (0x93), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSInstanceNamingRules;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSInstanceNamingRules_147_114_4_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSInstanceNamingRules_147_114_4_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSInstanceNamingRules, 147>::ConcreteObjectFormFactory_BGSInstanceNamingRules_147_114_4_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSInstanceNamingRules_147_114_4_dtor

// @f4 0x1402d5800  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSInstanceNamingRules_RuleData_BSTArrayHeapAllocator_Add {
// src: PDB 1.10.155

extern "C" void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern "C" void* BSTArrayBase_IAllocatorFunctor_vftable[];

class BSFixedStringCS {
public:
    const char* s;
    BSFixedStringCS(const BSFixedStringCS& o);
};

class BGSKeywordForm {
public:
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void CopyComponent(const BGSKeywordForm* other);
    uint8_t unk08[0x18];
    BGSKeywordForm();
};

class BGSInstanceNamingRules {
public:
    class RuleData {
    public:
        BSFixedStringCS text;
        BGSKeywordForm keywords;
        float f28;
        uint8_t f2c;
        uint8_t f2d;
        uint16_t f2e;
        uint8_t f30;
        __forceinline RuleData(const RuleData& o)
            : text(o.text), keywords(), f28(o.f28), f2c(o.f2c), f2d(o.f2d), f2e(o.f2e), f30(o.f30) {
            keywords.CopyComponent(&o.keywords);
        }
    };
};

struct LocalFunctor {
    void* vftable;
    BSTArrayHeapAllocator* allocator;
    __forceinline LocalFunctor(BSTArrayHeapAllocator* a) : vftable(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable), allocator(a) {}
    __forceinline ~LocalFunctor() { vftable = BSTArrayBase_IAllocatorFunctor_vftable; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
};

template <>
uint32_t BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>::Add(const BGSInstanceNamingRules::RuleData& aValue) {
    uint32_t idx;
    {
        LocalFunctor func(this);
        idx = AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&func), capacity, sizeof(BGSInstanceNamingRules::RuleData));
    }
    if (idx != 0xffffffffu) {
        ::new (static_cast<BGSInstanceNamingRules::RuleData*>(data) + idx) BGSInstanceNamingRules::RuleData(aValue);
    }
    return idx;
}
}   // namespace ns_BSTArray_BGSInstanceNamingRules_RuleData_BSTArrayHeapAllocator_Add

// @f4 0x1402d6100  bscore/BSTArray.inl:380
namespace ns_BSTArray_BGSInstanceNamingRules_RuleData_BSTArrayHeapAllocator_SetSize {
// src: PC_PDB_2019 0x141b10ff0 (BSTArrayHeapAllocator::Allocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// src: PC_PDB_2019 0x141b11070 (BSTArrayHeapAllocator::Reallocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// src: PC_PDB_2019 (class name)
class BSFixedStringCS
{
public:
    // src: PC_PDB_2019
    ~BSFixedStringCS();

    uint64_t pData;
};

// src: PC_PDB_2019 (class name)
class BGSKeywordForm
{
public:
    // src: PC_PDB_2019
    virtual ~BGSKeywordForm();
};

class BGSInstanceNamingRules
{
public:
    // An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
    class RuleData
    {
    public:
        BSFixedStringCS unk00;
        BGSKeywordForm unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
    };
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);

private:
    // src: PC_PDB_2019
    void ConstructDefaultItems(uint32_t index, uint32_t count);
    // src: PC_PDB_2019
    void DestructItems(uint32_t index, uint32_t count);
};

// Sets the element count, growing the block and building or destroying elements as needed.
// src: PC_PDB_2019 0x1402d6100
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > this->capacity) {
        if (this->capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(T));
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(T));
        }
        if (result) {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    } else if (aiNewSize < size) {
        DestructItems(aiNewSize, size - aiNewSize);
    } else {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}

template bool BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>::SetSize(uint32_t);
}   // namespace ns_BSTArray_BGSInstanceNamingRules_RuleData_BSTArrayHeapAllocator_SetSize

// @f4 0x142b625d0
namespace ns_atexit_sInstNRFactory {
// Destroys the global ConcreteFormFactory<BGSInstanceNamingRules, 147>: clears the factory slot of form type 147 (0x93), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSInstanceNamingRules;  // src: RTTI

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

// The global factory for BGSInstanceNamingRules (form type 147).
extern ConcreteFormFactory<BGSInstanceNamingRules, 147> sInstNRFactory;

// Destroys the global factory at shutdown.
void atexit_sInstNRFactory()
{
    sInstNRFactory.ConcreteFormFactory<BGSInstanceNamingRules, 147>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sInstNRFactory
