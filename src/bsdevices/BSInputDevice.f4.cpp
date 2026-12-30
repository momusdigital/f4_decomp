// Functions of bsdevices/BSInputDevice in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <new>
#include <stdio.h>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"

// @f4 0x141b2fcf0  bsdevices/BSInputDevice.cpp:72
enum INPUT_DEVICE {
    INPUT_DEVICE_NONE = -1,
    INPUT_DEVICE_KEYBOARD = 0,
    INPUT_DEVICE_MOUSE = 1,
    INPUT_DEVICE_GAMEPAD = 2,
    INPUT_DEVICE_VKEYBOARD = 3
};

enum MEM_CONTEXT {
    MC_DEFAULT = 0,
    MC_INPUT = 0x56
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool abPush = true, const char* apFile = NULL, int aiLine = 0) {
        (void)abPush;
        (void)apFile;
        (void)aiLine;
        eOldContext = etMemContextS;
        etMemContextS = aeContext;
    }

    ~AutoMemContext() {
        etMemContextS = eOldContext;
    }

private:
    MEM_CONTEXT eOldContext;
};

class BSFixedStringCS : public BSFixedString {
public:
    BSFixedStringCS();
    BSFixedStringCS(const char* apString);
    ~BSFixedStringCS();
    BSFixedStringCS& operator=(BSFixedStringCS&& aOther);
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& auiCRC, uint32_t auiData, uint32_t auiSeed);
    void GenerateCRC(uint32_t& auiCRC, uint64_t auiData, uint32_t auiSeed);
}


template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    static uint32_t Hash(const uint32_t& aKey) {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey, 0);
        return uiHash;
    }

    static uint32_t Hash(const BSFixedStringCS& aKey) {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<uint64_t>(aKey.pData), 0);
        return uiHash;
    }
};


template <class Entry>
struct BSTScatterTableHeapAllocator {
    uint64_t pad0;
    Entry* pEntries;
};

template <class Key, class Value, class KVStorage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef KVStorage KVStorageType;
    typedef HashPolicy HashPolicyType;
    typedef Allocator AllocatorType;
};

template <class Traits>
struct BSTScatterTableKernel {
    typedef typename Traits::KeyType KeyType;
    typedef typename Traits::ValueType ValueType;
    typedef BSTScatterTableEntry<KeyType, ValueType, typename Traits::KVStorageType> EntryType;

    struct NoOpPreviousValueFunctor {};

    template <class Functor>
    bool SetAt(EntryType* apEntries, uint32_t auiHash, const KeyType& aKey, const ValueType& aVal, Functor& aFunctor);

    uint32_t uiPad;
    uint32_t uiCapacity;
    uint32_t uiFreeCount;
    uint32_t uiFreeIndex;
    EntryType* pSentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Traits::KeyType KeyType;
    typedef typename Traits::ValueType ValueType;
    typedef typename Traits::HashPolicyType HashPolicyType;
    typedef typename Traits::AllocatorType AllocatorType;

    bool SetAt(const KeyType& aKey, const ValueType& aVal) {
        typename Kernel::NoOpPreviousValueFunctor functor;
        uint32_t uiHash = HashPolicyType::Hash(aKey);
        while (!Kernel::SetAt(kAllocator.pEntries, uiHash, aKey, aVal, functor)) {
            Rehash();
        }
        return true;
    }

private:
    void Rehash();

    AllocatorType kAllocator;
};

template <class Key, class Value, class KVStorage, template <class> class HashPolicy, template <class> class Allocator, unsigned int N>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, KVStorage, HashPolicy<Key>, Allocator<BSTScatterTableEntry<Key, Value, KVStorage> >, N> > {
};

template <class Key, class Value>
class BSTDefaultScatterTable : public BSTScatterTable<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8> {
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap {
public:
    bool SetAt(const Key& aKey, const Value& aVal) {
        return kTable.SetAt(aKey, aVal);
    }

private:
    uint64_t pad0;
    Table<Key, Value> kTable;
};

class BSInputDevice {
public:
    struct InputButton {
        BSFixedStringCS name;
        float fCurrentHeldTime;
        uint32_t uiKeyCode;

        InputButton() {}
    };

    virtual ~BSInputDevice();

protected:
    void ParseFileLine(const char* apLineA, unsigned int auiFileLine);

    INPUT_DEVICE eDeviceType;
    int _DeviceID;
    BSTHashMap<uint32_t, InputButton*, BSTDefaultScatterTable> DeviceButtons;
    BSTHashMap<BSFixedStringCS, uint32_t, BSTDefaultScatterTable> ButtonNameIDMap;
};

// src: PC_PDB_2019 0x141b2fcf0
void BSInputDevice::ParseFileLine(const char* apLineA, unsigned int auiFileLine) {
    (void)auiFileLine;
    AutoMemContext context(MC_INPUT);
    if (!apLineA) {
        return;
    }

    // Q14: separate address-taken and register-held pointers match the original home-slot spill and rdi lifetime
    InputButton* pnewButton;
    InputButton* pButton;
    if (InputButton* pAlloc = static_cast<InputButton*>(MemoryManager::Instance().Allocate(sizeof(InputButton), 0, false))) {
        ::new (pAlloc) InputButton();
        pnewButton = pAlloc;
        pAlloc->fCurrentHeldTime = 0.0f;
        pAlloc->uiKeyCode = 0;
        pButton = pAlloc;
    } else {
        pButton = NULL;
        pnewButton = NULL;
    }

    char tempString[1024];
    uint32_t uihardwareVal = 0;
    char* pcontext = NULL;
    strncpy_s(tempString, sizeof(tempString), apLineA, sizeof(tempString) - 1);
    tempString[sizeof(tempString) - 1] = '\0';

    char* pToken = strtok_s(tempString, "\t\r", &pcontext);
    if (pToken) {
        pButton->name = BSFixedStringCS(pToken);
    }

    pToken = strtok_s(NULL, "\t\r", &pcontext);
    if (pToken) {
        sscanf_s(pToken, "%x", &uihardwareVal);
    }

    pToken = strtok_s(NULL, "\t\r", &pcontext);
    if (pToken) {
        sscanf_s(pToken, "%u", &pButton->uiKeyCode);
    }

    DeviceButtons.SetAt(uihardwareVal, pnewButton);
    ButtonNameIDMap.SetAt(pButton->name, uihardwareVal);
}
