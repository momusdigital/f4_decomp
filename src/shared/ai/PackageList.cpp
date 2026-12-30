// Functions of shared/ai/PackageList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include <new>
#include <stddef.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "shared/ListNode.h"
#include "shared/TwoPointers.h"
#include "shared/ValueChainNode.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "types/TESPackage.h"

// @f4 0x1407253a0  shared/ai/PackageList.cpp:59
TwoPointers* PackageList_ctor(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}

// @f4 0x1407253c0  shared/ai/PackageList.cpp:67
void PackageList_FreePackageList(void*);
void BSSimpleList_TESPackage_dtor(void*);

void PackageList_dtor(void* apArg1)
{
    PackageList_FreePackageList(apArg1);
    BSSimpleList_TESPackage_dtor(apArg1);
}

// @f4 0x1407253f0  shared/ai/PackageList.cpp:85
namespace ns_PackageList_HasPackage {
struct PackageList
{
    uint64_t listPackages_m_item;
    PackageList* listPackages_m_pkNext;
};

bool PackageList_HasPackage(PackageList* node, uint64_t apPack)
{
    while (node != NULL && node->listPackages_m_item != apPack)
        node = node->listPackages_m_pkNext;
    return node != NULL;
}
}   // namespace ns_PackageList_HasPackage

// @f4 0x140725410  shared/ai/PackageList.cpp:96
namespace ns_PackageList_AddPackage {
class TESPackage;
extern int MemoryManager_Instance_uiinitFence;struct Allocator{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Allocator MemoryManager_Instance_cbuffer;
struct PackageList{void* item;PackageList* next;PackageList(void* p):item(p),next(0){}static void* operator new(size_t n){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);return MemoryManager_Instance_cbuffer.MemoryManager_Allocate(n,0,false);}void PackageList_AddPackage(void*);};
void PackageList::PackageList_AddPackage(void* apPack){if(!apPack)return;PackageList* last=this;while(last->next)last=last->next;if(last->item)last->next=new PackageList(apPack);else last->item=apPack;}
}   // namespace ns_PackageList_AddPackage

// @f4 0x1407254d0  shared/ai/PackageList.cpp:107
namespace ns_PackageList_MovePackage {
void MemoryManager_UpdateInitState(MemoryManager* apInstance, uint32_t* apState);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                                   // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                        // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

typedef BSSimpleList<TESPackage*> PackageNode;

void BSSimpleList_TESPackage_AddTail(PackageNode* apList, TESPackage* const& arItem, void* apfnCreate, void* apData);   // BSSimpleList::AddTail
void BSSimpleList_TESPackage_Remove(PackageNode* apList, TESPackage* const& arItem, void* apfnDelete, void* apData);   // BSSimpleList::Remove
void BSSimpleList_TESPackage_RemoveHead(PackageNode* apList, void* apfnDelete, void* apData);                             // BSSimpleList::RemoveHead

// The node constructor, inlined.  src: reasoned name
template <class T>
__forceinline BSSimpleList<T>* Construct(BSSimpleList<T>* apNode, const T& arItem)
{
    apNode->m_item = arItem;
    apNode->m_pkNext = 0;
    return apNode;
}

// BSSimpleList::AddHead, inlined: puts an item in front of the list's first item.  src: reasoned name
template <class T>
__forceinline void AddHead(BSSimpleList<T>* apList, T arItem)
{
    if (arItem) {
        if (apList->m_item) {
            void* pMemory = GetMemoryManager().Allocate(sizeof(BSSimpleList<T>), 0, false);
            BSSimpleList<T>* pNode = pMemory ? Construct((BSSimpleList<T>*)pMemory, apList->m_item) : 0;
            pNode->m_pkNext = apList->m_pkNext;
            apList->m_pkNext = pNode;
            apList->m_item = arItem;
        } else {
            apList->m_item = arItem;
        }
    }
}

// src: PC_PDB_2019
class PackageList {
public:
    bool MovePackage(TESPackage* apPack, bool abDown);

