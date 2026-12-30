// Functions of shared/tesforms/character/TESIdleManager in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <stdlib.h>
#include "BSTArray.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include <new>
#include "BSTSingletonSDM.h"
#include "BSFixedString.h"
#include "shared/TESCondition.h"
#include "shared/NiTMallocInterface.h"
#include "TESObjectREFR.h"
#include "TESFileContainer.h"
#include "types/BGSAction.h"
#include "types/TESConditionItem.h"
#include "types/BGSStoryEvent.h"
#include "Actor.h"
#include "shared/BGSPackageDataList.h"
#include "types/ScrapHeap.h"
#include "types/IDLE_DATA.h"

// @f4 0x1405aa020  shared/tesforms/character/TESIdleManager.cpp:53
namespace ns_IDLE_ANIM_ROOT_ctor {

class BSFixedString
{
public:
	BSFixedString();
	BSFixedString(const char* apString);
	~BSFixedString();
	BSFixedString& operator=(BSFixedString&& arString);

	const char* pData;
};

template <class T>
class NiTMallocInterface
{
public:
	static T* Allocate(unsigned int uiNumElements) { return static_cast<T*>(malloc(sizeof(T) * uiNumElements)); }
};

template <class T, class TAlloc>
class NiTLargeArray
{
public:
	NiTLargeArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1)
	{
		m_uiMaxSize = uiMaxSize;
		m_uiGrowBy = uiGrowBy;
		m_uiSize = 0;
		m_uiESize = 0;
		if (m_uiMaxSize > 0)
		{
			m_pBase = TAlloc::Allocate(m_uiMaxSize);
		}
		else
		{
			m_pBase = 0;
		}
	}
	virtual ~NiTLargeArray();

	void SetSize(unsigned int uiMaxSize);
	void SetGrowBy(unsigned int uiGrowBy) { m_uiGrowBy = uiGrowBy; }

	T* m_pBase;
	unsigned int m_uiMaxSize;
	unsigned int m_uiSize;
	unsigned int m_uiESize;
	unsigned int m_uiGrowBy;
};

class NiFormArray : public NiTLargeArray<TESForm*, NiTMallocInterface<TESForm*> >
{
public:
	virtual ~NiFormArray();
};

// The number of action animations (no symbol yet).
extern unsigned int BGSAction_uiActionCount;

struct IDLE_ANIM_ROOT
{
	IDLE_ANIM_ROOT(const char* apBehaviorGraphName);

	NiFormArray ActionAnimA;
	NiFormArray LooseAnimA;
	BSFixedString BehaviorGraphName;
};

// src: PC_PDB_2019 0x1405aa020
IDLE_ANIM_ROOT::IDLE_ANIM_ROOT(const char* apBehaviorGraphName)
{
	BehaviorGraphName = BSFixedString(apBehaviorGraphName);
	ActionAnimA.SetSize(BGSAction_uiActionCount);
	ActionAnimA.SetGrowBy(1);
	LooseAnimA.SetSize(1);
	LooseAnimA.SetGrowBy(1);
}
}   // namespace ns_IDLE_ANIM_ROOT_ctor

// @f4 0x1405aa3b0  shared/tesforms/character/TESIdleManager.cpp:221
namespace ns_TESIdleManager_InitLoadedIdles {
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    TESFileArray* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    bool GetInitialized() const { return (formFlags >> 3) & 1; }
    void InitItem();
};

class TESIdleForm : public TESForm {
public:
    bool InitParents(bool abForcePrevOnNext);
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    struct IteratorBase {
        ~IteratorBase() {}
    };
    class iterator : public IteratorBase {
    public:
        T *current;
        iterator(T *p) : current(p) {}
        T &operator*() const { return *current; }
        iterator &operator++() {
            ++current;
            return *this;
        }
        bool operator!=(const iterator &other) const { return current != other.current; }
    };
    T *entries() const { return static_cast<T *>(data); }
    iterator begin() const { return size == 0 ? 0 : entries(); }
    iterator end() const { return size == 0 ? 0 : entries() + size; }
    T *RemoveFast(T *it, unsigned int count = 1) {
        unsigned int index = static_cast<unsigned int>(it - entries());
        unsigned int remaining = size - index - count;
        unsigned int moveCount = remaining < count ? remaining : count;
        MoveItems(data, index, size - moveCount, moveCount, sizeof(T));
        size -= count;
        return size == 0 ? 0 : entries() + index;
    }
};

