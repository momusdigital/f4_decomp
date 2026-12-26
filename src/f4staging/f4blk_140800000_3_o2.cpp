// src/f4staging/f4blk_140800000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x140803230
namespace f4m_140803230 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned category) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = category; }
    ~MemoryContext() throw() { DAT_146a8c9c0 = previous; }
};

class BSFixedString {
    const char* data;
public:
    ~BSFixedString() throw();
};
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate() throw();
    unsigned capacity;
};
template<class T, unsigned Count>
class BSTSmallArray : public BSTSmallArrayHeapAllocatorCore {
    union {
        T* heap;
        unsigned char local[sizeof(T) * Count];
    };
    unsigned size;
    T* GetData() { return capacity >> 31 ? reinterpret_cast<T*>(local) : heap; }
public:
    void Free() {
        if (GetData()) {
            T* item = GetData();
            unsigned count = size;
            for (unsigned i = 0; i < count; ++i)
                item[i].~T();
            Deallocate();
            size = 0;
        }
    }
};

struct RefCounted {
    virtual ~RefCounted();
    char pad[0x28];
    volatile long refCount;
};
struct Singleton {
    virtual ~Singleton();
};
class BGSAnimationSubGraphDataSingleton {
public:
    ~BGSAnimationSubGraphDataSingleton() throw();
};

extern RefCounted* DAT_145a58570;
extern char* DAT_1438ccfd0;
extern Singleton* DAT_1458d0770;
extern Singleton* DAT_1459d7608;
extern Singleton* DAT_145a58618;
extern Singleton* DAT_145a58620;
extern Singleton* DAT_145a58608;
extern void* DAT_145b06798;
extern void* DAT_145b067a0;
extern void* DAT_145b06788;
extern BGSAnimationSubGraphDataSingleton* DAT_1458ced70;
extern BSTSmallArray<BSFixedString, 4> DAT_14374b468;

extern void FUN_140804cb0(void*, char**) throw();
extern void FUN_1416e87a0() throw();  // AnimationFileLookupSingleton::KillSDM
extern void FUN_14002ae90() throw();  // AnimationEventLookupSingleton::KillSDM
extern void FUN_140037790() throw();  // DynamicIdleDataSingleton::KillSDM
extern void FUN_140807990() throw();  // BGSFootIkRaycastInterfaceDB::KillSDM
extern void FUN_1416f32f0() throw();  // BSBehaviorGraphSwapSingleton::KillSDM
extern void FUN_1416fcba0() throw();  // BSBehaviorGraphSwapUtils::KillSDM
extern void FUN_141710a50() throw();  // BSSubBehaviorGraphSingleton::KillSDM
extern void FUN_141717890() throw();  // UniqueBehaviorServer::KillSDM
extern void FUN_14164aec0() throw();  // AnimationSpeedInformationSingleton::KillSDM
extern void FUN_1416ab570() throw();  // AnimationStanceDataSingleton::KillSDM
extern void FUN_1417103f0() throw();  // BSStateMachineCallbackSingleton::KillSDM

template<class T> static inline void Kill(T*& p) throw() {
    if (p) {
        p->~T();
        p = 0;
    }
}

