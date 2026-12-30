// Functions of shared/extradata/ExtraInitActions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include <stdint.h>
#include <string.h>
#include <wchar.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <memory>
#include "BSExtraData.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <stdlib.h>
#include "BSSpinLock.h"
#include <stdarg.h>
#include <stdio.h>
#include "shared/FactoryCreator.h"
#include "shared/FactoryMapEntry.h"
#include "shared/IBSTCreator.h"
#include "shared/ManagedObject.h"
#include "TESObjectREFR.h"
#include "shared/BGSSaveLoadBuffer.h"
#include "BSTSingletonImplicit.h"
#include "types/InitActionI.h"
#include "types/BaseExtraList.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/BGSSaveFormBuffer.h"
#include "types/BGSLoadGameBuffer.h"

// @f4 0x140044900  shared/extradata/ExtraInitActions.cpp:33
namespace ns_InitActionI_SaveGame {
// addr: 0x140044900
// src: reasoned name, PC_PDB_2019 0x140044900, init action save writer

struct SaveBufferLayout
{
    void* pVTable;           // +0x00
    char* pBuffer;           // +0x08
    uint32_t uiCapacity;     // +0x10
    uint32_t uiPosition;     // +0x14
};

class BGSSaveGameBuffer : public SaveBufferLayout
{
public:
    template <class T>
    void Put(T aValue, uint32_t auiSize)
    {
        uint32_t uiNewPos = uiPosition + auiSize;
        if (uiNewPos > uiCapacity)
            ExpandBuffer(uiNewPos);
        *reinterpret_cast<T*>(pBuffer + uiPosition) = aValue;
        uiPosition = uiNewPos;
    }

    void SaveData(const void* apData, uint32_t auiSize, uint32_t auiType, uint32_t auiMeta)
    {
        if (auiSize == 4)
            Put(*static_cast<const uint32_t*>(apData), auiSize);
        else
            SaveDataEndian(apData, auiSize, auiType, auiMeta);
    }

    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiType, uint32_t auiMeta);

protected:
    void ExpandBuffer(uint32_t auiSize);
};

class InitActionI {
public:
    virtual ~InitActionI();
    virtual void OnInit() = 0;
    virtual void OnDetach() = 0;
    virtual void InitActionI_SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
    virtual void LoadGame();
    virtual void OnFinishLoadGame();
    virtual uint32_t GetType() const;
};

// Writes the action type so it can be rebuilt on load.
void InitActionI::InitActionI_SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    uint32_t type = GetType();
    apSaveGameBuffer->SaveData(&type, sizeof(type), 1, 0);
}
}   // namespace ns_InitActionI_SaveGame

// @f4 0x140044960  shared/extradata/ExtraInitActions.cpp:122
// Does nothing (an empty override or callback).
void InitActionI_OnFinishLoadGame()
{
}

// @f4 0x140044a40  shared/extradata/ExtraInitActions.cpp:77
namespace ns_InitActionI_Prepend {
struct Object;
struct Object2;
struct InitActionI;

struct Object
{
    InitActionI* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

struct InitActionI
{
    virtual void vf0(int);
};

void InitActionI_Append(Object2*, void*, void*);

void InitActionI_Prepend(Object2* apArg1, Object* aAction)
{
    void* value = apArg1->m0;
    apArg1->m0 = aAction->m0;
    aAction->m0 = 0;
    {
        void* tmp;
        tmp = value;
        InitActionI_Append(apArg1, &tmp, value);
    }
    if (aAction->m0 != 0)
    {
        aAction->m0->vf0(1);
        return;
    }
}
}   // namespace ns_InitActionI_Prepend

// @f4 0x140044a90  shared/extradata/ExtraInitActions.cpp:89
namespace ns_InitActionI_Remove {
struct InitActionI {
    char pad[8];
    char payload[8];
};

struct List {
    InitActionI* head;
};

List* std_unique_ptr_operator_assign_InitActionI_unique_ptr(List* list, void* payload);
List* InitActionI_ForEach_lambda_660a9935(InitActionI* head, InitActionI*** where);

void InitActionI_Remove(List* self, InitActionI* apAction)
{
    InitActionI* head = self->head;
    if (head && apAction) {
        if (apAction == head) {
            std_unique_ptr_operator_assign_InitActionI_unique_ptr(self, apAction->payload);
        } else {
            InitActionI** p = &apAction;
            InitActionI_ForEach_lambda_660a9935(head, &p);
        }
    }
}
}   // namespace ns_InitActionI_Remove

// @f4 0x140044ae0  shared/extradata/ExtraInitActions.cpp:131
namespace ns_ExtraInitActions_dtor {
extern "C" char ExtraInitActions_vftable[];
extern "C" char BSExtraData_vftable[];
struct ExtraInitActions { void* vtbl; char pad[0x10]; void* f18; };
void ExtraInitActions_dtor(ExtraInitActions* self) {
    self->vtbl = ExtraInitActions_vftable;
    void* p = self->f18;
    if (p) {
        void** vt = *(void***)p;
        delete reinterpret_cast<InitActionI*>(p);
        self->f18 = nullptr;
    }
    void* q = self->f18;
    if (q) {
        void** vt = *(void***)q;
        delete reinterpret_cast<InitActionI*>(q);
    }
    self->vtbl = BSExtraData_vftable;
}
}   // namespace ns_ExtraInitActions_dtor

// @f4 0x140044b40  shared/extradata/ExtraInitActions.cpp:141
namespace ns_ExtraInitActions_Find {
class InitActionI;
struct NodePtr
{
    InitActionI* p;
    operator InitActionI*() const { return p; }
};

class InitActionI
{
public:
    virtual void v0();
    virtual void OnInit();
    virtual void OnDetach();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void OnFinishLoadGame();
    virtual uint32_t GetType();

