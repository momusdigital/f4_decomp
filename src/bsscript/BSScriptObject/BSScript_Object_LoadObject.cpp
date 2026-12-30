#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define CACHEDERRORMESSAGE_CHARPTR_SPECIAL_MEMBERS
#include "BSScript_ICachedErrorMessage.h"
#include "BSScript_IVirtualMachine.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"

class BSStorage {
  public:
    virtual ~BSStorage();
    virtual size_t getSize() const = 0;
    virtual size_t getPosition() const = 0;
    virtual int seek(size_t, int) const = 0;
    // Each read tests the 32-bit status for zero.
    virtual int read(size_t, void*) const = 0;
};

extern int BSsprintf_char_uint64(char* apBuffer, size_t auiSize, const char* apFormat, ...);

// Pages of N elements chained by a next pointer behind the elements.
template <class T, class Alloc, unsigned int N> class BSTObjectArena : public Alloc {
  public:
    struct Page {
        T entries[N];
        Page* pNext;
    };
    struct Iterator {
        T* pValue;
        Page* pPage;
        Iterator(T* apValue, Page* apPage) : pValue(apValue), pPage(apPage) {}
        void Advance() {
            if (++pValue >= pPage->entries + N) {
                pPage = pPage->pNext;
                if (pPage)
                    pValue = pPage->entries;
            }
        }
    };
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    T* pCurrAddPos;
    T* pCurrHeadPos;
    unsigned int Size;

    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~BSTObjectArena();

    Iterator end() const {
        T* pCurrent = pCurrAddPos;
        if (pCurr && pCurrent >= pCurr->entries + N && pCurr->pNext)
            pCurrent = pCurr->pNext->entries;
        return Iterator(pCurrent, 0);
    }
    Iterator begin() const { return pCurrHeadPos == pCurrAddPos ? end() : Iterator(pHead ? pCurrHeadPos : 0, pHead); }
};

// Thread-local memory context (offset 0x9c0 of the thread block), saved and restored around the function.
extern __declspec(thread) unsigned etMemContextS;

template <class T> static inline bool Read(const BSStorage& storage, T& value) {
    T read;
    const int status = storage.read(sizeof(T), &read);
    if (!status)
        value = read;
    return !status;
}

struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
    ~MemoryContext() { etMemContextS = previous; }
};

extern const char str_Failed_to_read_basic_script_data_for_s_a[];
extern const char str_Could_not_find_type_s_in_the_type_table[];
extern const char str_Variable_index_u_from_variable_index_tab[];
extern const char str_Failed_to_read_variable_data_for_variabl[];
extern const char str_Failed_to_read_variable_count_for_script[];
extern const unsigned int BSScript_Internal_ReadableTypeTable_uiInvalidVariableIndexC;

namespace BSScript {

class Stack : public BSIntrusiveRefCounted {
  public:
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    ~Stack();
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};

// Smart pointer released at scope exit (intrusive count at +0).
struct StackRef {
    Stack* ptr;
    StackRef() : ptr(0) {}
    ~StackRef() {
        Stack* stack = ptr;
        if (stack && !stack->DecRef())
            delete stack;
    }
};

class ObjectTypeInfo;
namespace Internal {
class ReadableStringTable;
class ReadableTypeTable;
} // namespace Internal

// BSScript::Variable: 16 bytes, a type tag and a value.
class Variable {
  public:
    union {
        TypeInfo kType;
        TypeInfo::RawType eType;
    };
    unsigned __int64 value;
    Variable() {
        kType.uData = 0;
        value = 0;
        eType = TypeInfo::RawType(0);
    }
};

// The save interface supplies the stack at slot 18 and the two tables at slots 21 and 24.
class IVMSaveLoadInterface {
  public:
    struct Methods {
        void* beforeStack[18];
        bool (*GetStackByID)(const IVMSaveLoadInterface*, unsigned int, StackRef&);
        void* beforeStrings[2];
        const Internal::ReadableStringTable* (*GetReadableStringTable)(const IVMSaveLoadInterface*);
        void* beforeTypes[2];
        const Internal::ReadableTypeTable* (*GetReadableTypeTable)(const IVMSaveLoadInterface*);
    };
    const Methods* methods;
};

struct IObjectHandlePolicy {
    struct Methods {
        void* beforeHandleString[15];
        void (*GetHandleString)(const IObjectHandlePolicy*, unsigned __int64, BSFixedString&);
    };
    const Methods* methods;
};

class ObjectTypeInfo {
  public:
    char beforeName[0x10];
    BSFixedString name; // +0x10
};

class Object;

} // namespace BSScript

extern BSScript::IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

extern bool BSScript_Internal_ReadableStringTable_ReadString(BSScript::Internal::ReadableStringTable const* self, const BSStorage& aInput,
                          BSFixedString& arString); // ReadableStringTable::ReadString
