#define BSSIMPLELIST_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSNonReentrantSpinLock.h"
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "BSTSingletonImplicit.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSExtraData.h"
#include "NiPoint3.h"
#include "shared/BSTSetKeyValuePolicy.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/BSCullingProcess.h"
#include "types/Calendar.h"
template<class T0, class T1> class BSPointerHandle : public T1 {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) { this->iBits = o.iBits; }
    bool operator!() const { return this->iBits == 0; }
    bool operator==(const BSPointerHandle& o) const { return this->iBits == o.iBits; }
};
#include "MemoryManager.h"
#include "NiPointer.h"
#include <intrin.h>
inline void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }

class NiNode;
class TESObjectREFR;
class TESObjectCELL;
class TESWorldSpace;
class Actor;
class PlayerCharacter;
class ShadowSceneNode;
class BGSLoadedReferenceCollection;
class BGSObjectVisibilityManager;
class TES;
class ProcessLists;
class ModelLoader;
class TaskQueueInterface;
enum IO_TASK_PRIORITY {};
enum MEM_CONTEXT {};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

namespace BSCRC32 {
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiVal, unsigned int auiSeed);
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiVal, unsigned int auiSeed);
}

struct ExtraDataList {
    BSExtraData* GetByType(unsigned char acType);
    bool HasExtra(unsigned char acType) const;
    void SetPersistentCell(TESObjectCELL* apCell);
};


template <class T>
struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(const T& aKey) {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(aKey), 0);
        return uiCRC;
    }
};

template <class K, class T, class Policy>
struct BSTScatterTableEntry {
    K key;
    BSTScatterTableEntry* pNext;
};


template <class K, class T, class Policy, class HashPolicy, class Allocator, int MinSize>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef T mapped_type;
    typedef BSTScatterTableEntry<K, T, Policy> entry_type;
};

template <class Traits>
struct BSTScatterTableKernel {
    struct NoOpPreviousValueFunctor {};

    template <class Functor>
    bool SetAt(typename Traits::entry_type* apEntries, unsigned int auiHash, const typename Traits::key_type& aKey, const typename Traits::mapped_type& aVal, Functor& aFunctor) {
        if (!apEntries)
            return false;
        unsigned int uiSize = reinterpret_cast<unsigned int*>(this)[1];
        unsigned int& rFreeCount = reinterpret_cast<unsigned int*>(this)[2];
        unsigned int& rFreeIdx = reinterpret_cast<unsigned int*>(this)[3];
        typename Traits::entry_type* pSentinel = reinterpret_cast<typename Traits::entry_type**>(this)[2];
        unsigned int uiMask = uiSize - 1;
        typename Traits::entry_type* pHome = &apEntries[auiHash & uiMask];
        if (!pHome->pNext) {
            pHome->key = aKey;
            pHome->pNext = pSentinel;
            --rFreeCount;
            return true;
        }
        typename Traits::entry_type* pCur = pHome;
        do {
            if (pCur->key == aKey) {
                pCur->key = aVal;
                return true;
            }
            pCur = pCur->pNext;
        } while (pCur != pSentinel);
        if (!rFreeCount)
            return false;
        unsigned int uiProbe = rFreeIdx;
        while (apEntries[uiProbe].pNext) {
            uiProbe = (uiProbe + 1) & uiMask;
        }
        rFreeIdx = uiProbe;
        typename Traits::entry_type* pFree = &apEntries[uiProbe];
        unsigned int uiOtherHash = 0;
        BSCRC32::GenerateCRC(uiOtherHash, reinterpret_cast<unsigned __int64>(pHome->key), 0);
        typename Traits::entry_type* pOtherHome = &apEntries[uiOtherHash & uiMask];
        if (pOtherHome == pHome) {
            pFree->key = aKey;
            pFree->pNext = pHome->pNext;
            pHome->pNext = pFree;
        } else {
            typename Traits::entry_type* pPrev = pOtherHome;
            while (pPrev->pNext != pHome) {
                pPrev = pPrev->pNext;
            }
            pFree->key = pHome->key;
            pFree->pNext = pHome->pNext;
            pPrev->pNext = pFree;
            pHome->key = aKey;
            pHome->pNext = pSentinel;
        }
        --rFreeCount;
        return true;
    }
};