    NodePtr upNext;             // 0x08
};

class ExtraInitActions
{
public:
    InitActionI* ExtraInitActions_Find(uint32_t id);

    char pad00[0x18];
    NodePtr upHead;             // 0x18
};

InitActionI* ExtraInitActions::ExtraInitActions_Find(uint32_t aType)
{
    InitActionI* result = 0;
    for (InitActionI* node = upHead; node; node = node->upNext)
    {
        if (node->GetType() == aType)
        {
            result = node;
            break;
        }
    }
    return result;
}
}   // namespace ns_ExtraInitActions_Find

// @f4 0x140044b90  shared/extradata/ExtraInitActions.cpp:163
namespace ns_ExtraInitActions_Append {

// Appends an action (and anything chained behind it) at the tail of a queue.
void InitActionI_Append(std::unique_ptr<InitActionI>* queue, std::unique_ptr<InitActionI> action) throw();

// The object that keeps the pending init actions (one is found per form by the caller).
class InitActionQueue
{
public:
    void AddAction(std::unique_ptr<InitActionI> action) throw();

    char header[0x18];                     // 00 not used here
    std::unique_ptr<InitActionI> actions;  // 18
};

// src: reasoned name (takes ownership of the action and appends it to the queue at +0x18; callers pass newly built
// BGSConveyorBelt::ConveyorBelt init actions)
void InitActionQueue::AddAction(std::unique_ptr<InitActionI> aAction)
{
    InitActionI_Append(&actions, std::move(aAction));
}
}   // namespace ns_ExtraInitActions_Append

// @f4 0x140044be0  shared/extradata/ExtraInitActions.cpp:171
namespace ns_ExtraInitActions_Prepend {
// The pointer assignment helper.  src: traced callee
extern "C" void InitActionI_Append(void* a, void* b);

// The object's virtual table; slot 0 releases it.  src: reasoned name
struct VTable {
    void (*m_pMethod0)(void* self, int a2);   // +0x00
};

// The object.  src: reasoned name
struct InitActionI {
    VTable* m_pVTable;   // +0x00
};

// The owner.  src: reasoned name
struct ExtraInitActions {
    uint8_t m_pad000[0x18];
    InitActionI* upHead;   // +0x18
    void Prepend(InitActionI** aAction);
};

// Moves the pointer in and releases the replaced one.  src: reasoned name
void ExtraInitActions::Prepend(InitActionI** aAction)
{
    InitActionI* v = *aAction;
    *aAction = 0;

    {
        InitActionI* old = upHead;
        upHead = v;
        InitActionI_Append(&upHead, &old);
    }

    if (*aAction)
    {
        (*aAction)->m_pVTable->m_pMethod0(*aAction, 1);
    }
}
}   // namespace ns_ExtraInitActions_Prepend

// @f4 0x140044c40  shared/extradata/ExtraInitActions.cpp:180
namespace ns_ExtraInitActions_Remove {
struct InitActionI;
void InitActionI_ForEach_lambda_660a9935(InitActionI*, void*);
void std_unique_ptr_operator_assign_InitActionI_unique_ptr(void*, void*);
struct UniquePtr {
    InitActionI* p;
    UniquePtr& operator=(UniquePtr&& o) { std_unique_ptr_operator_assign_InitActionI_unique_ptr(this, &o); return *this; }
};
struct InitActionI { uint64_t pad; UniquePtr upNext; void ForEach(void* fn) { InitActionI_ForEach_lambda_660a9935(this, fn); } };
struct ExtraInitActions { uint8_t pad[0x18]; UniquePtr upHead; bool Remove(InitActionI*); };
struct Closure { InitActionI** pp; };
bool ExtraInitActions::Remove(InitActionI* action) {
    InitActionI* spill = action;
    InitActionI* cur = upHead.p;
    if (cur && spill) {
        if (spill == cur) upHead = static_cast<UniquePtr&&>(spill->upNext);
        else {
            Closure c; c.pp = &spill;
            cur->ForEach(&c);
        }
    }
    return upHead.p == nullptr;
}
}   // namespace ns_ExtraInitActions_Remove

// @f4 0x140044cb0  shared/extradata/ExtraInitActions.cpp:226
namespace ns_ExtraInitActions_RemoveAction {

// src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};


// src: PC_PDB_2019 (EXTRA_DATA_TYPE)
enum EXTRA_DATA_TYPE
{
    kInitActions = 0x16
};


// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void* __vftable;                // 00
    BaseExtraList kExtraData;       // 08
    BSReadWriteLock kExtraRWLock;   // 20
};

// src: PC_PDB_2019 (TESObjectREFR, reduced to the extra list)
class TESObjectREFR
{
public:
    char unk00[0x100];
    ExtraDataList* spExtraList;     // 100 (BSTSmartPointer<ExtraDataList>)
};

// src: PC_PDB_2019 (InitActionI)
class InitActionI
{
public:
    virtual ~InitActionI();