extern bool BSScript_Internal_ReadableTypeTable_GetTypeIndexArray(
    BSScript::Internal::ReadableTypeTable const* self, const BSFixedString& asType,
    BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>& arIndexArray); // ReadableTypeTable::GetTypeIndexArray
extern bool BSScript_Variable_ReadVariable(BSScript::Variable* self, const BSStorage& aStorage,
                          const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, BSScript::IVirtualMachine& arVM,
                          bool& arbDataValid);                           // Variable::ReadVariable
extern unsigned int BSScript_ObjectTypeInfo_GetVariableCount(const BSScript::ObjectTypeInfo* self); // ObjectTypeInfo::GetVariableCount
extern bool BSScript_ObjectTypeInfo_GetVariableIsConst(const BSScript::ObjectTypeInfo* self, unsigned int auiVarIndex,
                          bool abCheckValid);                                           // GetVariableIsConst
extern void BSScript_Variable_Assign(BSScript::Variable* self, const BSScript::Variable& arOther); // Variable::Assign
extern void BSScript_Variable_Cleanup(BSScript::Variable* self);                                    // Variable::Cleanup

namespace BSScript {

class Object {
  public:
    unsigned int bConstructed : 1; // 0x0
    unsigned int bInitialized : 1;
    unsigned int bValid : 1;
    unsigned int uiRemainingPropsToInit : 29;
    // All type lookups borrow the pointer held by the intrusive smart pointer.
    ObjectTypeInfo* pType;
    BSFixedString sCurrentState; // 0x10
    // The lock word holds the stack pointer and a tag in the low bit.
    union {
        Stack* pLockStructure; // 0x18
        volatile long lLockBits;
    };
    unsigned __int64 hHandle;             // 0x20
    unsigned int uiRefCountAndHandleLock; // 0x28
    Variable* Variables() {
        return reinterpret_cast<Variable*>(this + 1);
    } // The variable array follows the fixed header.

    bool IsValid() const { return bValid != 0; }