static inline void Release(RefCounted*& p) throw() {
    if (RefCounted* old = p) {
        p = 0;
        if (_InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
}

namespace AnimationSystemUtils {
// src: PC_PDB_2019 0x140803230
void KillSDM()
{
    MemoryContext context(0x73);
    Release(DAT_145a58570);
    char* base = DAT_1438ccfd0 + 0x100;
    char* cursor = base;
    for (int i = 0; i < 32; ++i)
        FUN_140804cb0(base + 0x22600, &cursor);
    {
        MemoryContext context(0x75);
        Kill(DAT_1458d0770);
        {
            MemoryContext context(0x76);
            FUN_1416e87a0();
        }
        {
            MemoryContext context(0x77);
            Kill(DAT_1459d7608);
        }
        {
            MemoryContext context(0x78);
            FUN_14002ae90();
            FUN_140037790();
        }
    }
    DAT_145b06798 = 0;
    Kill(DAT_145a58618);
    FUN_140807990();
    DAT_145b067a0 = 0;
    Kill(DAT_145a58620);
    Kill(DAT_1458ced70);
    FUN_1416f32f0();
    FUN_1416fcba0();
    FUN_141710a50();
    FUN_141717890();
    DAT_145b06788 = 0;
    Kill(DAT_145a58608);
    FUN_14164aec0();
    FUN_1416ab570();
    FUN_1417103f0();
    DAT_14374b468.Free();
}
}
}   // namespace f4m_140803230

// @f4 0x140803440
namespace f4m_140803440 {
class MemoryManager;
class TESObjectWEAP;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();
extern void *FUN_141b0efd0(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired) throw();

class BSTObjectArenaScrapAllocBase {
public:
  BSTObjectArenaScrapAllocBase() throw();
  void *pArena;
};
class BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
public:
  BSTObjectArenaScrapAlloc() : uiUsed(0), uiShift(6) {}
  void *Allocate(unsigned int auiSize) const throw();
  unsigned int uiUsed;
  unsigned int uiShift;
};

struct SubgraphIdentifier;
struct BTreeNode {
  char pad00[0x30];
  BTreeNode *pChild;
  char pad38[0x30];
  unsigned int uiCount;
};
extern void FUN_140804bd0(BTreeNode *apNode, void *apVisitor) throw();
extern void FUN_140805590(void *self) throw();

template <class T> class BSTScrapSet : public BSTObjectArenaScrapAlloc {
public:
  BSTScrapSet() : pRoot(0), pExtra(0) {
    BTreeNode *pNode = static_cast<BTreeNode *>(Allocate(sizeof(BTreeNode) + 0x10));
    pNode->uiCount = 0;
    pNode->pChild = 0;
    pRoot = pNode;
  }
  ~BSTScrapSet() { FUN_140805590(this); }
  template <class F> void ForEach(F &arFunctor) {
    struct Visitor {
      F *pFunctor;
    } visitor = {&arFunctor};
    if (pRoot)
      FUN_140804bd0(pRoot, &visitor);
  }
  BTreeNode *pRoot;
  void *pExtra;
};

namespace WeaponUtils {
bool FindImportantWeaponSubgraphs(BSTScrapSet<SubgraphIdentifier> &arImportantIdentifiersA) throw();
bool FillWeaponAnimationTimes(TESObjectWEAP &arWeapon) throw();
}

class QueuedFile {
public:
  virtual ~QueuedFile();
  void QueueMe() throw();
  void DeleteThis() throw() { delete this; }
  char pad08[0x28];
  volatile long iRefCount;
  char pad34[0xac];
};
enum IO_TASK_PRIORITY {};
namespace BShkbHkxDB {
class QueuedHandles : public QueuedFile {
public:
  QueuedHandles(IO_TASK_PRIORITY aePriority, QueuedFile *apParent) throw();
  void SetCallback(void *apArg, void (*apCallback)(void *)) throw();
  static void *operator new(size_t aSize) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), aSize, 0, false);
  }
  static void operator delete(void *);
};
}

template <class T> class BSTSmartPointer {
public:
  BSTSmartPointer &operator=(T *apObject) throw() {
    if (apObject != pObject) {
      T *pOld = pObject;
      if (apObject)
        _InterlockedIncrement(&apObject->iRefCount);
      pObject = apObject;
      if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
        pOld->DeleteThis();
    }
    return *this;
  }
  T *operator->() const { return pObject; }
  T *pObject;
};

extern BSTSmartPointer<BShkbHkxDB::QueuedHandles> DAT_145a58570;
extern void *DAT_1458d0770;
extern void FUN_140804170(void *);

template <class T> struct FormArrayT : BSTArrayHeapAllocator, BSTArrayBase {
  T *begin() const {
    if (!size)
      return 0;
    return static_cast<T *>(data);
  }
  T *end() const {
    if (!size)
      return 0;
    return static_cast<T *>(data) + size;
  }
};
class TESDataHandler {
public:
  char pad000[0x470];
  FormArrayT<TESObjectWEAP *> weaponArray;
};
extern TESDataHandler *DAT_1458cf080;

struct QueueFunctor {
  bool *pbqueuedSomething;
};

namespace AnimationSystemUtils {
// src: PC_PDB_2019 0x140803440
void PreloadAnimationData() {
  bool bqueuedSomething = false;
  BSTScrapSet<SubgraphIdentifier> importantIdentifiersA;
  if (DAT_1458d0770 && WeaponUtils::FindImportantWeaponSubgraphs(importantIdentifiersA)) {
    DAT_145a58570 = new BShkbHkxDB::QueuedHandles(IO_TASK_PRIORITY(0), 0);
    DAT_145a58570->SetCallback(0, FUN_140804170);
    QueueFunctor functor = {&bqueuedSomething};
    importantIdentifiersA.ForEach(functor);
    if (bqueuedSomething)
      DAT_145a58570->QueueMe();
  }
  if (!bqueuedSomething) {
    FormArrayT<TESObjectWEAP *> &weapons = DAT_1458cf080->weaponArray;
    for (TESObjectWEAP **it = weapons.begin(), **end = weapons.end(); it != end; ++it) {
      if (*it)
        WeaponUtils::FillWeaponAnimationTimes(**it);
    }
  }
}
}
}   // namespace f4m_140803440

// @f4 0x1408035f0
namespace f4m_1408035f0 {
// src: reasoned name. A counted object (count at +0x30, deleted through its virtual destructor at zero).
class CountedAt30_5F0 {
public:
    virtual ~CountedAt30_5F0();