template <class Traits>
struct BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    unsigned char pad0[0x04];
    unsigned int uiSize;            // +0x04
    unsigned char pad8[0x08];
    typename Traits::entry_type* pSentinel; // +0x10
    unsigned char pad18[0x08];
    typename Traits::entry_type* pEntries;  // +0x20

    friend class TESObjectCELL;
private:
    void Rehash();
};

typedef BSTScatterTableTraits<
    unsigned int,
    unsigned int,
    BSTSetKeyValuePolicy,
    BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTSetKeyValuePolicy> >,
    8> FormIDSetTraits;

typedef BSTScatterTableTraits<
    TESObjectREFR*,
    TESObjectREFR*,
    BSTSetKeyValuePolicy,
    BSTScatterTableDefaultHashPolicy<TESObjectREFR*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR*, TESObjectREFR*, BSTSetKeyValuePolicy> >,
    8> RefPtrSetTraits;

struct BSExtraDataMap {
    unsigned char pad0[0x20];
    BSTScatterTableBase<FormIDSetTraits> kFormIDs;   // +0x20 (uiSize +0x24, pSentinel +0x30, pEntries +0x40)
    unsigned char pad48[0x20];
    BSTScatterTableBase<RefPtrSetTraits> kRefs;      // +0x68 (pEntries +0x88)
};

class TESWorldSpace {
public:
    void AddToPersistentRefData(TESObjectREFR* apRef);
};

class PlayerCharacter {
public:
    bool IsSleepingorResting();
};

class ShadowSceneNode {
public:
    void ProcessQueuedLights(BSCullingProcess* apCull);
};

class BGSLoadedReferenceCollection {
public:
    void AddReference(TESObjectREFR* apRef);
};

class BGSObjectVisibilityManager {
public:
    void AddReference(TESObjectREFR& arRef);
};

class TES {
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abIgnoreGrid);
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL* apCell, NiPoint3* apPos);
};


class ProcessLists {
public:
    void AddActorToTempChangeList(Actor* apActor);
};

class ModelLoader {
public:
    void QueueReference(TESObjectREFR* apRef, IO_TASK_PRIORITY aePriority, bool abForce);
};

class TaskQueueInterface {
public:
    void QueueSet3DNull(TESObjectREFR* apRef);
};

namespace {
    class QueuedCellAttachManager {
    public:
        void UnqueueAttach(TESObjectREFR& arRef);
    };
}