class TESIdleManager {
public:
    char singleton[8];
    char IdleArrayMap[0x28];
    BSTArray<TESIdleForm *> LoadedIdleArray;
    void InitLoadedIdles();
};

// src: PC_PDB_2019 0x1405aa3b0
void TESIdleManager::InitLoadedIdles() {
    BSTArray<TESIdleForm *> *pArray = &LoadedIdleArray;
    for (BSTArray<TESIdleForm *>::iterator it = pArray->begin(); pArray && it != pArray->end();) {
        TESIdleForm *pIdle = *it;
        if (pIdle && !pIdle->GetInitialized()) {
            pIdle->InitItem();
            ++it;
        } else {
            it = pArray->RemoveFast(it.current);
        }
    }
    for (BSTArray<TESIdleForm *>::iterator it = pArray->begin(); pArray && it != pArray->end();) {
        TESIdleForm *pIdle = *it;
        if (pIdle && pIdle->InitParents(false))
            it = pArray->RemoveFast(it.current);
        else
            ++it;
    }
}
}   // namespace ns_TESIdleManager_InitLoadedIdles

// @f4 0x1405aa690  shared/tesforms/character/TESIdleManager.cpp:281
namespace ns_TESIdleManager_DestroyRootIdleArrays {
extern void NiFree_NiMemoryDefines(void*);
template<class T,class A>class NiTLargeArray {public:virtual ~NiTLargeArray(){NiFree_NiMemoryDefines(data);}T* data;unsigned int capacity,size,filled,growth;T NiFormArray_GetFormAt(unsigned int);};
struct String {void* field0;void BSFixedString_dtor();~String(){BSFixedString_dtor();}};
extern MemoryManager MemoryManager_Instance_cbuffer;extern int MemoryManager_Instance_uiinitFence;void MemoryManager_UpdateInitState(MemoryManager*,int*);
struct Value {NiTLargeArray<TESForm*,NiTMallocInterface<TESForm*>> first,second;String name;static void operator delete(void* p){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.Deallocate(p,false);}};
struct Node {Node* next;unsigned __int64 key;Value* value;};
struct Map {virtual void slot0();virtual unsigned int Hash(unsigned __int64)const;unsigned int buckets;Node** table;unsigned int count;Node* First()const{for(unsigned int i=0;i<buckets;++i)if(table[i])return table[i];return 0;}void Next(Node*& pos,Value*& value)const{Node* item=pos;value=item->value;if(item->next){pos=item->next;return;}unsigned int i=Hash(item->key);for(++i;i<buckets;++i){item=table[i];if(item){pos=item;return;}}pos=0;}void NiTMapBase_RemoveAll_IDLE_ANIM_ROOT();};
struct OwnedPointers:BSTArrayHeapAllocator,BSTArrayBase {TESForm** begin(){if(!size)return 0;return (TESForm**)data;}TESForm** end(){if(!size)return 0;return (TESForm**)data+size;}void Clear(){for(TESForm** p=begin(),**last=end();p!=last;++p)if(*p)delete *p;if(data){Deallocate();size=0;}}};
struct TESIdleManager {void* field0;Map map;void* field28;OwnedPointers extras;void TESIdleManager_DestroyRootIdleArrays();};
void TESIdleManager::TESIdleManager_DestroyRootIdleArrays(){Node* pos=map.First();while(pos){Value* value;map.Next(pos,value);if(value){unsigned int count=value->first.size;for(unsigned int i=0;i<count;++i){TESForm* form=value->first.NiFormArray_GetFormAt(i);if(form)delete form;}count=value->second.size;for(unsigned int i=0;i<count;++i){TESForm* form=value->second.NiFormArray_GetFormAt(i);if(form)delete form;}delete value;}}extras.Clear();map.NiTMapBase_RemoveAll_IDLE_ANIM_ROOT();}
}   // namespace ns_TESIdleManager_DestroyRootIdleArrays

