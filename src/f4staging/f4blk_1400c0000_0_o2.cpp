// src/f4staging/f4blk_1400c0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <atomic>

// @f4 0x1400c0110
namespace f4m_1400c0110 {
struct BSReadWriteLock
{
    void LockForRead() throw();
    void UnlockRead() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct AliasForm_1400c0110
{
    uint8_t pad00[0x1c];
    uint32_t flags;
};

struct BGSRefAliasInstanceData_1400c0110
{
    uint64_t unk00;
    AliasForm_1400c0110* form;
    uint64_t unk10;
};

struct BSAutoReadLock_1400c0110
{
    explicit BSAutoReadLock_1400c0110(BSReadWriteLock* l) throw() : lock(l) { lock->LockForRead(); }
    ~BSAutoReadLock_1400c0110() throw()
    {
        if (lock)
            lock->UnlockRead();
    }

    BSReadWriteLock* lock;
};

struct BSExtraData_1400c0110
{
    void* vtbl;
    BSExtraData_1400c0110* next;
    uint8_t pad10[8];
};

struct ExtraAliasInstanceArray : BSExtraData_1400c0110
{
    BGSRefAliasInstanceData_1400c0110* data;   // 0x18
    uint32_t capacity;                         // 0x20
    uint32_t pad24;
    uint32_t size;                             // 0x28
    uint32_t pad2c;
    BSReadWriteLock AliasArrayLock;            // 0x30

    BGSRefAliasInstanceData_1400c0110* begin() const { return size == 0 ? 0 : data; }
    BGSRefAliasInstanceData_1400c0110* end() const { return size == 0 ? 0 : data + size; }

    bool HasQuestObject() const;
};

// src: PC_PDB_2019 0x1400c0110
// src: PC_PDB_2019 0x1400c0110
bool ExtraAliasInstanceArray::HasQuestObject() const
{
    BSAutoReadLock_1400c0110 guard(const_cast<BSReadWriteLock*>(&AliasArrayLock));
    bool result = false;
    BGSRefAliasInstanceData_1400c0110* last = end();
    for (BGSRefAliasInstanceData_1400c0110* it = begin(); it != last && !result; ++it)
    {
        if (it->form)
            result = ((it->form->flags >> 2) & 1) != 0;
    }
    return result;
}
}   // namespace f4m_1400c0110

// @f4 0x1400c01b0
namespace f4m_1400c01b0 {
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t writerThread;
    uint32_t lockCount;
};

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class TESQuest {
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint32_t unk0F0;
    uint16_t usFlags;

    bool IsStartGameEnabled() const { return (usFlags & 0x10) != 0; }
};

class BGSBaseAlias {
public:
    uint64_t unk000;
    uint64_t unk008;
    TESQuest* pOwningQuest;
};

struct BGSRefAliasInstanceData {
    TESQuest* pQuest;
    const BGSBaseAlias* pAlias;
    void* pInstancedPackages;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* begin() const
    {
        const T* p = 0;
        if (this->size)
            p = static_cast<const T*>(this->data);
        return p;
    }

    const T* end() const
    {
        if (!this->size)
            return 0;
        return static_cast<const T*>(this->data) + this->size;
    }
};

class ExtraAliasInstanceArray : public BSExtraData {
public:
    BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator> pAliasArrayA;
    mutable BSReadWriteLock AliasArrayLock;

    bool HasNonStartsEnabledAlias() const;
};

// src: PC_PDB_2019 0x1400c01b0
bool ExtraAliasInstanceArray::HasNonStartsEnabledAlias() const
{
    BSAutoReadLock lock(&AliasArrayLock);
    bool found = false;
    const BGSRefAliasInstanceData* end = pAliasArrayA.end();
    for (const BGSRefAliasInstanceData* it = pAliasArrayA.begin(); it != end && !found; ++it) {
        if (it->pAlias) {
            const TESQuest* quest = it->pAlias->pOwningQuest;
            found = quest && !quest->IsStartGameEnabled();
        }
    }
    return found;
}
}   // namespace f4m_1400c01b0