class TESBoundObject;
class TESObjectREFR {
public:
    virtual void vfunc_000();
    virtual void _pad_vfunc_1();
    virtual void _pad_vfunc_2();
    virtual void _pad_vfunc_3();
    virtual void _pad_vfunc_4();
    virtual void _pad_vfunc_5();
    virtual void _pad_vfunc_6();
    virtual void _pad_vfunc_7();
    virtual void _pad_vfunc_8();
    virtual void _pad_vfunc_9();
    virtual void _pad_vfunc_10();
    virtual void _pad_vfunc_11();
    virtual void _pad_vfunc_12();
    virtual void _pad_vfunc_13();
    virtual void _pad_vfunc_14();
    virtual void _pad_vfunc_15();
    virtual void _pad_vfunc_16();
    virtual void _pad_vfunc_17();
    virtual void _pad_vfunc_18();
    virtual void _pad_vfunc_19();
    virtual void _pad_vfunc_20();
    virtual void _pad_vfunc_21();
    virtual void _pad_vfunc_22();
    virtual void _pad_vfunc_23();
    virtual void _pad_vfunc_24();
    virtual void _pad_vfunc_25();
    virtual void _pad_vfunc_26();
    virtual void _pad_vfunc_27();
    virtual void _pad_vfunc_28();
    virtual void _pad_vfunc_29();
    virtual void _pad_vfunc_30();
    virtual void _pad_vfunc_31();
    virtual void _pad_vfunc_32();
    virtual void _pad_vfunc_33();
    virtual void _pad_vfunc_34();
    virtual void _pad_vfunc_35();
    virtual void _pad_vfunc_36();
    virtual void _pad_vfunc_37();
    virtual void _pad_vfunc_38();
    virtual void _pad_vfunc_39();
    virtual void _pad_vfunc_40();
    virtual void _pad_vfunc_41();
    virtual void _pad_vfunc_42();
    virtual void _pad_vfunc_43();
    virtual void _pad_vfunc_44();
    virtual void _pad_vfunc_45();
    virtual void _pad_vfunc_46();
    virtual void _pad_vfunc_47();
    virtual void _pad_vfunc_48();
    virtual bool IsMarker();
    virtual void _pad_vfunc_50();
    virtual void _pad_vfunc_51();
    virtual void _pad_vfunc_52();
    virtual void _pad_vfunc_53();
    virtual void _pad_vfunc_54();
    virtual void _pad_vfunc_55();
    virtual void _pad_vfunc_56();
    virtual void _pad_vfunc_57();
    virtual void _pad_vfunc_58();
    virtual void _pad_vfunc_59();
    virtual void _pad_vfunc_60();
    virtual void _pad_vfunc_61();
    virtual void _pad_vfunc_62();
    virtual void _pad_vfunc_63();
    virtual void _pad_vfunc_64();
    virtual void _pad_vfunc_65();
    virtual void _pad_vfunc_66();
    virtual void _pad_vfunc_67();
    virtual void _pad_vfunc_68();
    virtual void _pad_vfunc_69();
    virtual void _pad_vfunc_70();
    virtual void _pad_vfunc_71();
    virtual void _pad_vfunc_72();
    virtual void _pad_vfunc_73();
    virtual void _pad_vfunc_74();
    virtual void _pad_vfunc_75();
    virtual void _pad_vfunc_76();
    virtual void _pad_vfunc_77();
    virtual void _pad_vfunc_78();
    virtual void _pad_vfunc_79();
    virtual void _pad_vfunc_80();
    virtual void _pad_vfunc_81();
    virtual void _pad_vfunc_82();
    virtual void _pad_vfunc_83();
    virtual void _pad_vfunc_84();
    virtual void _pad_vfunc_85();
    virtual void _pad_vfunc_86();
    virtual void _pad_vfunc_87();
    virtual void _pad_vfunc_88();
    virtual void _pad_vfunc_89();
    virtual void _pad_vfunc_90();
    virtual void _pad_vfunc_91();
    virtual void _pad_vfunc_92();
    virtual void _pad_vfunc_93();
    virtual void _pad_vfunc_94();
    virtual void _pad_vfunc_95();
    virtual void _pad_vfunc_96();
    virtual void _pad_vfunc_97();
    virtual void _pad_vfunc_98();
    virtual void _pad_vfunc_99();
    virtual void _pad_vfunc_100();
    virtual void _pad_vfunc_101();
    virtual void _pad_vfunc_102();
    virtual void _pad_vfunc_103();
    virtual void _pad_vfunc_104();
    virtual void _pad_vfunc_105();
    virtual void _pad_vfunc_106();
    virtual void _pad_vfunc_107();
    virtual void _pad_vfunc_108();
    virtual void _pad_vfunc_109();
    virtual void _pad_vfunc_110();
    virtual void _pad_vfunc_111();
    virtual void _pad_vfunc_112();
    virtual void _pad_vfunc_113();
    virtual void _pad_vfunc_114();
    virtual void _pad_vfunc_115();
    virtual void _pad_vfunc_116();
    virtual void _pad_vfunc_117();
    virtual void _pad_vfunc_118();
    virtual void _pad_vfunc_119();
    virtual void _pad_vfunc_120();
    virtual void _pad_vfunc_121();
    virtual void _pad_vfunc_122();
    virtual void _pad_vfunc_123();
    virtual void _pad_vfunc_124();
    virtual void _pad_vfunc_125();
    virtual void _pad_vfunc_126();
    virtual void _pad_vfunc_127();
    virtual void _pad_vfunc_128();
    virtual void _pad_vfunc_129();
    virtual void _pad_vfunc_130();
    virtual void _pad_vfunc_131();
    virtual void _pad_vfunc_132();
    virtual void InitHavok();
    virtual void _pad_vfunc_134();
    virtual void _pad_vfunc_135();
    virtual void Set3D(NiNode* apNode, bool abUpdate);
    virtual void _pad_vfunc_137();
    virtual void _pad_vfunc_138();
    virtual void _pad_vfunc_139();
    virtual NiNode* Get3D();
    virtual void _pad_vfunc_141();
    virtual void _pad_vfunc_142();
    virtual void _pad_vfunc_143();
    virtual void _pad_vfunc_144();
    virtual void _pad_vfunc_145();
    virtual void _pad_vfunc_146();
    virtual void _pad_vfunc_147();
    virtual void _pad_vfunc_148();
    virtual void _pad_vfunc_149();
    virtual void _pad_vfunc_150();
    virtual void _pad_vfunc_151();
    virtual void _pad_vfunc_152();
    virtual void _pad_vfunc_153();
    virtual void _pad_vfunc_154();
    virtual void _pad_vfunc_155();
    virtual void _pad_vfunc_156();
    virtual void _pad_vfunc_157();
    virtual void _pad_vfunc_158();
    virtual void _pad_vfunc_159();
    virtual void _pad_vfunc_160();
    virtual void _pad_vfunc_161();
    virtual void _pad_vfunc_162();
    virtual void _pad_vfunc_163();
    virtual void _pad_vfunc_164();
    virtual void _pad_vfunc_165();
    virtual void _pad_vfunc_166();
    virtual void _pad_vfunc_167();
    virtual void _pad_vfunc_168();
    virtual void _pad_vfunc_169();
    virtual void _pad_vfunc_170();
    virtual void _pad_vfunc_171();
    virtual void _pad_vfunc_172();
    virtual void _pad_vfunc_173();
    virtual void _pad_vfunc_174();
    virtual void _pad_vfunc_175();
    virtual void _pad_vfunc_176();
    virtual void _pad_vfunc_177();
    virtual void _pad_vfunc_178();
    virtual void _pad_vfunc_179();
    virtual void _pad_vfunc_180();
    virtual void _pad_vfunc_181();
    virtual void _pad_vfunc_182();
    virtual bool OnAddCellPerformQueueReference(TESObjectCELL* apCell);
    virtual void _pad_vfunc_184();
    virtual void _pad_vfunc_185();
    virtual void _pad_vfunc_186();
    virtual void _pad_vfunc_187();
    virtual void _pad_vfunc_188();
    virtual void _pad_vfunc_189();
    virtual void _pad_vfunc_190();
    virtual void SetParentCell(TESObjectCELL* apCell);
    unsigned char pad0[0x08];
    unsigned int uiFormFlags;       // +0x10
    unsigned int uiFormID;          // +0x14
    unsigned char pad18[0x02];
    unsigned char cFormType;        // +0x1a
    unsigned char pad1b[0x9d];
    TESObjectCELL* pParentCell;     // +0xb8
    unsigned char padc0[0x20];
    TESBoundObject* pObjectReference;         // +0xe0
    unsigned char pade8[0x18];
    ExtraDataList* pExtraList;      // +0x100

