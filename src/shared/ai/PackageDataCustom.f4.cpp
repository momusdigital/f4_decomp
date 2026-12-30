// Functions of shared/ai/PackageDataCustom in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "shared/TESPackageData.h"
#include "shared/IProcedureTreeItem.h"
#include "BSFixedString.h"
#include "shared/IBSTCreator.h"
#include "types/BGSPackageDataNameMap.h"
#include "types/TESPackage.h"
#include "shared/BGSPackageDataList.h"

// @f4 0x14071ff90  shared/ai/PackageDataCustom.cpp:355
namespace ns_TESCustomPackageData_ctor_PackageDataCustom {
// The thread's current memory context.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(NULL) {}

    T* pObject;
};


class BGSPackageDataList
{
public:
    BGSPackageDataList();

    char pad00[0x18];
};

class TESCustomPackageData : public TESPackageData
{
public:
    TESCustomPackageData();
    virtual ~TESCustomPackageData();

    BGSPackageDataList Data;
    IProcedureTreeItem* pProcedureTree;
    BSTSmartPointer<BGSPackageDataNameMap> spNameMap;
    TESPackage* pTemplateParent;
    uint16_t iVersion;
    bool bAlwaysRecheckConditions;
};

// src: PC_PDB_2019 0x14071ff90
TESCustomPackageData::TESCustomPackageData()
    : pProcedureTree(NULL), pTemplateParent(NULL), iVersion(0), bAlwaysRecheckConditions(false)
{
    MemoryContextScope kContext(0);
}
}   // namespace ns_TESCustomPackageData_ctor_PackageDataCustom

// @f4 0x1407201d0  shared/ai/PackageDataCustom.cpp:573
namespace ns_TESCustomPackageData_Copy {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
class MemoryManager {
public:
    static MemoryManager& GetSingleton() throw() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t size, unsigned alignment, bool alignmentRequired) throw();
    void Deallocate(void* mem, bool alignmentRequired) throw();

protected:
    static void UpdateInitState(char* storage, unsigned* state) throw();
};

class TESForm {
public:
    virtual ~TESForm();
    char formFields[0x8];
    unsigned formFlags;
    bool GetFlag(unsigned bit) const { return ((formFlags >> bit) & 1) != 0; }
};


class IProcedureTreeItem {
public:
    virtual ~IProcedureTreeItem();
    virtual void Copy(IProcedureTreeItem* apSource, TESForm* apOwner);
    virtual void InitItem();
    virtual void Load();
    virtual void Process();
    virtual void ResolveData(BGSPackageDataList* apData, bool abOwner);
    virtual const BSFixedString& GetTypeName() const;
};


extern void* BSTSingletonImplicit_QInstance_IProcedureTreeItem() throw();
extern const IBSTCreator<IProcedureTreeItem>* BSTFactoryManager_GetFactory_IProcedureTreeItem(void* self, const BSFixedString& arName) throw();

class BGSPackageDataNameMap {
public:
    BGSPackageDataNameMap() throw();
    ~BGSPackageDataNameMap() throw();
    void Copy(BGSPackageDataNameMap& arOtherMap) throw();
    static void* operator new(size_t size) throw() {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
    static void operator delete(void* mem) throw() {
        MemoryManager::GetSingleton().Deallocate(mem, false);
    }
    volatile long refCount;
    char mapData[0x1c];
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager>
class BSTSmartPointer {
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs) throw();
    const BSTSmartPointer& operator=(T* apRhs) throw();
    __forceinline void reset() throw() {
        T* p = ptr;
        if (p) {
            ptr = 0;
            if (_InterlockedDecrement(&p->refCount) == 0)
                delete p;
        }
    }
    T* ptr;
};


class TESCustomPackageData : public TESPackageData {
public:
    BGSPackageDataList Data;
    IProcedureTreeItem* pProcedureTree;
    BSTSmartPointer<BGSPackageDataNameMap, BSTSmartPointerIntrusiveRefCount> spNameMap;
    TESPackage* pTemplateParent;
    unsigned short iVersion;
    bool bAlwaysRecheckConditions;
    virtual void Copy(TESPackageData* apCopy, TESForm* apOwner);
};

// src: PC_PDB_2019 0x1407201d0
void TESCustomPackageData::Copy(TESPackageData* apCopy, TESForm* apOwner)
{
    ScopedMemoryContext context(0x70);
    if (apCopy) {
        TESCustomPackageData* pCopy = static_cast<TESCustomPackageData*>(apCopy);
        pTemplateParent = pCopy->pTemplateParent;
        Data.Copy(pCopy->Data);
        if (pCopy->pProcedureTree) {
            pCopy->pProcedureTree->ResolveData(&pCopy->Data, false);
            if (pProcedureTree)
                delete pProcedureTree;
            const BSFixedString& name = pCopy->pProcedureTree->GetTypeName();
            IProcedureTreeItem* pItem = 0;
            const IBSTCreator<IProcedureTreeItem>* pCreator = BSTFactoryManager_GetFactory_IProcedureTreeItem(BSTSingletonImplicit_QInstance_IProcedureTreeItem(), name);
            if (pCreator)
                pItem = pCreator->Create();
            pProcedureTree = pItem;
            pItem->Copy(pCopy->pProcedureTree, apOwner);
        }
        if (pTemplateParent)
            spNameMap = pCopy->spNameMap;
        else {
            spNameMap.reset();
            if (pCopy->spNameMap.ptr) {
                spNameMap = new BGSPackageDataNameMap;
                spNameMap.ptr->Copy(*pCopy->spNameMap.ptr);
            }
        }
        iVersion = pCopy->iVersion;
        if (apOwner && apOwner->GetFlag(14) && pProcedureTree)
            pProcedureTree->ResolveData(&Data, true);
    }
}
}   // namespace ns_TESCustomPackageData_Copy