    char unk08[0x28];  // 08
    long refCount;     // 30
};

extern CountedAt30_5F0* DAT_145a58570;  // the held object

// src: reasoned name (a global reset). Forgets the global object, drops its reference and deletes it at zero.
void FUN_1408035f0()
{
    CountedAt30_5F0* held = DAT_145a58570;
    if (held) {
        DAT_145a58570 = 0;
        if (_InterlockedDecrement(&held->refCount) == 0) {
            delete held;
        }
    }
}
}   // namespace f4m_1408035f0

// @f4 0x140803620
namespace f4m_140803620 {
// src: PC_PDB_2019 0x140803620 (AnimationSystemUtils::IsFileInHkxDB, Shared/Animation/AnimationSystemUtils.cpp)

extern const char DAT_142c4bb83[];  // ""

// src: PC_PDB_2019 (FixedLengthMemoryManagementPol<T, N>: the characters live inside the string)
template <class T, int N>
class FixedLengthMemoryManagementPol
{
public:
    T Buffer[N];  // 00
};

// src: PC_PDB_2019 (BSStringT<char,260,FixedLengthMemoryManagementPol>)
template <class T, int N, template <class, int> class Pol>
class BSStringT : public Pol<T, N>
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}

    bool Set(const char* apString, uint64_t auiMaxLen = 0);
    BSStringT& operator+=(const char* apString);

    const T* c_str() const { return pString ? pString : DAT_142c4bb83; }

    T* pString;        // 108
    uint16_t sLen;     // 110
    uint16_t sMaxLen;  // 112
};

// src: PC_PDB_2019 (BSStaticStringT<N>, 280 bytes)
template <int N>
class BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol>
{
};

namespace FilePathUtilities
{
    bool SplitExt(const char* apPath, BSStaticStringT<260>& arsName, BSStaticStringT<260>& arsExtension);
}

namespace BSResource
{
    // src: PC_PDB_2019 (BSResource::ID: file, extension and directory hashes)
    struct ID
    {
        ID(const char* apPath);

        uint32_t uiFile;  // 00
        uint32_t uiExt;   // 04
        uint32_t uiDir;   // 08
    };

    class IEntryDB
    {
    public:
        bool ExistsIn(const ID& arID) const;
    };
}

namespace BShkbHkxDBUtils
{
    const BSFixedString& QTXTExtension();
    const BSFixedString& QHKTExtension();
}

namespace BShkbHkxDB
{
    // src: PC_PDB_2019 (BShkbHkxDB::NameContext)
    struct NameContext
    {
        NameContext(const char* apName);

        char acBuffer[260];  // 000
        const char* pName;   // 108
    };
}

// BSResource::EntryDB<BShkbHkxDB::...>::pinstanceS
extern BSResource::IEntryDB* DAT_1438ccfd0;

namespace AnimationSystemUtils
{
    bool IsFileInHkxDB(const char* arFilenameA)
    {
        BSStaticStringT<260> file;
        BSStaticStringT<260> ext;
        FilePathUtilities::SplitExt(arFilenameA, file, ext);

        bool bResult;
        {
        BSStaticStringT<260> hkxFile;
        hkxFile.Set(file.c_str());
        hkxFile += BShkbHkxDBUtils::QTXTExtension().QString();
        BSResource::ID hkxID(hkxFile.c_str());
        BShkbHkxDB::NameContext hkxName(hkxFile.c_str());
        BSResource::ID hkxContextID(hkxName.pName);
        bResult = DAT_1438ccfd0->ExistsIn(hkxID) || DAT_1438ccfd0->ExistsIn(hkxContextID);
        }

        if (!bResult)

        {
        BSStaticStringT<260> hktFile;
        hktFile.Set(file.c_str());
        hktFile += BShkbHkxDBUtils::QHKTExtension().QString();
        BSResource::ID hktID(hktFile.c_str());
        BShkbHkxDB::NameContext hktName(hktFile.c_str());
        BSResource::ID hktContextID(hktName.pName);
        bResult = DAT_1438ccfd0->ExistsIn(hktID) || DAT_1438ccfd0->ExistsIn(hktContextID);
        }
        return bResult;
    }
}
}   // namespace f4m_140803620

// @f4 0x140803be0
namespace f4m_140803be0 {
class ElementWalker;

// src: reasoned name. An element with a count at +0x18.
struct CountedElement {
    char unk00[0x18];
    uint32_t count;  // 18
};

// src: reasoned name. A functor holding the walker.
struct ElementWalkFunctor {
    ElementWalker* walker;  // 00
};

void FUN_140804a20(ElementWalker* walker, CountedElement*** element);  // walks the element

// src: reasoned name (one instance of a functor template). Hands non-empty elements to the walker.
void FUN_140803be0(ElementWalkFunctor* functor, CountedElement* element)
{
    if (element->count) {
        CountedElement* held = element;
        CountedElement** slot = &held;
        FUN_140804a20(functor->walker, &slot);
    }
}
}   // namespace f4m_140803be0