// @f4 0x1405ab520  shared/tesforms/character/TESIdleManager.cpp:810
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESIdleManager_CollectIdles_TESObjectREFR {
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESIdleForm;
struct ConditionCheckParams;


class TESQuest;
struct ConditionCheckParams
{
    ConditionCheckParams(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef, const TESForm* apForm);
    TESObjectREFR* pActionRef;					// 0x0
    TESObjectREFR* pTargetRef;					// 0x8
    const TESQuest* pScopeQuest;					// 0x10
    const BGSStoryEvent* pScopeEvent;					// 0x18
    Actor* pScopeActor;							// 0x20
    const BGSPackageDataList* pRunningPackageData;			// 0x28
    void* pObjectTemplateItem;					// 0x30
    const TESForm* pExtraForms[5];				// 0x38
    uint32_t uiExtraFormCount;					// 0x60
    bool bOutDispFailure;						// 0x64
    uint8_t unknown065[3];
};

class TESCondition
{
public:
    bool IsTrue(ConditionCheckParams& arParams) const;
    TESConditionItem* pHead;	// 0x0
};

class NiFormArray
{
public:
    virtual ~NiFormArray();
    TESForm* GetFormAt(uint32_t auiIndex) const;

    TESForm** pFormData;		// 0x8
    uint32_t uiAllocSize;		// 0x10
    uint32_t uiSize;			// 0x14
    uint32_t m_uiESize;		// 0x18
    uint32_t m_uiGrowBy;		// 0x1c
};

class IDLE_ANIM_ROOT
{
public:
    NiFormArray ActionAnimA;				// 0x0
    NiFormArray LooseAnimA;					// 0x20
    BSFixedString BehaviorGraphName;		// 0x40
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray()
    {
        InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), 17, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
    struct Iterator
    {
        T* pCur;
        Iterator(T* apCur = 0) : pCur(apCur) {}
        T& operator*() const { return *pCur; }
        Iterator& operator++() { ++pCur; return *this; }
        bool operator!=(const Iterator& aRhs) const { return pCur != aRhs.pCur; }
    };
    Iterator begin() { return Iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    Iterator end() { return Iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
    void Clear()
    {
        if (data)
            size = 0;
    }
    uint32_t Add(const T& arItem)
    {
        uint32_t uiCapacity = capacity;
        uint32_t uiIndex;
        {
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
            uiIndex = AddUninitialized(functor, uiCapacity, sizeof(T));
        }
        if (uiIndex != uint32_t(-1))
        {
            T* pSlot = static_cast<T*>(data) + uiIndex;
            if (pSlot)
                *pSlot = arItem;
        }
        return uiIndex;
    }
};

struct CollectIdleFunctor;

void TESIdleForm_ForEachIdle_lambda_75c70356(const TESIdleForm* apIdleForm, CollectIdleFunctor& arFunctor);	// TESIdleForm::ForEachIdle<lambda> (src: PDB 1.10.155 0x1405ac6e0)

class TESIdleForm : public TESForm
{
public:
    bool CheckIdleEvent() const;

    TESCondition Conditions;		// 0x20
    uint8_t unknown028[8];			// 0x28
    NiFormArray* pChildIdles;		// 0x30
    TESIdleForm* pParentIdle;		// 0x38
    TESIdleForm* pPrevIdle;			// 0x40
    uint8_t unknown048[0x28];		// 0x48
};

struct CollectIdleFunctor
{
    TESObjectREFR* actionRef;
    TESObjectREFR** targetRef;
    BSScrapArray<const TESIdleForm*>* idleArray;

    bool operator()(const TESIdleForm* apIdleForm) const
    {
        ConditionCheckParams params(actionRef, *targetRef, 0);
        int result = apIdleForm->Conditions.IsTrue(params) ? 1 : 0;
        if (result == 1)
        {
            if (apIdleForm->CheckIdleEvent())
                idleArray->Add(apIdleForm);
        }
        return result == 1;
    }
};


class TESIdleManager : public BSTSingletonSDM<TESIdleManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    bool CollectIdles(TESObjectREFR& arActionRef, TESObjectREFR* apTargetRef, const BGSAction& arAction, BSScrapArray<const TESIdleForm*>& arIdleArray);	// src: PC_PDB_2019 0x1405ab520
    bool GetIdleAnimRootOverrides(const TESObjectREFR& arActionRef, BSScrapArray<IDLE_ANIM_ROOT*>& arAnimRootArray) const;
    IDLE_ANIM_ROOT* GetIdleAnimRoot(const TESObjectREFR& arActionRef) const;

    uint8_t unknown008[0x28];	// 0x8 IdleArrayMap
    uint8_t unknown030[0x18];	// 0x30 LoadedIdleArray
};

bool TESIdleManager::CollectIdles(TESObjectREFR& arActionRef, TESObjectREFR* apTargetRef, const BGSAction& arAction, BSScrapArray<const TESIdleForm*>& arIdleArray)
{
    arIdleArray.Clear();

    BSScrapArray<IDLE_ANIM_ROOT*> animRootArray;
    GetIdleAnimRootOverrides(arActionRef, animRootArray);

    IDLE_ANIM_ROOT* animRoot = GetIdleAnimRoot(arActionRef);
    if (animRoot)
    {
        int32_t iRootIndex = -1;
        uint32_t i = 0;
        if (animRootArray.size > 0)
        {
            IDLE_ANIM_ROOT** pAnimRoot = static_cast<IDLE_ANIM_ROOT**>(animRootArray.data);
            for (; i < animRootArray.size && iRootIndex == -1; ++i, ++pAnimRoot)
            {
                if (*pAnimRoot == animRoot)
                    iRootIndex = static_cast<int32_t>(i);
            }
        }
        if (iRootIndex == -1)
            animRootArray.Add(animRoot);
    }

    for (IDLE_ANIM_ROOT* pAnimRoot : animRootArray)
    {
        TESIdleForm* idleForm = static_cast<TESIdleForm*>(pAnimRoot->ActionAnimA.GetFormAt(arAction.uiIndex));
        if (idleForm && ((uint8_t)(idleForm->iFormFlags >> 5) & 1) == 0)
        {
            CollectIdleFunctor functor = { &arActionRef, &apTargetRef, &arIdleArray };

            bool result = functor(idleForm);
            if (result == true)
            {
                if (idleForm->pChildIdles)
                {
                    uint32_t uiChildIndex = 0;
                    bool bFinished = false;	// Q14: loop finished flag, kept for the bytes (the PDB lists no such local)
                    do
                    {
                        if (uiChildIndex >= idleForm->pChildIdles->uiSize)
                            break;
                        TESIdleForm* childIdle = static_cast<TESIdleForm*>(idleForm->pChildIdles->pFormData[uiChildIndex]);
                        if (childIdle)
                            TESIdleForm_ForEachIdle_lambda_75c70356(childIdle, functor);
                        ++uiChildIndex;
                    } while (!bFinished);
                }
            }
        }
    }

    return arIdleArray.size != 0;
}
}   // namespace ns_TESIdleManager_CollectIdles_TESObjectREFR
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1405abdd0  shared/tesforms/character/TESIdleManager.cpp:848
namespace ns_GetEventsFromIdles {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class TESFile;
class NiFormArray;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::SetAllocSize  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, const Unknown_Functor& functor, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);

    const char* data;
};