    template <class T>
    void ForEach(const T& arFunctor);

    std::unique_ptr<InitActionI> upNext;    // 08
};

// src: PC_PDB_2019 (UnlinkInitActionFunc)
struct UnlinkInitActionFunc
{
    InitActionI*& rpAction;
};

// src: PC_PDB_2019 (ExtraInitActions)
class ExtraInitActions : public BSExtraData
{
public:
    static void RemoveAction(TESObjectREFR& arReference, InitActionI* apAction) throw();

    std::unique_ptr<InitActionI> upHead;    // 18
};

// src: PC_PDB_2019 0x140044cb0
// Unlinks the action from the reference's init action chain; drops the extra data once the chain is empty.
void ExtraInitActions::RemoveAction(TESObjectREFR& arReference, InitActionI* apAction) throw()
{
    ExtraInitActions* pExtra;
    {
        ExtraDataList* pList = arReference.spExtraList;
        BSAutoReadLock kLock(&pList->kExtraRWLock);
        pExtra = static_cast<ExtraInitActions*>(pList->kExtraData.GetExtraData(kInitActions));
    }
    if (pExtra)
    {
        InitActionI* pAction = apAction;
        if (pExtra->upHead && pAction)
        {
            if (pAction == pExtra->upHead.get())
            {
                pExtra->upHead = std::move(pAction->upNext);
            }
            else
            {
                UnlinkInitActionFunc kFunc = { pAction };
                pExtra->upHead->ForEach(kFunc);
            }
        }
        if (!pExtra->upHead)
        {
            ExtraDataList* pList = arReference.spExtraList;
            BSAutoWriteLock kLock(&pList->kExtraRWLock);
            pList->kExtraData.RemoveExtra(pExtra, true);
        }
    }
}
}   // namespace ns_ExtraInitActions_RemoveAction

// @f4 0x140044eb0  shared/extradata/ExtraInitActions.cpp:190
namespace ns_ExtraInitActions_SaveGame {
class ExtraInitActions;

void BGSSaveGameBuffer_ExpandBuffer(void* apThis, unsigned int auiMinSize);


// src: PDB 1.10.155
struct BGSSaveGameBuffer
{
    void** __vftable;              // 00
    BGSSaveLoadBuffer Buffer;      // 08
    unsigned int iBufferSize;      // 10
    unsigned int iBufferPosition;  // 14

    template <class T>
    void SaveSimpleData(T aData, unsigned int& rPosition)
    {
        rPosition = iBufferPosition + sizeof(T);
        if (rPosition > iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(this, rPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = rPosition;
    }

    void SaveData(const int* apData, unsigned int auiSize, unsigned int aUnusedMetaData, unsigned int& rPosition)
    {
        if (auiSize == sizeof(int))
            SaveSimpleData(*apData, rPosition);
        else
            SaveDataEndian(apData, auiSize, sizeof(int), aUnusedMetaData);
    }

    void SaveDataEndian(const void*, unsigned int, unsigned int, unsigned int);
};

// src: PDB 1.10.155
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PDB 1.10.155 - the table order of InitActionI_vtbl
class InitActionI
{
public:
    virtual ~InitActionI();                                                             // slot 0
    virtual unsigned int OnInit(TESObjectREFR* apRef);                                   // slot 1
    virtual unsigned int OnDetach(TESObjectREFR* apRef);                                 // slot 2
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);                          // slot 3
    virtual void LoadGame(BGSLoadFormBuffer* apLoadBuffer, ExtraInitActions* apParent);   // slot 4

    std::unique_ptr<InitActionI> upNext;   // 08
};

// src: PDB 1.10.155
class ExtraInitActions : public BSExtraData
{
public:
    std::unique_ptr<InitActionI> upHead;   // 18

