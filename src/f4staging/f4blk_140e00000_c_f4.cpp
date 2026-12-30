// src/f4staging/f4blk_140e00000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140e0c3d0
namespace f4m_140e0c3d0 {
namespace BSContainer
{
enum ForEachResult
{
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

class TESBoundObject;

void FUN_141b10930(BSReadWriteLock* apThis);  // BSReadWriteLock::LockForRead
void FUN_141b10bf0(BSReadWriteLock* apThis);  // BSReadWriteLock::UnlockRead

// Locks a read-write lock for reading for the life of the scope.
struct UnkAutoReadLock
{
    BSReadWriteLock* pLock;

    explicit UnkAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { FUN_141b10930(pLock); }
    ~UnkAutoReadLock()
    {
        if (pLock)
            FUN_141b10bf0(pLock);
    }
};

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aucType) const;

    unsigned char ucData[0x18];  // 0x00
};

// The health extra: a 0..1 condition fraction.
class ExtraHealth
{
public:
    unsigned char ucHeader[0x18];  // 0x00
    float fHealth;                 // 0x18
};

class ExtraDataList
{
public:
    float GetHealthPercent() const
    {
        const ExtraHealth* pHealth;
        {
            UnkAutoReadLock kLock(const_cast<BSReadWriteLock&>(kExtraRWLock));
            pHealth = reinterpret_cast<const ExtraHealth*>(kExtraData.GetExtraData(0x25));
        }
        return pHealth ? pHealth->fHealth : 1.0f;
    }

    void* pVtable;                 // 0x00
    BaseExtraList kExtraData;      // 0x08
    BSReadWriteLock kExtraRWLock;  // 0x20
};

// One item in an inventory: the base object and its chain of stacks.
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        bool IsEquipped() const { return (usFlags & 7) != 0; }

        void* pVtable;             // 0x00
        unsigned int uiRefCount;   // 0x08
        Stack* pNextStack;         // 0x10
        ExtraDataList* pExtra;     // 0x18
        int iCount;                // 0x20
        unsigned short usFlags;    // 0x24
    };

    template <class F>
    BSContainer::ForEachResult FUN_140e0c3d0(const F& arFunctor) const;

    TESBoundObject* pObject;  // 0x00
    Stack* pStackData;        // 0x08
};

// Finds the healthiest stack and the equipped stack of an item, counting stacks as it goes.
struct FindBestStack
{
    float& rfBestHealth;
    int& riBestIndex;
    int& riIndex;
    int& riEquippedIndex;

    bool operator()(const BGSInventoryItem::Stack* apStack) const
    {
        const float fHealth = apStack->pExtra->GetHealthPercent();
        if (fHealth > rfBestHealth)
        {
            rfBestHealth = fHealth;
            riBestIndex = riIndex;
        }
        if (apStack->IsEquipped())
            riEquippedIndex = riIndex;
        ++riIndex;
        return true;
    }
};

// src: PC_PDB_2019 0x140e0c3d0
template <>
BSContainer::ForEachResult BGSInventoryItem::FUN_140e0c3d0<FindBestStack>(const FindBestStack& arFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
    for (const Stack* pStack = pStackData; eResult == BSContainer::FER_CONTINUE && pStack; pStack = pStack->pNextStack)
        eResult = arFunctor(pStack) ? BSContainer::FER_CONTINUE : BSContainer::FER_STOP;
    return eResult;
}
}   // namespace f4m_140e0c3d0

// @f4 0x140e0c490
namespace f4m_140e0c490 {
class TESBoundObject;

class ExtraHealth : public BSExtraData {
public:
    float fHealth; // name inferred; type 0x25 and offset from ExtraHealth::ExtraHealth (0x1400b87e0)
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(unsigned char type) const;
    // Field names inferred from the list operations.
    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pPresenceBits;
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class BSIntrusiveRefCounted {
public:
    unsigned int uiRefCount;
};

class ExtraDataList : public BSIntrusiveRefCounted {
public:
    BaseExtraList list;
    BSReadWriteLock lock;