// @f4 0x1400c0260
namespace f4m_1400c0260 {
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t writerThread;
    uint32_t lockCount;
};

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class BGSBaseAlias {
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint32_t unk018;
    uint32_t uiFlags;

    bool IsEssential() const { return (uiFlags & 0x40) != 0; }
};

struct BGSRefAliasInstanceData {
    void* pQuest;
    const BGSBaseAlias* pAlias;
    void* pInstancedPackages;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* begin() const
    {
        const T* p = 0;
        if (this->size)
            p = static_cast<const T*>(this->data);
        return p;
    }

    const T* end() const
    {
        if (!this->size)
            return 0;
        return static_cast<const T*>(this->data) + this->size;
    }
};

class ExtraAliasInstanceArray : public BSExtraData {
public:
    BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator> pAliasArrayA;
    mutable BSReadWriteLock AliasArrayLock;

    bool IsEssential() const;
};

// src: PC_PDB_2019 0x1400c0260
bool ExtraAliasInstanceArray::IsEssential() const
{
    BSAutoReadLock lock(&AliasArrayLock);
    bool found = false;
    const BGSRefAliasInstanceData* end = pAliasArrayA.end();
    for (const BGSRefAliasInstanceData* it = pAliasArrayA.begin(); it != end && !found; ++it) {
        if (it->pAlias)
            found = it->pAlias->IsEssential();
    }
    return found;
}
}   // namespace f4m_1400c0260

// @f4 0x1400c0300
namespace f4m_1400c0300 {
struct BSReadWriteLock
{
    void LockForRead() throw();
    void UnlockRead() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct AliasForm_1400c0300
{
    uint8_t pad00[0x1c];
    uint32_t flags;
};

struct BGSRefAliasInstanceData_1400c0300
{
    uint64_t unk00;
    AliasForm_1400c0300* form;
    uint64_t unk10;
};

struct BSAutoReadLock_1400c0300
{
    explicit BSAutoReadLock_1400c0300(BSReadWriteLock* l) throw() : lock(l) { lock->LockForRead(); }
    ~BSAutoReadLock_1400c0300() throw()
    {
        if (lock)
            lock->UnlockRead();
    }

    BSReadWriteLock* lock;
};

struct BSExtraData_1400c0300
{
    void* vtbl;
    BSExtraData_1400c0300* next;
    uint8_t pad10[8];
};

struct ExtraAliasInstanceArray : BSExtraData_1400c0300
{
    BGSRefAliasInstanceData_1400c0300* data;   // 0x18
    uint32_t capacity;                         // 0x20
    uint32_t pad24;
    uint32_t size;                             // 0x28
    uint32_t pad2c;
    BSReadWriteLock AliasArrayLock;            // 0x30

    BGSRefAliasInstanceData_1400c0300* begin() const { return size == 0 ? 0 : data; }
    BGSRefAliasInstanceData_1400c0300* end() const { return size == 0 ? 0 : data + size; }

    bool IsProtected() const;
};

// src: PC_PDB_2019 0x1400c0300
bool ExtraAliasInstanceArray::IsProtected() const
{
    bool result = false;
    BSAutoReadLock_1400c0300 guard(const_cast<BSReadWriteLock*>(&AliasArrayLock));
    BGSRefAliasInstanceData_1400c0300* last = end();
    for (BGSRefAliasInstanceData_1400c0300* it = begin(); it != last && !result; ++it)
    {
        if (it->form)
            result = ((it->form->flags >> 10) & 1) != 0;
    }
    return result;
}
}   // namespace f4m_1400c0300

// @f4 0x1400c03a0
namespace f4m_1400c03a0 {
class TESQuest;

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t threadId;
    uint32_t lockState;
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class BGSBaseAlias {
public:
    void* vtable;
    void* aliasName;
    TESQuest* owningQuest;
    uint32_t aliasID;
};

struct BGSRefAliasInstanceData {
    TESQuest* quest;
    BGSBaseAlias* alias;
    void* packages;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* begin() const { return size ? static_cast<const T*>(data) : 0; }
    const T* end() const { return !size ? 0 : static_cast<const T*>(data) + size; }
};

class ExtraAliasInstanceArray : public BSExtraData {
public:
    unsigned int GetAliasID(TESQuest* apQuest) const;

    BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator> pAliasArrayA;
    mutable BSReadWriteLock AliasArrayLock;
};

// src: PC_PDB_2019 0x1400c03a0
unsigned int ExtraAliasInstanceArray::GetAliasID(TESQuest* apQuest) const {
    unsigned int result = 0xFFFFFFFFu;
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(AliasArrayLock);

    const BGSRefAliasInstanceData* end = pAliasArrayA.end();
    for (const BGSRefAliasInstanceData* iter = pAliasArrayA.begin(); iter != end && result == 0xFFFFFFFFu; ++iter) {
        if (iter->alias && iter->quest == apQuest) {
            result = iter->alias->aliasID;
        }
    }

    return result;
}
}   // namespace f4m_1400c03a0

// @f4 0x1400c0440
namespace f4m_1400c0440 {
struct Inner_0440 {
    char pad[0xf6];
    uint8_t field;
};
struct S_0440 {
    Inner_0440* p;
};

int FUN_1400c0440(S_0440* a, S_0440* b)
{
    uint8_t x = a->p->field;
    uint8_t y = b->p->field;
    return y > x ? 1 : (y < x ? -1 : 0);
}
}   // namespace f4m_1400c0440

// @f4 0x1400c0590
namespace f4m_1400c0590 {
extern __declspec(thread) uint32_t DAT_146a8c9c0; // the calling thread's current memory context
extern BSSpinLock DAT_1458d06f0;                  // guards the shared table

void FUN_1400244d0(BSSpinLock* lock, const char* name) throw(); // lock
void FUN_1400a3b90(void* table, void** key) throw();

// Switches the thread's memory context for the scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

// src: reasoned
struct Owner_1400c0590
{
    void FUN_1400c0590(void* key);

    uint8_t unk00[0x18];
    uint8_t table[0x10]; // 0x18
};

// In memory context 0x5E and under the shared lock, adds the key to the owner's table.
void Owner_1400c0590::FUN_1400c0590(void* key)
{
    MemoryContextScope context(0x5E);
    FUN_1400244d0(&DAT_1458d06f0, NULL);
    FUN_1400a3b90(table, &key);
    uint32_t count = DAT_1458d06f0.lockCount;
    uint32_t remaining = count - 1;
    if (remaining == 0)
    {
        DAT_1458d06f0.owningThread = remaining;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&DAT_1458d06f0.lockCount, remaining, count);
    }
    else
    {
        _InterlockedDecrement((long*)&DAT_1458d06f0.lockCount);
    }
}
}   // namespace f4m_1400c0590

// @f4 0x1400c0750
namespace f4m_1400c0750 {
struct Object;
struct Result1;

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned short u10;
	unsigned char u12;
	char pad13[0x5];
	Result1* p18;
};

#pragma pack(push, 1)
struct Result1
{
	unsigned int u0;
	char pad04[0x10];
	unsigned __int64 u14;
	unsigned int u1c;
	char* p20;
	char pad28[0x8];
	unsigned __int64 u30;
};
#pragma pack(pop)

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char DAT_1436d2f10[];
extern void* DAT_142c539b0[];
void FUN_141b0f450(void*, void*);

Object* FUN_1400c0750(Object* apThis)
{
	apThis->u12 = 0x8d;
	apThis->pVtable = DAT_142c539b0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x38, 0, false));
	if (r1)
	{
	r1->u0 = 0;
	r1->u14 = 0;
	r1->u1c = 0;
	r1->u30 = 0;
	r1->p20 = DAT_1436d2f10;
	apThis->p18 = r1;
	return apThis;
	}
	apThis->p18 = 0;
	return apThis;
}
}   // namespace f4m_1400c0750

// @f4 0x1400c0880
namespace f4m_1400c0880 {
struct S_0880 {
    char pad[0x18];
    uint64_t q18;
    uint64_t q20;
    uint64_t q28;
};

bool FUN_1400c0880(S_0880* a, S_0880* b)
{
    uint64_t d = a->q18 - b->q18;
    if (!d) d = a->q20 - b->q20;
    if (!d) d = a->q28 - b->q28;
    return d != 0;
}
}   // namespace f4m_1400c0880