    // src: PC_PDB_2019 0x140044eb0
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// Saves the action count, then asks every action to save itself.
void ExtraInitActions::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    int count;
    InitActionI* pAction = upHead.get();
    {
        int numActions = 0;
        for (; pAction != nullptr; pAction = pAction->upNext.get())
            ++numActions;
        count = numActions;
    }

    unsigned int uiPosition;
    apSaveGameBuffer->SaveData(&count, sizeof(count), 0, uiPosition);

    if (count != 0)
    {
        auto saveGame = [&apSaveGameBuffer](InitActionI* apAction) { apAction->SaveGame(apSaveGameBuffer); };
        for (pAction = upHead.get(); pAction != nullptr; pAction = pAction->upNext.get())
            saveGame(pAction);
    }
}
}   // namespace ns_ExtraInitActions_SaveGame

// @f4 0x140044f50  shared/extradata/ExtraInitActions.cpp:208
namespace ns_ExtraInitActions_LoadGame {
class ExtraInitActions;



namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned int auiKey, unsigned int auiStart);
}

class InitActionI
{
public:
    virtual ~InitActionI();
    virtual unsigned int OnInit(TESObjectREFR& arRef) = 0;
    virtual unsigned int OnDetach(TESObjectREFR& arRef) = 0;
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, ExtraInitActions& arExtra);

protected:
    static void Append(std::unique_ptr<InitActionI>& arupHead, std::unique_ptr<InitActionI> aupAction);
    friend class ExtraInitActions;
};



// Fixed-capacity hash map of creators keyed by type id.
template<class K, class V, unsigned int N>
class BSTStaticHashMapBase
{
public:
    struct Entry
    {
        K key;
        V value;
        Entry* pNext;
    };

    const Entry* Find(const K& akKey) const
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, akKey, 0);
        const Entry* found = 0;
        if (pTable) {
            const Entry* entry = &pTable[(uiSize - 1) & crc];
            if (entry && entry->pNext) {
                do {
                    if (entry->key == akKey) {
                        found = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return found;
    }

    bool GetAt(const K& akKey, V& arValue) const
    {
        const Entry* entry = Find(akKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }

    uint32_t uiUnknown00;   // meaning unknown
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
    Entry entries[N];       // fixed-capacity table storage
    Entry* pTable;
};

template<class K, class C, int N, template<class> class S>
class BSTFactoryManager : public S<BSTFactoryManager<K, C, N, S> >
{
public:
    uint64_t uiUnknown00;   // meaning unknown
    BSTStaticHashMapBase<K, const C*, N> creators;
};


class ExtraInitActions : public BSExtraData
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    std::unique_ptr<InitActionI> upHead;
};

// src: PC_PDB_2019 0x140044f50
void ExtraInitActions::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    typedef IBSTCreator<InitActionI> Creator;
    typedef BSTFactoryManager<unsigned int, Creator, 16, BSTSingletonImplicit> Factory;

    unsigned int count = 0;
    apLoadGameBuffer->LoadDataEndian(&count, 4, 4);
    for (unsigned int i = 0; i < count; ++i) {
        unsigned int type = 0;
        apLoadGameBuffer->LoadDataEndian(&type, 4, 4);
        InitActionI* action = 0;
        const Creator* creator;
        if (Factory::QInstance().creators.GetAt(type, creator) && creator)
            action = creator->Create();
        action->LoadGame(apLoadGameBuffer, *this);
        InitActionI::Append(upHead, std::unique_ptr<InitActionI>(action));
    }
}
}   // namespace ns_ExtraInitActions_LoadGame

// @f4 0x1400450a0  shared/extradata/ExtraInitActions.h:136
bool ExtraInitActions_lambda_71855aa1_operator_call(void* a, void* b) {
    void** vt = *(void***)b;
    void* self = b;
    void* arg = *(void**)a;
    ((void(*)(void*, void*))vt[1])(self, arg);
    return true;
}