    static bool LoadObject(Object* apObjectToLoad, const BSStorage& arkStorage,
                           const IVMSaveLoadInterface& akSaveLoadInterface, IVirtualMachine& arkVM,
                           bool& arbDataValid, unsigned int& aruiLockedToStackID);
};

// src: PC_PDB_2019 0x1426ec8a0
bool Object::LoadObject(Object* apObjectToLoad, const BSStorage& arkStorage,
                        const IVMSaveLoadInterface& akSaveLoadInterface, IVirtualMachine& arkVM, bool& arbDataValid,
                        unsigned int& aruiLockedToStackID) {
    MemoryContext context(0x14);
    unsigned char ucFlags = 0;
    bool bsuccess = Read(arkStorage, ucFlags);
    if (apObjectToLoad) {
        apObjectToLoad->bConstructed = apObjectToLoad->IsValid() && (ucFlags & 1);
        apObjectToLoad->bInitialized = (ucFlags & 8) != 0;
        apObjectToLoad->bValid = apObjectToLoad->IsValid() && (ucFlags & 2);
    }
    bool bLockedToStack = (ucFlags & 4) != 0;
    bool bhasLockBit = (ucFlags & 0x10) != 0;
    BSFixedString scurrentStateRead;
    bool bok = bsuccess && BSScript_Internal_ReadableStringTable_ReadString(akSaveLoadInterface.methods->GetReadableStringTable(&akSaveLoadInterface),
                                         arkStorage, scurrentStateRead);
    unsigned int uiRemainingProps = 0;
    bsuccess = bok && Read(arkStorage, uiRemainingProps);
    if (apObjectToLoad) {
        apObjectToLoad->sCurrentState = scurrentStateRead;
        apObjectToLoad->uiRemainingPropsToInit = uiRemainingProps;
    }

    bool bstackValid = true;
    aruiLockedToStackID = 0;
    if (bLockedToStack) {
        bsuccess = bsuccess && Read(arkStorage, aruiLockedToStackID);
        if (apObjectToLoad) {
            StackRef ptempStack;
            bstackValid =
                akSaveLoadInterface.methods->GetStackByID(&akSaveLoadInterface, aruiLockedToStackID, ptempStack);
            if (ptempStack.ptr) {
                apObjectToLoad->pLockStructure = ptempStack.ptr;
                ptempStack.ptr->IncRef();
            }
        }
    }
    if (bhasLockBit && apObjectToLoad) {
        // Publish the tag without overwriting a concurrent change to the stack pointer.
        long lOld;
        do {
            lOld = apObjectToLoad->lLockBits;
        } while (_InterlockedCompareExchange(&apObjectToLoad->lLockBits, lOld | 1, lOld) != lOld);
    }

    if (!(bsuccess && bstackValid) && apObjectToLoad) {
        BSFixedString kobjAttachedTo;
        BSScript_Object_pHandlePolicy->methods->GetHandleString(BSScript_Object_pHandlePolicy, apObjectToLoad->hHandle, kobjAttachedTo);
        char serrorText[0x400];
        BSsprintf_char_uint64(serrorText, sizeof(serrorText), str_Failed_to_read_basic_script_data_for_s_a, apObjectToLoad->pType->name.QString(),
                      kobjAttachedTo.QString());
        BSScript::Internal::CachedErrorMessageImpl<char*> msg(serrorText);
        arkVM.PostCachedErrorToLogger(msg, ErrorLogger::ERR_ERROR);
    }
    arbDataValid = arbDataValid && bstackValid;

    const unsigned int uiVarCount = apObjectToLoad ? BSScript_ObjectTypeInfo_GetVariableCount(apObjectToLoad->pType) : 0;

    unsigned int uiNumVars;
    bool bresult;
    if (bsuccess && arkStorage.read(sizeof(uiNumVars), &uiNumVars) == 0) {
        bresult = true;
        BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32> kvarIndexArray;
        bool bindexValid = false;
        if (apObjectToLoad) {
            bindexValid = BSScript_Internal_ReadableTypeTable_GetTypeIndexArray(akSaveLoadInterface.methods->GetReadableTypeTable(&akSaveLoadInterface),
                                        apObjectToLoad->pType->name, kvarIndexArray);
            if (!bindexValid) {
                BSFixedString kobjAttachedTo;
                BSScript_Object_pHandlePolicy->methods->GetHandleString(BSScript_Object_pHandlePolicy, apObjectToLoad->hHandle, kobjAttachedTo);
                char serrorText[0x400];
                BSsprintf_char_uint64(serrorText, sizeof(serrorText), str_Could_not_find_type_s_in_the_type_table, apObjectToLoad->pType->name.QString());
                BSScript::Internal::CachedErrorMessageImpl<char*> msg(serrorText);
                arkVM.PostCachedErrorToLogger(msg, ErrorLogger::ERR_WARNING);
            }
        }
        BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Iterator it = kvarIndexArray.begin();
        // The saved count controls iteration even if the current type has fewer variables.
        struct VariableCount {
            unsigned count;
        } limit = {uiNumVars};
        for (unsigned int i = 0; bresult && i < limit.count; ++i) {
            Variable kvariableRead;
            bresult = BSScript_Variable_ReadVariable(&kvariableRead, arkStorage, akSaveLoadInterface, arkVM, arbDataValid);
            if (apObjectToLoad && bindexValid && apObjectToLoad->IsValid()) {
                if (bresult) {
                    if (it.pValue != kvarIndexArray.end().pValue) {
                        unsigned int uiIndex = *it.pValue;
                        if (uiIndex != BSScript_Internal_ReadableTypeTable_uiInvalidVariableIndexC && !BSScript_ObjectTypeInfo_GetVariableIsConst(apObjectToLoad->pType, uiIndex, true)) {
                            if (uiIndex < uiVarCount) {
                                BSScript_Variable_Assign(&apObjectToLoad->Variables()[uiIndex], kvariableRead);
                            } else {
                                char serrorText[0x400];
                                BSsprintf_char_uint64(serrorText, sizeof(serrorText), str_Variable_index_u_from_variable_index_tab, uiIndex,
                                              apObjectToLoad->pType->name.QString());
                                BSScript::Internal::CachedErrorMessageImpl<char*> msg(serrorText);
                                arkVM.PostCachedErrorToLogger(msg, ErrorLogger::ERR_WARNING);
                            }
                        }
                    }
                } else {
                    BSFixedString kobjAttachedTo;
                    BSScript_Object_pHandlePolicy->methods->GetHandleString(BSScript_Object_pHandlePolicy, apObjectToLoad->hHandle, kobjAttachedTo);
                    char serrorText[0x400];
                    BSsprintf_char_uint64(serrorText, sizeof(serrorText), str_Failed_to_read_variable_data_for_variabl, i,
                                  apObjectToLoad->pType->name.QString(), kobjAttachedTo.QString());
                    BSScript::Internal::CachedErrorMessageImpl<char*> msg(serrorText);
                    arkVM.PostCachedErrorToLogger(msg, ErrorLogger::ERR_ERROR);
                }
            }
            if (it.pValue != kvarIndexArray.end().pValue)
                it.Advance();
            BSScript_Variable_Cleanup(&kvariableRead);
        }
    } else {
        bresult = false;
        if (apObjectToLoad) {
            BSFixedString kobjAttachedTo;
            BSScript_Object_pHandlePolicy->methods->GetHandleString(BSScript_Object_pHandlePolicy, apObjectToLoad->hHandle, kobjAttachedTo);
            char serrorText[0x400];
            BSsprintf_char_uint64(serrorText, sizeof(serrorText), str_Failed_to_read_variable_count_for_script, apObjectToLoad->pType->name.QString(),
                          kobjAttachedTo.QString());
            BSScript::Internal::CachedErrorMessageImpl<char*> msg(serrorText);
            arkVM.PostCachedErrorToLogger(msg, ErrorLogger::ERR_ERROR);
        }
    }
    return bresult;
}

} // namespace BSScript