// @f4 0x1400c08b0
namespace f4m_1400c08b0 {
class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool FUN_1400c08b0(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::FUN_1400c08b0(const BSExtraData& other) const
{
    return static_cast<const ExtraCellGodRays&>(other).godRays != godRays;
}
}   // namespace f4m_1400c08b0

// @f4 0x1400c0910
namespace f4m_1400c0910 {
bool FUN_1400c0910(char* apA, char* apB)
{
	return *reinterpret_cast<int*>(apB + 0x18) != *reinterpret_cast<int*>(apA + 0x18);
}
}   // namespace f4m_1400c0910

// @f4 0x1400c0920
namespace f4m_1400c0920 {
// Stand-in for the polymorphic source object reached through the second argument.
struct SourceFunctor {
    virtual void step0();
    virtual void step1();
    virtual void step2();
    virtual void step3();
    virtual void step4();
    virtual void step5();
    virtual void step6();
    virtual void step7();
    virtual const char* GetText();
};

struct SourceArg {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    SourceFunctor functor;
};

struct NameValue {
    void* value;
    int tag;
};

void FUN_140044040(void* dst, const char* text, void* extra);
const char* FUN_1401599b0(const char* value);
void FUN_1400cf8e0(void* self, NameValue* value);
void FUN_141b0f450(void* table, void* data);
void FUN_141b0f2e0(void* table, void* item, void* extra);
void FUN_140575430(void* self, void* data, int flags);
extern int DAT_1438cce00;
extern int DAT_1438cc980;

void FUN_1400c0920(void* self, SourceArg* source, const char* name, void* data, int flags)
{
    const char* text = source->functor.GetText();
    FUN_140044040(self, text, 0);

    if (name) {
        const char* resolved = FUN_1401599b0(name);
        NameValue value;
        value.value = 0;
        value.tag = 0;
        if (resolved && *resolved) {
            FUN_140044040(&value, resolved, 0);
        }
        FUN_1400cf8e0(self, &value);

        void* item = value.value;
        if (item) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, item, 0);
        }
    }

    if (data) {
        FUN_140575430(self, data, flags);
    }
}
}   // namespace f4m_1400c0920

// @f4 0x1400c0a00
namespace f4m_1400c0a00 {
// Forward declarations for types from PDB 1.10.155
struct BSFixedStringCS {  // src: PDB 1.10.155
    void* pData;
};

struct DynamicMemoryManagementPol {};  // src: PDB 1.10.155

struct __declspec(align(8)) BSStringT : DynamicMemoryManagementPol {  // src: PDB 1.10.155
    char* pString;
    unsigned __int16 sLen;
    unsigned __int16 sMaxLen;
};

struct BGSMessage {};  // src: PDB 1.10.155
struct TESQuest {};  // src: PDB 1.10.155
struct TESBoundObject {};  // src: PDB 1.10.155

struct __declspec(align(8)) ExtraTextDisplayData : BSExtraData {  // src: PDB 1.10.155
    BSFixedStringCS DisplayName;       // offset 0x18
    BGSMessage* pDisplayNameText;      // offset 0x20
    TESQuest* pOwnerQuest;             // offset 0x28
    unsigned int uiOwnerInstance;      // offset 0x30
};

// Callee declarations
extern "C" int __fastcall FUN_141b42a90(const BSFixedStringCS* a);  // BSFixedStringCS::QLength
extern "C" void __fastcall FUN_1400c14f0(ExtraTextDisplayData* thisPtr);  // StripCustomNameSuffix
extern "C" void __fastcall FUN_1400c1310(ExtraTextDisplayData* thisPtr, BSStringT* outString, TESBoundObject* apBaseObject);  // BuildDisplayName
extern "C" void __fastcall FUN_141b427f0(BSFixedStringCS* dest, const char* src);  // BSFixedStringCS::operator<<
extern "C" void __fastcall FUN_141b0f450(void* a, void* b);  // MemoryManager::UpdateInitState
extern "C" void __fastcall FUN_141b0f2e0(void* a, void* b, int c);  // MemoryManager::Deallocate

extern "C" const char DAT_142c4bb83[];
extern "C" unsigned char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

// ExtraTextDisplayData::GetDisplayName  // src: PDB 1.10.155
const BSFixedStringCS* __fastcall FUN_1400c0a00(ExtraTextDisplayData* thisPtr, TESBoundObject* apBaseObject) {
    BSFixedStringCS* pDisplayName = &thisPtr->DisplayName;
    if (FUN_141b42a90(pDisplayName) == 0) {
        if (thisPtr->pDisplayNameText == nullptr && thisPtr->pOwnerQuest == nullptr && thisPtr->uiOwnerInstance == -2) {
            FUN_1400c14f0(thisPtr);
        }
        BSStringT displayname;
        displayname.pString = nullptr;
        displayname.sLen = 0;
        displayname.sMaxLen = 0;
        FUN_1400c1310(thisPtr, &displayname, apBaseObject);
        const char* pString = DAT_142c4bb83;
        if (displayname.pString != nullptr) {
            pString = displayname.pString;
        }
        FUN_141b427f0(pDisplayName, pString);
        char* pDisplayString = displayname.pString;
        if (pDisplayString != nullptr) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, pDisplayString, 0);
        }
    }
    return pDisplayName;
}
}   // namespace f4m_1400c0a00