// @f4 0x1400450d0  shared/extradata/ExtraInitActions.h:139
bool ExtraInitActions_lambda_6bf93371_operator_call(void* a, void* b) {
    void** vt = *(void***)b;
    void* self = b;
    void* arg = *(void**)a;
    ((void(*)(void*, void*))vt[2])(self, arg);
    return true;
}

// @f4 0x140045100  shared/extradata/ExtraInitActions.h:150
bool ExtraInitActions_lambda_1cdaeed7_operator_call(void* a, void* b) {
    void** vt = *(void***)b;
    void* self = b;
    void* arg = *(void**)a;
    ((void(*)(void*, void*))vt[5])(self, arg);
    return true;
}

// @f4 0x140045130  shared/extradata/ExtraInitActions.cpp:56
namespace ns_ExtraInitActions_lambda_0d0705f6_operator_call {
// A reference-counted object: the vtable slot 0 deletes it, the count is at +0x08.
// src: reasoned name
class InitActionI {
public:
    virtual void Delete(uint32_t uiFlags);   // +0x00
    long m_iRefCount;                        // +0x08
};

// An owning pointer: the release happens on destruction.  src: reasoned name
class NiPointer {
public:
    NiPointer() throw() : m_pObject(NULL) {}

    ~NiPointer() throw()
    {
        if (m_pObject != NULL)
            m_pObject->Delete(1);
    }

    NiPointer& operator=(NiPointer& other) throw()
    {
        if (this != &other)
        {
            InitActionI* pOld = m_pObject;
            InitActionI* pNew = other.m_pObject;
            other.m_pObject = NULL;
            if (pNew != pOld)
            {
                if (pOld != NULL)
                    pOld->Delete(1);
                m_pObject = pNew;
            }
        }
        return *this;
    }

    InitActionI* m_pObject;   // +0x00
};

// The source holder: the slot the pointer is taken from.  src: reasoned name
struct SourceHolder {
    NiPointer* m_pSlot0;   // +0x00
};

// The destination holder: the pointer slot at +0x08.  src: reasoned name
struct DestHolder {
    uint8_t m_pad00[0x08];
    NiPointer m_sp8;   // +0x08
};

// Moves the source pointer into the destination slot when it is still empty.
// src: reasoned name
bool ExtraInitActions_lambda_0d0705f6_operator_call(SourceHolder* pSource, DestHolder* pDest)
{
    if (pDest->m_sp8.m_pObject == NULL)
    {
        NiPointer temp;
        temp.m_pObject = pSource->m_pSlot0->m_pObject;
        pSource->m_pSlot0->m_pObject = NULL;
        pDest->m_sp8 = temp;
        return false;
    }

    return true;
}
}   // namespace ns_ExtraInitActions_lambda_0d0705f6_operator_call

// @f4 0x1400451d0  shared/extradata/ExtraInitActions.cpp:102
namespace ns_ExtraInitActions_lambda_660a9935_operator_call {
// src: PC_PDB_2019 0x1400451d0
// A node of the ExtraInitActions action list. Each node owns the next one.
class InitActionI
{
public:
    virtual ~InitActionI();

    std::unique_ptr<InitActionI> m_next;  // +0x08
};

// Stand-in for the closure the original source built as a lambda. It held a
// reference to the pointer that owns the action being looked for, and when it
// met the node owning that action it unlinked the action from the list.
class InitActionMatcher
{
public:
    bool ExtraInitActions_lambda_660a9935_operator_call(InitActionI* arTest);

private:
    std::unique_ptr<InitActionI>* m_action;
};

bool InitActionMatcher::ExtraInitActions_lambda_660a9935_operator_call(InitActionI* arTest)
{
    if (arTest->m_next.get() == m_action->get())
    {
        std::unique_ptr<InitActionI> unlinked = std::move((*m_action)->m_next);
        arTest->m_next = std::move(unlinked);
        return false;
    }

    return true;
}
}   // namespace ns_ExtraInitActions_lambda_660a9935_operator_call

// @f4 0x140045280  shared/extradata/ExtraInitActions.cpp:147
namespace ns_ExtraInitActions_lambda_363e0d7d_operator_call {
struct B {
    void** vtbl;
};

struct A {
    void* p;
    void** out;
};

bool ExtraInitActions_lambda_363e0d7d_operator_call(A* a, B* arAction)
{
    uint32_t v = reinterpret_cast<InitActionI*>(arAction)->GetType();
    if (v == *(uint32_t*)a->p)
        *a->out = arAction;
    return *a->out == nullptr;
}
}   // namespace ns_ExtraInitActions_lambda_363e0d7d_operator_call