    bool IsActivatingChildren();
    bool GetEditorDead() const;
    bool GetRefRespawns() const;
    bool InitInventoryIfRequired(bool abAllowRespawn);
    ObjectRefHandle GetHandle();
    void AddLight();

    Actor* AsActor() { return cFormType == 0x41 ? reinterpret_cast<Actor*>(this) : 0; }
    bool IsInteriorSkip() const;

    friend class TESObjectCELL;
private:
    static TESObjectREFR* pPlayerRefr;
};

class Actor : public TESObjectREFR {
public:
    bool ShouldReset(unsigned int auiHours, bool abForce) const;
    bool MovetoMiddleHigh();
    bool MovetoHigh();
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U>
    unsigned int Add(U aVal);
};

class LOADED_CELL_DATA;
class TESObjectCELL {
public:
    virtual ~TESObjectCELL();
    virtual void _cpad_1();
    virtual void _cpad_2();
    virtual void _cpad_3();
    virtual void _cpad_4();
    virtual void _cpad_5();
    virtual void _cpad_6();
    virtual void _cpad_7();
    virtual void _cpad_8();
    virtual void _cpad_9();
    virtual void _cpad_10();
    virtual void _cpad_11();
    virtual void _cpad_12();
    virtual void _cpad_13();
    virtual void _cpad_14();
    virtual void _cpad_15();
    virtual void _cpad_16();
    virtual void _cpad_17();
    virtual void _cpad_18();
    virtual void _cpad_19();
    virtual void _cpad_20();
    virtual void _cpad_21();
    virtual void _cpad_22();
    virtual void _cpad_23();
    virtual void _cpad_24();
    virtual void _cpad_25();
    virtual void _cpad_26();
    virtual void _cpad_27();
    virtual void _cpad_28();
    virtual void _cpad_29();
    virtual void _cpad_30();
    virtual void _cpad_31();
    virtual void _cpad_32();
    virtual void _cpad_33();
    virtual void _cpad_34();
    virtual void _cpad_35();
    virtual void _cpad_36();
    virtual void _cpad_37();
    virtual void _cpad_38();
    virtual void _cpad_39();
    virtual void _cpad_40();
    virtual void SetAltered(bool abFlag);