// @f4 0x1400c0ad0
namespace f4m_1400c0ad0 {
extern "C" {
extern uint64_t DAT_1458d0680;
extern uint32_t DAT_1458d0688;
extern const char DAT_142c4bb83[];
void DAT_142b543f0();

void FUN_141b42740(uint64_t* string, const char* text);
int FUN_142936bcc(void (*callback)());
void FUN_141b42850(void* destination, const uint64_t* source);
}

// src: reasoned name from the fixed-string initialization and assignment calls.
void AssignStaticFixedString(void* object)
{
    if ((DAT_1458d0688 & 1u) == 0) {
        DAT_1458d0688 |= 1u;
        FUN_141b42740(&DAT_1458d0680, DAT_142c4bb83);
        FUN_142936bcc(DAT_142b543f0);
    }

    FUN_141b42850(static_cast<uint8_t*>(object) + 0x18, &DAT_1458d0680);
}
}   // namespace f4m_1400c0ad0

// @f4 0x1400c0b30
namespace f4m_1400c0b30 {
extern "C" void FUN_141b427f0(void* storage, const char* text);

// src: reasoned name
void InitializeTextIfEmpty(void* self, const char* text)
{
    uint8_t* object = static_cast<uint8_t*>(self);
    if (*reinterpret_cast<const uint64_t*>(object + 0x20) == 0 &&
        *reinterpret_cast<const uint64_t*>(object + 0x28) == 0) {
        FUN_141b427f0(object + 0x18, text);
        *reinterpret_cast<uint16_t*>(object + 0x40) =
            static_cast<uint16_t>(strlen(text));
        *reinterpret_cast<int32_t*>(object + 0x30) = -2;
    }
}
}   // namespace f4m_1400c0b30