    // src: modding community (ExtraDataList::GetByType, out-of-line copy 0x1400436a0)
    BSExtraData* GetByType(unsigned char type) {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(lock);
        return list.GetExtraData(type);
    }
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class BGSInventoryItem {
public:
    class Stack : public BSIntrusiveRefCounted {
    public:
        virtual ~Stack();
        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
    };

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;

    template <class F>
    BSContainer::ForEachResult ForEachStack(const F& arFunctor) const;
};

// Capture names inferred from the stack comparison.
struct lambda_f6564e63f8297b134410d9b3c3bc9223 {
    float& maxHealth;
    unsigned int& bestStackID;
    unsigned int& stackID;

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& stack) const
    {
        const ExtraHealth* extra = static_cast<const ExtraHealth*>(stack.spExtra.ptr->GetByType(0x25));
        const float health = extra ? extra->fHealth : 1.0f;
        if (health > maxHealth) {
            maxHealth = health;
            bestStackID = stackID;
        }
        ++stackID;
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140e0c490
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<lambda_f6564e63f8297b134410d9b3c3bc9223>(const lambda_f6564e63f8297b134410d9b3c3bc9223& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    const Stack* stack = spStackData.ptr;
    while (result == BSContainer::kContinue && stack) {
        result = arFunctor(*stack);
        stack = stack->spNextStack.ptr;
    }
    return result;
}
}   // namespace f4m_140e0c490

// @f4 0x140e0c550
namespace f4m_140e0c550 {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

private:
    uint32_t writerThread;
    volatile uint32_t lockState;
};

template <class T> struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class TESForm;
class BGSEquipSlot;

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long DecRef() { return _InterlockedDecrement(&refCount); }

private:
    long refCount;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* form, TBO_InstanceData* data);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = instanceData;
        if (data && data->DecRef() == 0)
            delete data;
    }

private:
    TESForm* object;
    TBO_InstanceData* instanceData;
};

class BGSEquipType {
public:
    static unsigned int GetEquipSlotIndex(const BGSObjectInstance& object, const BGSEquipSlot* slot);
};

class BaseExtraList {
public:
    bool HasExtra(unsigned char type) const;

private:
    char listData[0x18];
};

class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
    float GetHealthPerc() const;
    bool HasExtra(unsigned char type) const
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(extraDataLock);
        return extraData.HasExtra(type);
    }

private:
    char precedingExtraData[8];
    BaseExtraList extraData;
    mutable BSReadWriteLock extraDataLock;
};

class BGSInventoryItem {
public:
    class Stack {
    public:
        const Stack* GetNext() const { return next; }
        const ExtraDataList* GetExtraData() const { return extraData; }
        bool IsEquipped() const { return (flags & kEquipMask) != 0; }
        bool IsEquippedInSlot(unsigned int slot) const { return (flags & (1u << slot)) != 0; }

    private:
        enum { kEquipMask = 7 };
        char precedingNext[0x10];
        Stack* next;
        ExtraDataList* extraData;
        unsigned int count;
        uint16_t flags;
    };

    template <class Visitor> BSContainer::ForEachResult ForEachStack(Visitor& visitor) const;

private:
    TESForm* object;
    Stack* stacks;
};

enum { kExtraHealth = 0x25 };

inline float ClampHealth(float value, float minimum, float maximum)
{
    if (value > maximum)
        value = maximum;
    else if (!(value >= minimum))
        value = minimum;
    return value;
}

class GetCurrentWeaponHealthPctFunctor {
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& stack)
    {
        if (stack.IsEquipped()) {
            const unsigned int slot = BGSEquipType::GetEquipSlotIndex(
                BGSObjectInstance(weapon, stack.GetExtraData()->GetInstanceData()), equipSlot);
            if (stack.IsEquippedInSlot(slot)) {
                healthPct = stack.GetExtraData()->HasExtra(kExtraHealth)
                    ? ClampHealth(stack.GetExtraData()->GetHealthPerc(), 0.0f, 1.0f) : 1.0f;
                result = BSContainer::kStop;
            }
        }
        return result;
    }

private:
    TESForm* weapon;
    const BGSEquipSlot* equipSlot;
    float healthPct;
    BSContainer::ForEachResult result;
};

// src: PC_PDB_2019 0x140e0c550
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack(GetCurrentWeaponHealthPctFunctor& visitor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    const Stack* stack = stacks;
    do {
        if (!stack)
            break;
        result = visitor(*stack);
        stack = stack->GetNext();
    } while (result == BSContainer::kContinue);
    return result;
}
}   // namespace f4m_140e0c550