    unsigned char pad0[0x08];
    unsigned int uiFormFlags;       // +0x10
    unsigned char pad14[0x2c];
    unsigned short usCellFlags;     // +0x40
    unsigned char pad42[0x02];
    unsigned char cCellState;       // +0x44
    unsigned char pad45[0x03];
    ExtraDataList* pExtraList;      // +0x48
    unsigned char pad50[0x20];
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> ReferencesA; // +0x70
    unsigned char pad88[0x40];
    TESWorldSpace* pWorldSpace;     // +0xc8
    LOADED_CELL_DATA* pLoadedData;              // +0xd0

    bool GetPersistentCell() const;
    NiNode* Get3D() const;
    void RemoveReference(TESObjectREFR* apRef);
    void AddActivatingRef(ObjectRefHandle aHandle);
    void AttachReference3D(TESObjectREFR* apRef, bool abOnTop, bool abUpdate);
    void AddSkyActorRef(Actor* apActor);
    void AddReference(TESObjectREFR* apRef, bool abOnTop);

    static bool CheckRefWants3D(const TESObjectCELL* apCell, const TESObjectREFR* apRef);
    static void QueueMovingRefOperation(TESObjectREFR* apRef, bool abAdd);

private:
    void CellRefLockEnter();
    void CellRefLockLeave();
};

extern bool HasLockedExtraDataType9(void* apCell);
extern bool TESObjectREFR_GetRefPersists(TESObjectREFR* apRef);

extern __declspec(thread) unsigned int etMemContextS;
extern __declspec(thread) bool TESDataHandler_bSaveLoad;
extern bool bUseCombinedObjects_uValue_str;
extern BSSpinLock AddRefLock;
extern NiPointer<PlayerCharacter> pPlayer;
extern ShadowSceneNode* BSShaderManager_St;
extern BGSLoadedReferenceCollection* pLoadedReferenceCollection;
extern TES* tes;
extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern ModelLoader* BSTSingletonSDMBase_pinstanceS_ModelLoader;
extern QueuedCellAttachManager* BSTSingletonSDMBase_pinstanceS_QueuedCellAttachManager;
extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern BSNonReentrantSpinLock TESObjectCELL_AutoWaterListLock;
extern BSSimpleList<ObjectRefHandle> TESObjectCELL_AutoWaterReflectList;