// @f4 0x1400c0b90
namespace f4m_1400c0b90 {
extern void (*DAT_142c178f8)(__int64, __int64, __int64, int);
void FUN_141b427f0(__int64, __int64);
void FUN_141b42850(__int64, __int64);
__declspec(noalias) __int64 FUN_141b42900(__int64);
unsigned int FUN_141b42a90(__int64);

struct U_lframe_1400c0b90 { __int64 q[34]; U_lframe_1400c0b90() {} }; void FUN_1400c0b90(__int64 a0, __int64 a1)
{
    U_lframe_1400c0b90 lframe;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned short v1021;
    __int64 v1022;
    unsigned int v1027;
    unsigned short v1036;
    unsigned __int64 v1037;
    __int64 v1038;
    __int64 v1039;
    __int64 v1044;
    __int64 v1053;
    __int64 v1054;
    __int64 v1055;
    unsigned int v1056;
    __int64 v1070;
    __int64 v1071;
    v1004 = (__int64)((__int64)(a1));
    v1005 = (__int64)((__int64)(a0));
    if ((__int64)*(__int64*)((char*)((__int64)(a1)) + 32) == (__int64)0) {
        if ((__int64)*(__int64*)((char*)((__int64)(a1)) + 40) == (__int64)0) {
            if ((int)*(int*)((char*)((__int64)(a1)) + 48) == (int)(-2)) {
                v1006 = (__int64)((__int64)(a1) + (__int64)24);
                v1007 = (__int64)((__int64)(a0) + (__int64)24);
                FUN_141b42850((__int64)(v1007), (__int64)(v1006));
                v1021 = (unsigned int)(*(unsigned short*)((char*)(v1004) + 64));
                *(unsigned short*)((char*)(v1005) + 64) = (unsigned short)((unsigned short)(v1021));
                if ((__int64)*(__int64*)((char*)(v1005) + 32) == (__int64)0) {
                    if ((__int64)*(__int64*)((char*)(v1005) + 40) == (__int64)0) {
                        if ((int)*(int*)((char*)(v1005) + 48) == (int)(-2)) {
                            v1022 = (__int64)(v1005 + (__int64)24);
                            v1027 = (int)FUN_141b42a90((__int64)(v1022));
                            v1036 = (unsigned int)((unsigned short)(v1021));
                            if (v1027 > v1036) {
                                v1037 = (unsigned int)((int)259);
                                if ((unsigned short)(v1021) < (unsigned short)(v1037)) {
                                    v1037 = (unsigned int)((unsigned short)(v1021));
                                }
                                v1038 = (__int64)(v1005 + (__int64)24);
                                v1039 = (unsigned int)(v1037);
                                v1044 = (__int64)FUN_141b42900((__int64)(v1038));
                                v1053 = (__int64)(v1039 + (__int64)1);
                                v1054 = (__int64)((__int64)&lframe);
                                v1055 = (__int64)(v1044);
                                v1056 = (unsigned int)((unsigned int)(v1039));
                                DAT_142c178f8((__int64)(v1054), (__int64)(v1053), (__int64)(v1055), (int)((int)(v1056)));
                                v1070 = (__int64)((__int64)&lframe);
                                v1071 = (__int64)(v1005 + (__int64)24);
                                *(unsigned char*)((char*)((__int64)&lframe) + v1039) = (unsigned char)((unsigned char)0);
                                FUN_141b427f0((__int64)(v1071), (__int64)(v1070));
                            }
                        }
                    }
                }
            }
        }
    }
    return;
}
}   // namespace f4m_1400c0b90

// @f4 0x1400c0c70
namespace f4m_1400c0c70 {
// The object whose two payloads are forwarded.  src: reasoned name
struct PayloadOwner
{
    uint8_t m_auGap00[0x28];  // 0x00
    void* m_pFirst;           // 0x28
    uint32_t m_uFirst;        // 0x30
    void* m_pSecond;          // 0x38
};

extern "C" void FUN_140575430(void* target, void* payload, uint32_t flags);
extern "C" void FUN_1400cfc50(void* target, void* payload);

// Forwards both payloads of the owner to the given target.
// src: reasoned name
void FUN_1400c0c70(PayloadOwner* self, void* target)
{
    if (self->m_pFirst != NULL)
        FUN_140575430(target, self->m_pFirst, self->m_uFirst);

    if (self->m_pSecond != NULL)
    {
        void* payload = self->m_pSecond;
        FUN_1400cfc50(target, &payload);
    }
}
}   // namespace f4m_1400c0c70

// @f4 0x1400c0e30
namespace f4m_1400c0e30 {
struct Item {
    uint64_t key;
    void* value;
};

struct Array {
    Item* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

struct Holder {
    uint8_t pad0[0x38];
    Array* array;
};

void* FUN_1400c0e30(Holder* holder, void** key)
{
    void* result = 0;
    Array* arr = holder->array;
    if (arr) {
        Item* it = arr->size == 0 ? 0 : arr->data;
        Item* last = arr->size == 0 ? 0 : arr->data + arr->size;
        for (; it != last; ++it) {
            if (it->key == (uint64_t)*key) {
                result = it->value;
                break;
            }
        }
    }
    return result;
}
}   // namespace f4m_1400c0e30