// @f4 0x140e0c7a0
namespace f4m_140e0c7a0 {
struct TESForm
{
    uint8_t pad0[0x1a];
    uint8_t formType;
};

struct TBO_InstanceData
{
    virtual void vf0(int) throw();
    long refCount;
};

struct BGSObjectInstance;

void FUN_1402f7b50(BGSObjectInstance*, TESForm*, TBO_InstanceData*) throw();
void FUN_1402f7bf0(BGSObjectInstance*, const BGSObjectInstance&) throw();

struct BGSObjectInstance
{
    BGSObjectInstance(TESForm* apForm, TBO_InstanceData* apInstanceData) throw()
    {
        FUN_1402f7b50(this, apForm, apInstanceData);
    }
    BGSObjectInstance(const BGSObjectInstance& aOther) throw()
    {
        FUN_1402f7bf0(this, aOther);
    }
    ~BGSObjectInstance() throw()
    {
        TBO_InstanceData* inst = instanceData;
        if (inst != 0)
        {
            if (_InterlockedDecrement(&inst->refCount) == 0)
            {
                inst->vf0(1);
            }
        }
    }

    TESForm* form;
    TBO_InstanceData* instanceData;
};

struct Actor
{
    BGSObjectInstance FUN_140dff9a0(int aEquipIndex) const throw();
    BGSObjectInstance* FUN_140e0c7a0(BGSObjectInstance* apResult, int aEquipIndex) const;
};

BGSObjectInstance* Actor::FUN_140e0c7a0(BGSObjectInstance* apResult, int aEquipIndex) const
{
    BGSObjectInstance equippedObj = FUN_140dff9a0(aEquipIndex);
    FUN_1402f7bf0(apResult,
        (equippedObj.form != 0 && equippedObj.form->formType == 0x22)
            ? BGSObjectInstance(equippedObj.form, equippedObj.instanceData)
            : BGSObjectInstance(0, 0));
    return apResult;
}
}   // namespace f4m_140e0c7a0

// @f4 0x140e0c880
namespace f4m_140e0c880 {
enum ENUM_FORM_ID { kWeapon = 0x2b };

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;
class TESForm : public BaseFormComponent {
public:
    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(formType); }

private:
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESBoundObject : public TESForm {};
class TESObjectWEAP : public TESBoundObject {};

class BSIntrusiveRefCounted {
public:
    long DecRefCount() const { return _InterlockedDecrement(&refCount); }

private:
    mutable volatile long refCount;
};

class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* object, TBO_InstanceData* instanceData);
    BGSObjectInstance(const BGSObjectInstance& other);
    ~BGSObjectInstance() {
        TBO_InstanceData* data = instanceData;
        if (data && data->DecRefCount() == 0)
            delete data;
    }

    TESForm* GetObject() const { return object; }
    TBO_InstanceData* GetInstanceData() const { return instanceData; }

private:
    TESForm* object;
    TBO_InstanceData* instanceData;
};

template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
    BGSObjectInstanceT(T* object, TBO_InstanceData* instanceData) : BGSObjectInstance(object, instanceData) {}
};

class BGSEquipIndex {
    uint32_t index;
};

class Actor {
public:
    BGSObjectInstance GetEquippedItem(BGSEquipIndex index) const;

    template <class T, ENUM_FORM_ID FormType> BGSObjectInstanceT<T> GetCurrentItem(BGSEquipIndex index) const;
};

// src: shared symbol map, 0x140e0c880
template <class T, ENUM_FORM_ID FormType>
BGSObjectInstanceT<T> Actor::GetCurrentItem(BGSEquipIndex index) const {
    const BGSObjectInstance equipped = GetEquippedItem(index);
    TESForm* object = equipped.GetObject();
    return object && object->GetFormType() == FormType
               ? BGSObjectInstanceT<T>(static_cast<T*>(object), equipped.GetInstanceData())
               : BGSObjectInstanceT<T>(nullptr, nullptr);
}

template BGSObjectInstanceT<TESObjectWEAP> Actor::GetCurrentItem<TESObjectWEAP, kWeapon>(BGSEquipIndex) const;
}   // namespace f4m_140e0c880