    BSSimpleList<TESPackage*> listPackages;
};

// src: PC_PDB_2019 0x1407254d0
bool PackageList::MovePackage(TESPackage* apPack, bool abDown)
{
    PackageNode* pPrev = 0;
    PackageNode* pNext = 0;
    PackageNode* pNode = &listPackages;
    while (pNode) {
        pNext = pNode->m_pkNext;
        if (!pNext && !pNode->m_item) break;
        if (pNode->m_item == apPack) break;
        pPrev = pNode;
        pNode = pNext;
    }
    if (!pNode) return false;

    if (abDown) {
        if (!pNext) return false;
        PackageNode* pAfter = pNext->m_pkNext;
        if (pAfter) AddHead(pAfter, apPack);
        else BSSimpleList_TESPackage_AddTail(pNext, apPack, 0, 0);
        if (pPrev) BSSimpleList_TESPackage_Remove(pPrev, apPack, 0, 0);
        else BSSimpleList_TESPackage_RemoveHead(pNode, 0, 0);
        return true;
    }

    if (!pPrev) return false;
    AddHead(pPrev, apPack);
    BSSimpleList_TESPackage_Remove(pPrev->m_pkNext, apPack, 0, 0);
    return true;
}
}   // namespace ns_PackageList_MovePackage

// @f4 0x1407256d0  shared/ai/PackageList.cpp:173
namespace ns_PackageList_InsertPackageAt {
class TESPackage;
struct MemoryManager {
  void MemoryManager_UpdateInitState(int *);
  void *MemoryManager_Allocate(size_t, unsigned, bool);
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct PackageNode {
  TESPackage *value;
  PackageNode *next;
  PackageNode(TESPackage *package) : value(package), next(0) {}
  void BSSimpleList_TESPackage_AddTail(TESPackage *const &, void *, void *);
  void BSSimpleList_TESPackage_Remove(TESPackage *const &, void *, void *);
};
struct PackageList : PackageNode {
  void InsertPackageAt(TESPackage *, TESPackage *, bool);
};
// src: PDB, package-list insertion relative to an existing package.
void PackageList::InsertPackageAt(TESPackage *apPack, TESPackage *apInsertAt,
                                  bool abAfter) {
  if (apPack && apPack != apInsertAt) {
    TESPackage *const inserted = apPack;
    TESPackage *removed = apPack;
    BSSimpleList_TESPackage_Remove(removed, 0, 0);
    if (!apInsertAt) {
      if (abAfter)
        BSSimpleList_TESPackage_AddTail(apPack, 0, 0);
      else {
        PackageNode *head = this;
        if (head->value) {
          if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
          void *storage =
              MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(PackageNode), 0, false);
          PackageNode *old = new (storage) PackageNode(head->value);
          old->next = head->next;
          head->next = old;
        }
        head->value = inserted;
      }
    } else {
      PackageNode *found = 0;
      for (PackageNode *node = this; node && node->value && !found;
           node = node->next)
        if (node->value == apInsertAt)
          found = node;
      if (found) {
        if (abAfter) {
          if (found->next) {
            PackageNode *head = found->next;
            if (head->value) {
              if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
              void *storage =
                  MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(PackageNode), 0, false);
              PackageNode *old = new (storage) PackageNode(head->value);
              old->next = head->next;
              head->next = old;
            }
            head->value = inserted;
          } else
            found->BSSimpleList_TESPackage_AddTail(apPack, 0, 0);
        } else {
          {
            PackageNode *head = found;
            if (head->value) {
              if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
              void *storage =
                  MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(PackageNode), 0, false);
              PackageNode *old = new (storage) PackageNode(head->value);
              old->next = head->next;
              head->next = old;
            }
            head->value = inserted;
          }
        }
      }
    }
  }
}
}   // namespace ns_PackageList_InsertPackageAt

// @f4 0x140725920  shared/ai/PackageList.cpp:224
struct Object;
struct Arg;
void BSSimpleList_TESPackage_Remove(Object* object, Arg** arg, void* first, void* second);

// Forwards the argument by address with no extras.
void PackageList_RemovePackage(Object* object, Arg* arg)
{
    BSSimpleList_TESPackage_Remove(object, &arg, 0, 0);
}

// @f4 0x140725950  shared/ai/PackageList.cpp:76
namespace ns_PackageList_FreePackageList {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* heap, int32_t* state);

struct PackageList {
    PackageList* listPackages_m_item;
    PackageList* listPackages_m_pkNext;
    void FreePackageList();
};

void BSSimpleList_TESPackage_RemoveAll(PackageList* list, void* callback, void* context);

static inline void HeapFree(void* p)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(p, false);
}