// @f4 0x1400452e0  shared/extradata/ExtraInitActions.cpp:197
struct I {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3(void*);
};
struct Holder { void* ptr; };

bool ExtraInitActions_lambda_6acc13bd_operator_call(Holder* a, I* b)
{
    void* x = **(void***)a;
    b->vf3(x);
    return true;
}

// @f4 0x140045320  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool ExtraInitActions_lambda_b222343c_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x1400453a0  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool ExtraInitActions_lambda_bb11393c_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x140045430  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ExtraInitActions_lambda_d1e6bd98_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140045480  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ExtraInitActions_lambda_d1e6bd98_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140045500  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool ExtraInitActions_lambda_17289d9e_operator_call(void* context, void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x140045520  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool ExtraInitActions_lambda_17289d9e_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x1400455e0  shared/extradata/ExtraInitActions.h:77
namespace ns_InitActionI_ForEach_lambda_363e0d7d {
struct InitActionI {
    virtual void f0();
    virtual void OnInit();
    virtual void OnDetach();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void OnFinishLoadGame();
    virtual uint32_t GetType();
    InitActionI* upNext;
};
struct H { void* keyholder; InitActionI** out; };

void InitActionI_ForEach_lambda_363e0d7d(InitActionI* self, H* arFunc)
{
    while (self) {
        uint32_t v = self->GetType();
        uint32_t key = *(uint32_t*)arFunc->keyholder;
        if (v == key)
            *arFunc->out = self;
        if (*arFunc->out != nullptr)
            break;
        self = self->upNext;
    }
}
}   // namespace ns_InitActionI_ForEach_lambda_363e0d7d

// @f4 0x1400456d0  shared/extradata/ExtraInitActions.h:77
namespace ns_InitActionI_ForEach_lambda_6acc13bd {
// Walks a singly linked chain of listeners starting at a_first and hands each one the payload a_event points to.

struct EventPayload
{
	void* data;  // 00
};

struct InitActionI
{
	virtual void Unk00();
	virtual void OnInit();
	virtual void OnDetach();
	virtual void Notify(void* a_data);

	InitActionI* upNext;  // 08
    void ForEach(EventPayload** a_event);
};

void InitActionI::ForEach(EventPayload** arFunc)
{
	for (InitActionI* listener = this; listener; listener = listener->upNext)
		listener->Notify((*arFunc)->data);
}
}   // namespace ns_InitActionI_ForEach_lambda_6acc13bd

// @f4 0x140045720  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_IBSTCreator_InitActionI_ExtraInitActions {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_IBSTCreator_InitActionI_ExtraInitActions(TableHeader* table, TableEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	TableEntry* found = NULL;
	if (apTable)
	{
		TableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *aKey)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*aValue = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_IBSTCreator_InitActionI_ExtraInitActions

// @f4 0x140045790  bscore/BSTScatterTable.h:962
struct MapEntry {
    void* key;
    void* value;
    MapEntry* next;
};

struct HashMapWithCallbacks {
    uint8_t unk0000[0x198];
    MapEntry* buckets;
};

struct ExtendedMap {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint8_t unk18[0x180];
    MapEntry* buckets;
};

typedef void (*EntryCallback)(MapEntry* entry, void** value);

void BSTScatterTableBase_KillTable_InitActionI(ExtendedMap* map, EntryCallback callback, bool freeBuckets)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    callback(entry, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}

// @f4 0x140045a90  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_InitActionI {
struct Entry
{
    uint64_t key;                     // 0x00
    char value[0x8];                  // 0x08
    Entry* next;            // 0x10: null when the slot is empty
};

struct Table
{
    uint32_t pad000;
    uint32_t capacity;                // 0x04
    uint32_t free;                    // 0x08
    uint32_t grow;                    // 0x0C
    char pad010[0x198 - 0x10];
    Entry* entries;         // 0x198
};

void BSTScatterTableKernel_NoOpFunctor_InitActionI(Entry* entry, void* value);