// An idle animation form.  src: PC_PDB_2019 TESIdleForm
class TESIdleForm : public TESForm {
public:
    TESCondition Conditions;
    IDLE_DATA data;
    NiFormArray* pChildIdles;
    TESIdleForm* pParentIdle;
    TESIdleForm* pPrevIdle;
    BSFixedString BehaviorGraphName;
    BSFixedString AnimEventName;
    BSFixedString AnimFileName;
};

// A BSScrapArray<TESIdleForm*>.  src: PC_PDB_2019 0x1405abdd0 (parameter type)
class Unknown_IdleArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    TESIdleForm* const& operator[](uint32_t index) const { return static_cast<TESIdleForm* const*>(pBuffer)[index]; }
};

// A BSScrapArray<BSFixedString>.  src: PC_PDB_2019 0x1405abdd0 (parameter type)
class Unknown_EventArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Reserve(uint32_t count)
    {
        uint32_t newSize = size + count;
        if (newSize > uiAllocSize) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
            functor.allocator = this;
            BSTArrayBase_SetAllocSize(this, functor, uiAllocSize, newSize, sizeof(BSFixedString));
        }
    }

    void Add(const BSFixedString& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(BSFixedString));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<BSFixedString*>(pBuffer) + index) BSFixedString(item);
        }
    }
};