void PackageList::FreePackageList()
{
    if (listPackages_m_pkNext) {
        PackageList* rest;
        do {
            PackageList* first = listPackages_m_pkNext;
            rest = first->listPackages_m_pkNext;
            first->listPackages_m_pkNext = 0;
            PackageList* dead = listPackages_m_pkNext;
            if (dead) {
                BSSimpleList_TESPackage_RemoveAll(dead, 0, 0);
                HeapFree(dead);
            }
            listPackages_m_pkNext = rest;
        } while (rest);
    }
    listPackages_m_item = 0;
}
}   // namespace ns_PackageList_FreePackageList

// @f4 0x140725a00  shared/ai/PackageList.cpp:378
namespace ns_PackageList_InitItem {
void MemoryManager_UpdateInitState(MemoryManager* apInstance, uint32_t* apState);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                                   // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                        // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class TESFile;


// src: PC_PDB_2019
class TESFileArray;
class TESForm : public BaseFormComponent {
public:
    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(uint32_t& arFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// src: PC_PDB_2019
class TESPackage : public TESForm {
};


// src: modding community
template <class T, int N, class Policy>
class BSStringT {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    // The inlined destructor.
    void Free()
    {
        if (pString) {
            GetMemoryManager().Deallocate(pString, false);
            pString = 0;
        }
    }

    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

typedef BSSimpleList<TESPackage*> PackageNode;

void BSSimpleList_TESPackage_RemoveAll(PackageNode* apList, void* apfnDelete, void* apData);   // BSSimpleList::RemoveAll

// Deletes a node taken out of a list (BSSimpleList destructor and operator delete, inlined).  src: reasoned name
__forceinline void DeleteNode(PackageNode* apNode)
{
    apNode->m_pkNext = 0;
    BSSimpleList_TESPackage_RemoveAll(apNode, 0, 0);
    GetMemoryManager().Deallocate(apNode, false);
}

// BSSimpleList::RemoveHead, inlined.  src: reasoned name
__forceinline void RemoveHead(PackageNode* apList)
{
    PackageNode* pNext = apList->m_pkNext;
    if (pNext) {
        apList->m_pkNext = pNext->m_pkNext;
        apList->m_item = pNext->m_item;
        DeleteNode(pNext);
    } else {
        apList->m_item = 0;
    }
}

// BSSimpleList::Remove, inlined.  src: reasoned name
__forceinline void Remove(PackageNode* apList, TESPackage* const& arItem)
{
    if (!arItem) return;
    if (!apList->m_pkNext && !apList->m_item) return;
    PackageNode* pNode = apList;
    PackageNode* pPrev = apList;
    for (; pNode; pNode = pNode->m_pkNext) {
        if (pNode->m_item == arItem) {
            if (pNode == apList) {
                RemoveHead(apList);
            } else {
                pPrev->m_pkNext = pNode->m_pkNext;
                DeleteNode(pNode);
            }
            return;
        }
        pPrev = pNode;
    }
}

// src: PC_PDB_2019
class PackageList {
public:
    void InitItem(TESForm* apOwner);
    static bool GetIsValidPackage(TESPackage* apPackage, BSStringT<char, -1, DynamicMemoryManagementPol>& arWarning, TESForm* apOwner);

    BSSimpleList<TESPackage*> listPackages;
};

// src: PC_PDB_2019 0x140725a00
void PackageList::InitItem(TESForm* apOwner)
{
    PackageNode* pPrev = 0;
    TESFile* pFile = apOwner ? apOwner->GetFile(-1) : 0;
    PackageNode* pNode = &listPackages;
    while (pNode && !(!pNode->m_pkNext && !pNode->m_item)) {
        uint32_t tempint = (uint32_t)(uintptr_t)pNode->m_item;
        if (apOwner) TESForm::AddCompileIndex(tempint, pFile);
        TESPackage* pPackage = dynamic_cast<TESPackage*>(TESForm::GetFormByNumericID(tempint));
        bool bValid = false;
        char* pWarn = 0;
        BSStringT<char, -1, DynamicMemoryManagementPol> cwarnBuf;
        if (pPackage) { bValid = GetIsValidPackage(pPackage, cwarnBuf, apOwner); pWarn = cwarnBuf.pString; }
        if (bValid) {
            pNode->m_item = pPackage;
            pPrev = pNode;
            pNode = pNode->m_pkNext;
        } else if (pPrev) {
            Remove(pPrev, (TESPackage*)(uintptr_t)tempint);
            pNode = pPrev->m_pkNext;
        } else {
            RemoveHead(pNode);
        }
        if (pWarn) {
            GetMemoryManager().Deallocate(pWarn, false);
            cwarnBuf.pString = 0;
        }
    }
}
}   // namespace ns_PackageList_InitItem

// @f4 0x140725c90  shared/ai/PackageList.cpp:246
namespace ns_PackageList_Copy {
extern "C" void PackageList_FreePackageList(void* self);
extern "C" void PackageList_AddPackage(void* self, void* item);

class TESPackage;
struct PackageList {
    TESPackage* listPackages_m_item;
    PackageList* listPackages_m_pkNext;
};

extern "C" void PackageList_Copy(PackageList* self, PackageList* apPackList)
{
    PackageList_FreePackageList(self);
    if (apPackList->listPackages_m_pkNext != nullptr || apPackList->listPackages_m_item != nullptr) {
        do {
            PackageList_AddPackage(self, apPackList->listPackages_m_item);
            apPackList = apPackList->listPackages_m_pkNext;
        } while (apPackList != nullptr);
    }
}
}   // namespace ns_PackageList_Copy

// @f4 0x140725ce0  shared/ai/PackageList.cpp:332
namespace ns_PackageList_GetIsValidPackage {
class BSString;

// A form's virtual functions up to slot 58 (vtable offset 0x1D0), which gives its editor id.
class PackageCheckFormVirtuals58 {
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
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
    virtual void Unk50();
    virtual void Unk51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual const char* GetFormEditorID();  // 58
};

// A reference's virtual functions up to slot 26 (vtable offset 0xD0), which writes its display name.
class TESForm {
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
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
    virtual void GetDisplayName(char* buffer, uint32_t size);  // 26
};

void BSStringT_char_1_DynamicMemoryManagementPol_Set(BSString* text, const char* value, uint32_t unk);   // sets the text
void BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(BSString* text, const char* format, ...);          // formats into the text
void BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(BSString* text, const char* value);                // appends to the text
uint32_t TESPackage_QInterruptOverrideType(TESPackage* package);                          // the package's type

// A form's id (+0x14).
inline uint32_t PackageCheckFormID(const void* form)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const char*>(form) + 0x14);
}

// src: STRING "Combat override package '%s' (%08X) is invalid" (this check's messages); reasoned name (the real name
// is not known yet).
// Whether a package can be run: a missing package, a template package (procedure type 0x13), a combat override
// package (type 4) or a quest-owned package (+0x70) is not, and the reason is written to the message, followed by
// " on <reference name>" when a reference is given and a final ".".
bool PackageList_GetIsValidPackage(TESPackage* apPackage, BSString* arcReason, TESForm* apOwner)
{
    if (!apPackage) {
        BSStringT_char_1_DynamicMemoryManagementPol_Set(arcReason, "Package is null.", 0);
    } else if (reinterpret_cast<const uint8_t*>(apPackage)[0x24] == 0x13) {
        const uint32_t formID = PackageCheckFormID(apPackage);
        BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(arcReason, "Template package '%s' (%08X) is invalid",
                      reinterpret_cast<PackageCheckFormVirtuals58*>(apPackage)->GetFormEditorID(), formID);
    } else if (TESPackage_QInterruptOverrideType(apPackage) == 4) {
        const uint32_t formID = PackageCheckFormID(apPackage);
        BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(arcReason, "Combat override package '%s' (%08X) is invalid",
                      reinterpret_cast<PackageCheckFormVirtuals58*>(apPackage)->GetFormEditorID(), formID);
    } else if (apPackage->pOwnerQuest) {
        const uint32_t formID = PackageCheckFormID(apPackage);
        BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(arcReason, "Quest owned package '%s' (%08X) is invalid",
                      reinterpret_cast<PackageCheckFormVirtuals58*>(apPackage)->GetFormEditorID(), formID);
    } else {
        return true;
    }
    if (apOwner) {
        char tempstring[512];
        apOwner->GetDisplayName(tempstring, 0x200);
        BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(arcReason, " on ");
        BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(arcReason, tempstring);
    }
    BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(arcReason, ".");
    return false;
}
}   // namespace ns_PackageList_GetIsValidPackage

// @f4 0x140725df0  shared/ai/PackageList.cpp:931
namespace ns_PackageList_VisitPackages {
class TESPackage;

namespace BSContainer {
    enum ForEachResult { kStop, kContinue };
}

class PackageList {
public:
    struct IPackageVisitor {
        virtual BSContainer::ForEachResult Visit(TESPackage* package) = 0;
    };