// Destroys every used entry and resets the table to empty.
void BSTScatterTableBase_dtor_InitActionI(Table* table)
{
    Entry* entry = table->entries;
    if (entry)
    {
        uint32_t count = table->capacity;
        while (count--)
        {
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_InitActionI(entry, entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        table->capacity = 0;
        table->free = 0;
        table->entries = 0;
    }
    else
    {
        table->capacity = 0;
        table->free = 0;
    }
    table->grow = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_InitActionI

// @f4 0x140045b90  VC/Memory:1381
namespace ns_std_unique_ptr_operator_assign_InitActionI_unique_ptr {
struct InitActionI { virtual void vf0(uint32_t); };
struct S { InitActionI* ptr; };

S* std_unique_ptr_operator_assign_InitActionI_unique_ptr(S* self, S* _Right)
{
    if (self != _Right) {
        InitActionI* p = _Right->ptr;
        _Right->ptr = nullptr;
        InitActionI* q = self->ptr;
        if (p != q) {
            if (q)
                q->vf0(1);
            self->ptr = p;
        }
    }
    return self;
}
}   // namespace ns_std_unique_ptr_operator_assign_InitActionI_unique_ptr

// @f4 0x140045be0  VC/Memory:1310
namespace ns_std_unique_ptr_operator_assign_InitActionI_nullptr_t {
struct InitActionI { virtual void vf0(uint32_t); };
struct S { InitActionI* obj; };

S* std_unique_ptr_operator_assign_InitActionI_nullptr_t(S* self)
{
    if (self->obj) {
        self->obj->vf0(1);
        self->obj = nullptr;
    }
    return self;
}
}   // namespace ns_std_unique_ptr_operator_assign_InitActionI_nullptr_t

// @f4 0x140045c60
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_InitActionI {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<uint, IBSTCreator<InitActionI>*>: one slot of the hash table.
struct UintIBSTCreatorInitActionIEntry {
    uint32_t key;
    void* value;
    UintIBSTCreatorInitActionIEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintIBSTCreatorInitActionIEntry* BSTScatterTableEntry_scalar_deleting_dtor_InitActionI(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintIBSTCreatorInitActionIEntry* UintIBSTCreatorInitActionIEntry::BSTScatterTableEntry_scalar_deleting_dtor_InitActionI(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_InitActionI

// @f4 0x140045cb0
namespace ns_ExtraInitActions_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);

inline void ReleaseMemory(void* object)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
}

class BSExtraData
{
public:
    virtual ~BSExtraData() throw() {}
    BSExtraData* next;
    uint8_t type;
    uint32_t flags;
};


struct OwnedInitActions
{
    InitActionI* actions;

    void Reset()
    {
        if (actions)
        {
            delete actions;
            actions = 0;
        }
    }

    __forceinline ~OwnedInitActions() throw()
    {
        delete actions;
    }
};

class ExtraInitActions : public BSExtraData
{
public:
    __forceinline virtual ~ExtraInitActions() throw()
    {
        initialActions.Reset();
    }

    ExtraInitActions* ExtraInitActions_scalar_deleting_dtor(uint32_t flags);

private:
    OwnedInitActions initialActions;
};

ExtraInitActions* ExtraInitActions::ExtraInitActions_scalar_deleting_dtor(uint32_t flags)
{
    this->ExtraInitActions::~ExtraInitActions();
    if (flags & 1)
    {
        ReleaseMemory(this);
    }
    return this;
}
}   // namespace ns_ExtraInitActions_scalar_deleting_dtor

// @f4 0x140045d70  bssystem/bstcreatefactory.h:79
class BSFixedString;
class FactoryManager;

FactoryManager* BSTSingletonImplicit_QInstance_InitActionI();
FactoryCreator* BSTFactoryManager_GetFactory_InitActionI(FactoryManager* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator* creator = BSTFactoryManager_GetFactory_InitActionI(BSTSingletonImplicit_QInstance_InitActionI(), name);
    if (creator)
        result = creator->Create();
    return result;
}

// @f4 0x140045de0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_IBSTCreator_InitActionI_ExtraInitActions_2 {
// One entry of the hash map: key, value, chain link.
struct Entry {
    uint32_t key;            // 00
    void* value;             // 08
    Entry* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry* sentinel;   // 10 (end of chain)

    Entry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_IBSTCreator_InitActionI_ExtraInitActions_2(Entry* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry* ScatterTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_IBSTCreator_InitActionI_ExtraInitActions_2(Entry* apTable, uint32_t aHashValue, const uint32_t& aKey)
{
    Entry* result = NULL;
    if (apTable != NULL)
    {
        Entry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == aKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_IBSTCreator_InitActionI_ExtraInitActions_2

// @f4 0x140045e40  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_InitActionI {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry { uint32_t key; void* value; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0x180];
    Entry* entries;

    __forceinline Entry* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table get: copies the mapped value out when the key is present)
bool ScatterTableGet(Table* table, const uint32_t& aKey, void*& aValue)
{
    Entry* entry = table->find(aKey);
    bool found = entry != 0;
    if (found)
        aValue = entry->value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_InitActionI

// @f4 0x140045f40  bssystem/bstfactory.h:124
namespace ns_BSTFactoryManager_GetFactory_InitActionI {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry { uint32_t key; void* value; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0x180];
    Entry* entries;

    __forceinline Entry* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    Table table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* table, const uint32_t& arName)
{
    void* value = 0;
    Entry* e = table->table.find(arName);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_BSTFactoryManager_GetFactory_InitActionI

// @f4 0x140046000  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_InitActionI()
{
}

// @f4 0x140046010  shared/extradata/ExtraInitActions.h:129
namespace ns_ExtraInitActions_QEmpty {
class NiRefObject {
public:
    bool ExtraInitActions_QEmpty();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::ExtraInitActions_QEmpty()
{
    return reference == 0;
}
}   // namespace ns_ExtraInitActions_QEmpty

// @f4 0x140046020  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_QInstance_InitActionI {
// src: PC_PDB_2019 0x140046020
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<InitActionI>,64,BSTSingletonImplicit> >::QInstance

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);


// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char BSTScatterTableKernel_deadbeef_InitActionI;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&BSTScatterTableKernel_deadbeef_InitActionI), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[N];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<InitActionI>, 16, BSTSingletonImplicit> InitActionFactory;

extern unsigned int BSTSingletonImplicit_initBarrier_InitActionI;
extern uint32_t BSTSingletonImplicit_local_static_guard_InitActionI;
extern InitActionFactory BSTSingletonImplicit_instance_InitActionI;
void atexit_BSTSingletonImplicit_instance_InitActionI();

template <>
InitActionFactory& BSTSingletonImplicit<InitActionFactory>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = BSTSingletonImplicit_initBarrier_InitActionI;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&BSTSingletonImplicit_initBarrier_InitActionI, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = BSTSingletonImplicit_initBarrier_InitActionI;
            } while (uiBarrier == 1);
        }
    }

    if (!(BSTSingletonImplicit_local_static_guard_InitActionI & 1))
    {
        BSTSingletonImplicit_local_static_guard_InitActionI |= 1;
        new (&BSTSingletonImplicit_instance_InitActionI) InitActionFactory;
        atexit(atexit_BSTSingletonImplicit_instance_InitActionI);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_InitActionI = 2;
    }
    return BSTSingletonImplicit_instance_InitActionI;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_InitActionI

// @f4 0x140046150  shared/extradata/ExtraDataList.h:858
namespace ns_ExtraDataList_RemoveExtra_BSExtraData {

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* l) throw() : lock(l) { lock->LockForWrite(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

class BSExtraData;

struct BaseExtraList
{
    void RemoveExtra(BSExtraData* extra, bool deleteIt) throw();

    char data[0x18];
};

class ExtraDataList
{
public:
    void RemoveExtra(BSExtraData* extra, bool deleteIt);

    char pad00[8];
    BaseExtraList extraData;        // 0x08
    BSReadWriteLock extraLock;      // 0x20
};

void ExtraDataList::RemoveExtra(BSExtraData* apExtra, bool abDelete)
{
    BSAutoWriteLock guard(&extraLock);
    extraData.RemoveExtra(apExtra, abDelete);
}
}   // namespace ns_ExtraDataList_RemoveExtra_BSExtraData

// @f4 0x140046280  VC/Memory:1432
namespace ns_std_unique_ptr_InitActionI_std_default_delete_InitActionI_reset {
struct InitActionI
{
    virtual void unknown000(int value);
};

void std_unique_ptr_InitActionI_std_default_delete_InitActionI_reset(InitActionI** target, InitActionI* _Ptr)
{
    InitActionI* previous = *target;
    if (_Ptr != previous)
    {
        if (previous != NULL)
            previous->unknown000(1);
        *target = _Ptr;
    }
}
}   // namespace ns_std_unique_ptr_InitActionI_std_default_delete_InitActionI_reset

// @f4 0x1429a2760  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ExtraInitActions();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ExtraInitActions()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ExtraInitActions);
}

// @f4 0x1429a2770  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ExtraInitActions();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ExtraInitActions()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ExtraInitActions);
}

// @f4 0x1429a2780  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_ExtraInitActions[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ExtraInitActions()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ExtraInitActions, 0);
}

// @f4 0x142b52740
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ExtraInitActions()
{
}

// @f4 0x142b52750
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ExtraInitActions()
{
}

// @f4 0x142b52760
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char instance_at_8_ExtraInitActions;
void BSTScatterTableBase_dtor_InitActionI(void *object);

void atexit_BSTSingletonImplicit_instance_InitActionI() { BSTScatterTableBase_dtor_InitActionI(&instance_at_8_ExtraInitActions); }