// Adds the animation event of each idle to arOutEvents.  src: PC_PDB_2019 0x1405abdd0 (GetEventsFromIdles, in an anonymous namespace)
void GetEventsFromIdles(const Unknown_IdleArray& arIdles, Unknown_EventArray& arOutEvents)
{
    arOutEvents.Reserve(arIdles.size);
    for (uint32_t i = 0; i < arIdles.size; ++i) {
        if (arIdles[i]) {
            arOutEvents.Add(arIdles[i]->AnimEventName);
        }
    }
}
}   // namespace ns_GetEventsFromIdles

// @f4 0x1405ac280  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_88342bdd {
extern "C" void TESForm_InitItem(void* form);

struct TESForm {
    uint8_t pad00[0x10];
    uint32_t formFlags;
};

struct Ctx {
    int operator()(TESForm* form, bool& remove) const {
        if (!form || ((uint8_t)(form->formFlags >> 3) & 1)) {
            remove = true;
            return 1;
        }
        TESForm_InitItem(form);
        remove = false;
        return 1;
    }
};

struct Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    TESForm** Data() const { return static_cast<TESForm**>(data); }

    struct Iter {
        TESForm** ptr;
        Iter(TESForm** p) : ptr(p) {}
        ~Iter() {}
        bool operator!=(const Iter& o) const { return ptr != o.ptr; }
    };

    Iter begin() const { return Iter(size == 0 ? 0 : Data()); }
    Iter end() const { return Iter(size == 0 ? 0 : Data() + size); }

    void ForEachRemovable(Ctx& ctx, bool fastRemove);
};

// Initializes valid non-initialized forms and removes null or already-initialized entries.
// src: PC_PDB_2019 0x1405ac280
void Array::ForEachRemovable(Ctx& aFunctor, bool abRemoveFast) {
    Iter it = begin();
    int res = 1;
    while (it != end() && res == 1) {
        bool remove = false;
        res = aFunctor(*it.ptr, remove);
        if (remove) {
            uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
            if (abRemoveFast) {
                uint32_t count = 1;
                uint32_t remain = size - idx - 1;
                if (remain < count) {
                    count = remain;
                }
                MoveItems(data, idx, size - count, count, sizeof(TESForm*));
                it.ptr = (--size == 0) ? 0 : (Data() + idx);
            } else {
                if (size == 1) {
                    if (data) {
                        size = 0;
                        it.ptr = 0;
                        continue;
                    }
                } else {
                    MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(TESForm*));
                    --size;
                }
                it.ptr = (size == 0) ? 0 : (Data() + idx);
            }
        } else {
            ++it.ptr;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_88342bdd