    void VisitPackages(IPackageVisitor& visitor) const;

private:
    BSSimpleList<TESPackage*> listPackages;
};

// src: PC_PDB_2019 0x140725df0
void PackageList::VisitPackages(IPackageVisitor& arVisitor) const
{
    const BSSimpleList<TESPackage*>* node = &listPackages;
    TESPackage* package;
    do {
        if (!node || !(package = node->m_item))
            return;
        node = node->m_pkNext;
    } while (arVisitor.Visit(package) == BSContainer::kContinue);
}
}   // namespace ns_PackageList_VisitPackages

// @f4 0x140725e70  bscore/BSSimpleList.inl:40
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_TESPackage_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_TESPackage_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}

// @f4 0x140725f10
namespace ns_BSSimpleList_TESPackage_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_TESPackage_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls* BSSimpleList_TESPackage_scalar_deleting_dtor(int flags);
};

Cls* Cls::BSSimpleList_TESPackage_scalar_deleting_dtor(int flags)
{
    BSSimpleList_TESPackage_RemoveAll(this, 0, 0);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSSimpleList_TESPackage_scalar_deleting_dtor

// @f4 0x140725f70  bscore/BSSimpleList.inl:93
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_TESPackage_AddHead(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}

// @f4 0x140726010  bscore/BSSimpleList.inl:237
namespace ns_BSSimpleList_TESPackage_AddTail {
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

    void BSSimpleList_TESPackage_AddTail(void* const& value, ListNode* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode::BSSimpleList_TESPackage_AddTail(void* const& value, ListNode* (*apAllocateFn)(void* value, void* apArg), void* apArg)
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
}   // namespace ns_BSSimpleList_TESPackage_AddTail

// @f4 0x140726140  bscore/BSSimpleList.inl:125
namespace ns_BSSimpleList_TESPackage_Remove {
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

void BSSimpleList_TESPackage_RemoveAll(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void BSSimpleList_TESPackage_Remove(ListNode* list, void* const* item, NodeDeleter apDeallocateFn, void* apArg)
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
                BSSimpleList_TESPackage_RemoveAll(second, 0);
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
            BSSimpleList_TESPackage_RemoveAll(node, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
        }
    }
}
}   // namespace ns_BSSimpleList_TESPackage_Remove

// @f4 0x140726270  bscore/BSSimpleList.inl:19
namespace ns_BSSimpleList_TESPackage_RemoveAll {
// BSSimpleList_TESPackage_RemoveAll: clears a singly linked list of nodes, optionally applying a
// callback to each node before unlinking it.  The default path frees each node.
// src: reasoned name (linked-list clear / destroy helper)

extern "C" {
    void MemoryManager_Deallocate(void*, void*, void*);
    void MemoryManager_UpdateInitState(void*, void*);
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer;
}

struct ClearListNode {
    void* first;
    ClearListNode* next;
};

void BSSimpleList_TESPackage_RemoveAll(ClearListNode* owner, void (*apDeallocateFn)(ClearListNode*, void*), void* apArg)
{
    if (owner->next != nullptr) {
        ClearListNode* nextNode;
        do {
            nextNode = owner->next->next;
            owner->next->next = nullptr;
            if (apDeallocateFn) {
                apDeallocateFn(owner->next, apArg);
            } else if (ClearListNode* node = owner->next) {
                BSSimpleList_TESPackage_RemoveAll(node, nullptr, nullptr);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, nullptr);
            }
            owner->next = nextNode;
        } while (nextNode);
    }
    owner->first = nullptr;
}
}   // namespace ns_BSSimpleList_TESPackage_RemoveAll

// @f4 0x140726340  bscore/BSSimpleList.inl:190
namespace ns_BSSimpleList_TESPackage_RemoveHead {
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

void BSSimpleList_TESPackage_RemoveAll(ListNode* node, int arg1, int arg2);
void MemoryManager_UpdateInitState(NodePool* pool, int* initState);
void MemoryManager_Deallocate(NodePool* pool, void* memory, int flags);

extern NodePool MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSSimpleList_TESPackage_RemoveHead(ItemList* list, NodeCallback apDeallocateFn, void* apArg)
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
            BSSimpleList_TESPackage_RemoveAll(node, 0, 0);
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
}   // namespace ns_BSSimpleList_TESPackage_RemoveHead