struct AutoMemContext {
    unsigned int uiOld;
    AutoMemContext(MEM_CONTEXT aeCtx) {
        uiOld = etMemContextS;
        etMemContextS = static_cast<unsigned int>(aeCtx);
    }
    ~AutoMemContext() {
        etMemContextS = uiOld;
    }
};

struct NonReentrantAutoLock {
    BSNonReentrantSpinLock& rLock;
    bool bLocked;
    explicit NonReentrantAutoLock(BSNonReentrantSpinLock& arLock) : rLock(arLock) {
        bLocked = (_InterlockedCompareExchange(reinterpret_cast<long*>(&rLock.uiLock), 1, 0) == 0);
        if (bLocked) {
            _mm_mfence();
        }
    }
    ~NonReentrantAutoLock() {
        if (bLocked) {
            _mm_mfence();
            _InterlockedExchange(reinterpret_cast<long*>(&rLock.uiLock), 0);
        }
    }
};

inline bool HasBit(unsigned int auiFlags, unsigned int auiBit) {
    return ((auiFlags >> auiBit) & 1) != 0;
}

// src: PC_PDB_2019 0x1403df920
void TESObjectCELL::AddReference(TESObjectREFR* apRef, bool abOnTop)
{
    AutoMemContext memContext(static_cast<MEM_CONTEXT>(0x67));
    if (!apRef || !apRef->pObjectReference)
        return;

    if (GetPersistentCell()) {
        CellRefLockEnter();
        ReferencesA.Add(apRef);
        CellRefLockLeave();
        apRef->pExtraList->SetPersistentCell(this);
        if (!(usCellFlags & 1) && pWorldSpace) {
            pWorldSpace->AddToPersistentRefData(apRef);
        }
        if (!TESDataHandler_bSaveLoad) {
            this->SetAltered(true);
        }
        return;
    }

    if (bUseCombinedObjects_uValue_str && !TESObjectREFR_GetRefPersists(apRef)) {
        BSExtraDataMap* pMap = reinterpret_cast<BSExtraDataMap*>(pExtraList->GetByType(0xc5));
        if (pMap) {
            unsigned int uiFormID = apRef->uiFormID;
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, uiFormID, 0);
            if (pMap->kFormIDs.pEntries) {
                unsigned int uiIdx = uiHash & (pMap->kFormIDs.uiSize - 1);
                BSTScatterTableEntry<unsigned int, unsigned int, BSTSetKeyValuePolicy>* pEntry = &pMap->kFormIDs.pEntries[uiIdx];
                if (pEntry && pEntry->pNext) {
                    do {
                        if (pEntry->key == uiFormID) {
                            apRef->SetParentCell(this);
                            BSTScatterTableBase<RefPtrSetTraits>* pTable = &pMap->kRefs;
                            unsigned int uiRefHash = BSTScatterTableDefaultHashPolicy<TESObjectREFR*>::Hash(apRef);
                            BSTScatterTableKernel<RefPtrSetTraits>::NoOpPreviousValueFunctor kFunctor;
                            if (!pTable->SetAt(pTable->pEntries, uiRefHash, apRef, apRef, kFunctor)) {
                                do {
                                    pTable->Rehash();
                                } while (!pTable->SetAt(pTable->pEntries, uiRefHash, apRef, apRef, kFunctor));
                            }
                            return;
                        }
                        pEntry = pEntry->pNext;
                    } while (pEntry && pEntry != pMap->kFormIDs.pSentinel);
                }
            }
        }
    }

    {
        AddRefLock.Lock();
        TESObjectCELL* pOldCell = apRef->pParentCell;
        if (pOldCell) {
            pOldCell->RemoveReference(apRef);
            if (pOldCell->Get3D() && pPlayer->IsSleepingorResting()) {
                BSShaderManager_St->ProcessQueuedLights(0);
            }
        }
        CellRefLockEnter();
        ReferencesA.Add(apRef);
        apRef->SetParentCell(this);
        CellRefLockLeave();
        AddRefLock.Unlock();
    }

    if ((usCellFlags & 1) && apRef->IsMarker()) {
        usCellFlags |= 2;
    }
    if (static_cast<unsigned char>(cCellState - 7) <= 1) {
        pLoadedReferenceCollection->AddReference(apRef);
        BSTSingletonImplicit<BGSObjectVisibilityManager>::QInstance().AddReference(*apRef);
    }

    ObjectRefHandle href = apRef->GetHandle();
    if (pLoadedData) {
        if (apRef->IsActivatingChildren()) {
            AddActivatingRef(href);
        }
        if (apRef->pExtraList->HasExtra(0xa1)) {
            QueueMovingRefOperation(apRef, true);
        }
    }

    if (!HasBit(apRef->uiFormFlags, 11) && apRef->Get3D() && !apRef->AsActor()) {
        apRef->InitHavok();
    }

    if (!TESDataHandler_bSaveLoad && CheckRefWants3D(this, apRef)) {
        NiNode* p3D = apRef->Get3D();
        bool attachNow = tes->IsCellLoaded(this, false) && cCellState != 3;
        if (attachNow || cCellState == 2) {
            Actor* pActor = apRef->AsActor();
            if (pActor && !pActor->GetEditorDead() && pActor->ShouldReset(BSTSingletonSDMBase_pinstanceS_Calendar->GetHoursPassed(), false)) {
                pActor->InitInventoryIfRequired(!pActor->GetRefRespawns());
            }
        }
        if (attachNow) {
            if (p3D) {
                AttachReference3D(apRef, abOnTop, true);
            } else if (apRef->OnAddCellPerformQueueReference(this)) {
                if (!HasBit(uiFormFlags, 13) || !apRef->AsActor()) {
                    Actor* pActor = apRef->AsActor();
                    if (pActor) {
                        if (!(static_cast<unsigned char>(cCellState - 7) <= 1)) {
                            pActor->MovetoMiddleHigh();
                        } else {
                            pActor->MovetoHigh();
                        }
                    }
                    ModelLoader* pLoader = BSTSingletonSDMBase_pinstanceS_ModelLoader; pLoader->QueueReference(apRef, tes->GetCellPriority(this, 0), false);
                    goto done_attach;
                }
            }
            if (apRef->AsActor() && apRef != TESObjectREFR::pPlayerRefr) {
                BSTSingletonSDMBase_pinstanceS_ProcessLists->AddActorToTempChangeList(apRef->AsActor());
            }
        done_attach:
            ;
        } else {
            BSTSingletonSDMBase_pinstanceS_QueuedCellAttachManager->UnqueueAttach(*apRef);
            if (apRef->AsActor() && !pPlayer->IsSleepingorResting()) {
                if (!(apRef->Get3D())) {
                    apRef->Set3D(0, true);
                } else {
                    TaskQueueInterface_pInstance->QueueSet3DNull(apRef);
                }
            }
        }
    }

    Actor* pActor = apRef->AsActor();
    if (pActor) {
        if (pLoadedData && HasBit(uiFormFlags, 13)) {
            AddSkyActorRef(pActor);
        }
        if (HasLockedExtraDataType9(this)) {
            BSTSingletonSDMBase_pinstanceS_ProcessLists->AddActorToTempChangeList(pActor);
        }
    }

    apRef->AddLight();

    if (apRef->pParentCell && !(apRef->pParentCell->usCellFlags & 1)) {
        NonReentrantAutoLock guard(TESObjectCELL_AutoWaterListLock);
        if (guard.bLocked) {
            if (HasBit(apRef->uiFormFlags, 28)) {
                bool bFound = false;
                for (BSSimpleList<ObjectRefHandle>* pIter = &TESObjectCELL_AutoWaterReflectList; pIter; pIter = pIter->m_pkNext) {
                    if (pIter->m_item == href) {
                        bFound = true;
                        break;
                    }
                }
                if (!bFound) {
                    TESObjectCELL_AutoWaterReflectList.AddHead(href, 0, 0);
                }
            }
        }
    }
}
