// src/f4staging/f4blk_140e60000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"

// @f4 0x140e679c0
namespace f4m_140e679c0 {
class BSAnimationGraphManager
{
public:
    virtual ~BSAnimationGraphManager();

    long refCount;  // 08
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer()
    {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
    }

    T* ptr;  // 00
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& a_eventName);
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl(bool a_state);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& a_manager) const;

    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& a_manager) const
    {
        return GetAnimationGraphManagerImpl(a_manager);
    }
};

class NiRefObject
{
public:
    virtual ~NiRefObject();

    uint32_t refCount;  // 08
};

class BSHandleRefObject : public NiRefObject
{
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}

class TESObjectREFR :
    public TESForm,                                      // 00
    public BSHandleRefObject,                            // 20
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,   // 30
    public BSTEventSink<BSAnimationGraphEvent>,          // 38
    public BSTEventSink<BGSInventoryListEvent::Event>,   // 40
    public IAnimationGraphManagerHolder                  // 48
{
};

namespace BGSAnimationSystemUtils
{
    bool NotifySinksAnimEvent(const BSTSmartPointer<BSAnimationGraphManager>& a_manager, const char* a_eventName,
                              const char* a_argument, const TESObjectREFR* a_ref);
}

extern BSFixedString DAT_1458d5420;
extern BSFixedString DAT_1458d5428;

// src: reasoned name
struct UnkAnimEventEntry
{
    BSFixedString name;  // 00
    uint64_t unk08;      // 08
};

// src: reasoned name
struct UnkAnimEventList
{
    void FUN_140e679c0(TESObjectREFR* const& a_ref) const;

    uint64_t unk00;                 // 00
    uint64_t unk08;                 // 08
    uint8_t count;                  // 10
    UnkAnimEventEntry entries[8];   // 18
};

void UnkAnimEventList::FUN_140e679c0(TESObjectREFR* const& a_ref) const
{
    for (uint32_t i = 0; i < count; ++i) {
        const char* dot = strchr(entries[i].name.QString(), '.');
        if (dot) {
            const char* prefix = DAT_1458d5420.QString();
            const char* name = entries[i].name.QString();
            if (_strnicmp(name, prefix, DAT_1458d5420.QLength()) == 0) {
                BSTSmartPointer<BSAnimationGraphManager> manager;
                if (a_ref->GetAnimationGraphManager(manager)) {
                    BGSAnimationSystemUtils::NotifySinksAnimEvent(manager, DAT_1458d5420.QString(), dot + 1, a_ref);
                    BGSAnimationSystemUtils::NotifySinksAnimEvent(manager, DAT_1458d5428.QString(), dot + 1, a_ref);
                }
            }
        }
    }
}
}   // namespace f4m_140e679c0

// @f4 0x140e67b40
namespace f4m_140e67b40 {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : uiHandle(0) {}
    uint32_t uiHandle;  // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

class HandleManager;
// Struct name is a guess: one slot of the handle table.
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

// Name is a guess: the inner lambda's closure type; FUN_140e64e70 is its operator().
class ReferenceVisitor_140e67b40;
BSContainer::ForEachResult FUN_140e64e70(const ReferenceVisitor_140e67b40&, TESObjectREFR*);

// Name is ours: the original is the anonymous <lambda_6e130bc24e6aea991ada89f3ca2195c7>.
struct VisitReferenceHandle_140e67b40
{
    const ReferenceVisitor_140e67b40& visitor;
    BSContainer::ForEachResult operator()(unsigned int, BSPointerHandle<TESObjectREFR> handle) const
    {
        NiPointer<TESObjectREFR> ref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, ref);
        return ref ? FUN_140e64e70(visitor, ref) : BSContainer::kContinue;
    }
};

template <class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K key;
    V value;
};
template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : S<K,V> { BSTScatterTableEntry* pNext; };
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K,V,S> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::entry_type Entry;
    Entry* pTable;

    struct Iterator
    {
        const Entry* current;
        const Entry* limit;

        bool IsFree() const
        {
            return current < limit ? current->pNext == 0 : false;
        }

        void operator++()
        {
            do { ++current; } while (IsFree());
        }

        Iterator(const BSTScatterTableBase& table) : current(0), limit(0)
        {
            if (table.pTable)
            {
                limit = table.pTable + table.uiSize;
                current = table.pTable;
                while (IsFree())
                    ++current;
            }
        }
    };

    // src: PC_PDB_2019 0x140e67b40
    template <class F> void ForEachImpl(const F& aFunctor) const
    {
        Iterator it(*this);
        const Entry* end = pTable ? pTable + this->uiSize : 0;
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (; it.current != end && result == BSContainer::kContinue; ++it)
            result = aFunctor(it.current->key, it.current->value);
    }

};

typedef BSPointerHandle<TESObjectREFR> RefHandle;
typedef BSTScatterTableEntry<unsigned, RefHandle, BSTScatterTableDefaultKVStorage> RefEntry;
typedef BSTScatterTableTraits<unsigned, RefHandle, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned>, BSTScatterTableHeapAllocator<RefEntry>, 8> RefTraits;

template void BSTScatterTableBase<RefTraits>::ForEachImpl(const VisitReferenceHandle_140e67b40&) const;
}   // namespace f4m_140e67b40
