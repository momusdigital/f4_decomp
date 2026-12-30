// Functions of game/interface/menus/CreationClubMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <functional>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "shared/DynamicMemoryManagementPol.h"
#include "types/ScrapHeap.h"

// @f4 0x140b4f1e0  game/interface/menus/CreationClubMenu.cpp:1684
#pragma push_macro("SF_INLINE")
namespace ns_CreationClub_CreateQuickAccount {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform


// BSTArrayBase::~BSTArrayBase and BSTArrayHeapAllocator::~BSTArrayHeapAllocator  src: PC_PDB_2019 (bound names; not
// declared by BSTArray.h yet)
void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    ~BSTArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }

    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
};


// The engine's string.  src: PC_PDB_2019 (class name)
template <class C, int N, class Policy>
class BSStringT {
public:
    ~BSStringT()
    {
        C* string = data;
        if (string) {
            MemoryManager::GetSingleton().Deallocate(string, false);
            data = 0;
        }
    }

    // src: PC_PDB_2019 (bound name)
    bool Set(const C* string, size_t length);

    C* data;
    uint16_t size;
    uint16_t capacity;
};

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {};

    // What a new Bethesda.net account is made with.  src: PC_PDB_2019 (class name); layout src: reasoned (the
    // constructor and the inlined destructor)
    class BSBNetAccountInfo {
    public:
        // src: PC_PDB_2019 (bound names)
        BSBNetAccountInfo();
        void AcceptLegalDocument(int document);

        BSStringT<char, -1, DynamicMemoryManagementPol> email;      // +00
        BSStringT<char, -1, DynamicMemoryManagementPol> password;   // +10
        bool newsChecked;                                            // +20
        bool coppaChecked;                                           // +21
        BSTArray<int> acceptedDocuments;                             // +28
    };

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        typedef std::function<void (BNetResult, uint64_t)> Callback;

        // src: PC_PDB_2019 (bound names)
        BNetResult Logout();
        uint64_t CreateQuickAccountAsync(const BSBNetAccountInfo& info, Callback callback);
    };
}

// The platform singleton.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {
        kCreateQuickAccount = 6,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name and layout)
    struct AsyncModRequest {
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
        virtual ~AsyncModRequest();

        uint64_t _ID;
        ASYNC_REQUEST_TYPE _Type;
        BSPlatform::BNetResult _Result;
        const char* _AffectedContentID;
    };

    // A request that keeps a movie value for its answer.  src: PC_PDB_2019 (class name); layout src: reasoned (the
    // value at +0x20)
    struct SavedGFxValueRequest : AsyncModRequest {
        // src: PC_PDB_2019 (bound name)
        SavedGFxValueRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, Scaleform::GFx::Value value, const char* contentId);

        Scaleform::GFx::Value _Value;   // +20
    };

    // A legal document the user must accept.  src: reasoned (0x40 bytes, its id first)
    struct LegalDocument {
        int id;
        uint8_t pad04[0x3c];
    };
    // The legal documents shown on the EULA screen.  src: reasoned
    extern BSTArray<LegalDocument> CreationClub_LegalDocsA;

    // src: PC_PDB_2019 (bound names)
    void ShowSpinnerText(const char* text);
    void StandardBnetCallbackFn(BSPlatform::BNetResult result, uint64_t handle);
    void AddAsyncRequest_NoCreate(AsyncModRequest* request);
    void ReturnToLoginAfterFailure(BSPlatform::BNetResult result, ASYNC_REQUEST_TYPE type);

    void CreateQuickAccount(Scaleform::GFx::Value& astrEmailAddress, bool aCoppaChecked, bool aNewsChecked);
}

// Logs out, then asks Bethesda.net for a quick account with the given email and the accepted legal documents; the
// email value is kept for the answer.  src: PC_PDB_2019 0x140b4f1e0
void CreationClub::CreateQuickAccount(Scaleform::GFx::Value& astrEmailAddress, bool aCoppaChecked, bool aNewsChecked)
{
    BSTSingletonSDMBase_pinstanceS_BSPlatform->Logout();
    ShowSpinnerText("$Creating quick account...");
    BSPlatform::BSBNetAccountInfo quickAcctInfo;
    quickAcctInfo.email.Set(astrEmailAddress.GetString(), 0);
    quickAcctInfo.coppaChecked = aCoppaChecked;
    quickAcctInfo.newsChecked = aNewsChecked;
    for (uint32_t i = 0; i < CreationClub_LegalDocsA.size; ++i) {
        quickAcctInfo.AcceptLegalDocument(CreationClub_LegalDocsA[i].id);
    }
    uint64_t handle;
    SavedGFxValueRequest* request =
        (handle = BSTSingletonSDMBase_pinstanceS_BSPlatform->CreateQuickAccountAsync(quickAcctInfo, BSPlatform::BSBethesdaPlatform::Callback(StandardBnetCallbackFn)))
            != (uint64_t)-1
        ? new SavedGFxValueRequest(kCreateQuickAccount, handle, Scaleform::GFx::Value(static_cast<const char*>(0)), 0)
        : 0;
    if (handle != (uint64_t)-1) {
        AddAsyncRequest_NoCreate(request);
    }
    if (request) {
        request->_Value = astrEmailAddress;
    } else {
        ReturnToLoginAfterFailure(static_cast<BSPlatform::BNetResult>(0x142), kCreateQuickAccount);
    }
}
}   // namespace ns_CreationClub_CreateQuickAccount
#pragma pop_macro("SF_INLINE")

// @f4 0x140b510f0  game/interface/menus/CreationClubMenu.cpp:3286
#pragma push_macro("SF_INLINE")
namespace ns_CreationClub_InstallCreation_NoUpdate {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsArray() const { return GetType() == VT_Array; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsObject() const
    {
        return GetType() == VT_Object || GetType() == VT_Array || GetType() == VT_DisplayObject ||
               GetType() == VT_Closure;
    }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// The engine's ref-counted string handle.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound names)
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    // BSFixedString::operator const char*, inline in the game.  src: modding community (Buffout 4 PDB)
    operator const char*() const { return QString(); }
    void* data;
};

// A file opened from the system.  src: PC_PDB_2019 (class name); layout src: reasoned (the size of the local, which
// ends at the saved registers)
class BSSystemFileStorage {
public:
    // src: PC_PDB_2019 (bound names)
    BSSystemFileStorage(const char* path, unsigned int accessMode, unsigned int openMode);
    virtual ~BSSystemFileStorage();
    bool IsGood() const;
    uint8_t pad08[0x38];
};

// A BSTArray block taken from a scrap heap.  src: PC_PDB_2019 (class name and layout)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
    // BSScrapArrayAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void Deallocate();
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

// BSTArrayBase::BSTArrayBase and BSTArrayBase::~BSTArrayBase, called by placeholder as BSTArray.h says.
// src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase& array);
void BSTArrayBase_dtor(BSTArrayBase* array);

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* item) : current(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
    ~BSTArrayIterator() {}
    T& operator*() const { return *current; }
    T* operator->() const { return current; }
    BSTArrayIterator& operator++()
    {
        ++current;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
    T* current;
};

// A BSTArray on a scrap heap.  src: PC_PDB_2019 (class name)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    BSScrapArray() { BSTArrayBase_ctor(*this); }
    ~BSScrapArray()
    {
        if (data) {
            T* item = static_cast<T*>(data);
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                item[i].~T();
            }
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    iterator begin()
    {
        T* item = static_cast<T*>(data);
        if (!size) {
            item = 0;
        }
        return iterator(item);
    }
    iterator end()
    {
        T* item;
        if (!size) {
            item = 0;
        } else {
            item = static_cast<T*>(data) + size;
        }
        return iterator(item);
    }
};

// A string kept in a fixed buffer of 260 characters: BSStringT<char,260,FixedLengthMemoryManagementPol> in the
// game's source (src: PC_PDB_2019), named here as the shared symbol map binds it.  src: modding community (Buffout 4
// PDB); layout src: reasoned (the string pointer and its lengths after the buffer)
class FixedStringBuffer260 {
public:
    FixedStringBuffer260() : pString(0), sLen(0), sMaxLen(0) {}
    const char* GetString() const { return pString ? pString : ""; }
    char buffer[260];
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};
// BSStringT<char,260,FixedLengthMemoryManagementPol>::SPrintF (src: PC_PDB_2019 0x140046b70), under the name the shared
// symbol map binds.  src: modding community (Buffout 4 PDB)
int FormatFixedString260(FixedStringBuffer260* buffer, const char* format, ...);

// The game's data folders.  src: PC_PDB_2019 (class name); layout src: reasoned (the root folder's text)
class BSGameDataSystemUtility {
public:
    // src: PC_PDB_2019 (bound name)
    static BSGameDataSystemUtility& QInstance();
    uint8_t pad000[0x44c];
    char rootPath[260];   // +44C
};

// How a file is opened.  src: PC_PDB_2019 (class and enum names)
class NiFile {
public:
    enum OpenMode {
        READ_ONLY = 0,
    };
};

// A plugin file.  src: PC_PDB_2019 (class name); layout src: reasoned (the allocation size and the test before
// AddToDataHandler)
class BSFile;
class TESFile {
public:
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
    // src: PC_PDB_2019 (bound names)
    TESFile(const char* path, const char* name, unsigned int flags, NiFile::OpenMode mode, TESFile* parent);
    void SetChecked(bool checked);
    void AddToDataHandler();

    uint8_t pad000[0x50];
    BSFile* file;   // +50
    uint8_t pad058[0x368];
};
// The game's loaded data.  src: PC_PDB_2019 (class name)
class TESDataHandler {
public:
    // src: PC_PDB_2019 (bound name)
    TESFile* GetListFile(const char* name);
};
// The data handler.  src: PC_PDB_2019 (TESDataHandler* pinstanceS)
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// The Creation Club's plugin helpers.  src: PC_PDB_2019 (namespace name)
namespace CreationClubPluginUtility {
    // src: PC_PDB_2019 (bound names)
    void GetManifestFilepath(Scaleform::GFx::Value& entry, BSFixedString& path);
    void GetPluginFilesFromManifest(const BSSystemFileStorage& manifest, BSScrapArray<BSFixedString>& plugins);
}

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    bool InstallCreation_NoUpdate(Scaleform::GFx::Value& arModEntry);
}

// Loads each plugin the creation's manifest lists (adding the ones the game does not know yet), then checks them and
// marks the entry as installed, unless the entry says an update disabled it.
// src: PC_PDB_2019 0x140b510f0
bool CreationClub::InstallCreation_NoUpdate(Scaleform::GFx::Value& arModEntry)
{
    bool result = true;
    BSFixedString strmanifestName;
    CreationClubPluginUtility::GetManifestFilepath(arModEntry, strmanifestName);
    BSSystemFileStorage manifestFile(strmanifestName.QString(), 0, 0);
    if (manifestFile.IsGood()) {
        BSScrapArray<BSFixedString> pluginFiles;
        CreationClubPluginUtility::GetPluginFilesFromManifest(manifestFile, pluginFiles);
        for (BSScrapArray<BSFixedString>::iterator it = pluginFiles.begin(); result && it != pluginFiles.end(); ++it) {
            if (!BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetListFile(it->QString())) {
                FixedStringBuffer260 strPath;
                FormatFixedString260(&strPath, "%sdata/", BSGameDataSystemUtility::QInstance().rootPath);
                TESFile* file = new TESFile(strPath.GetString(), *it, 0x4000, NiFile::READ_ONLY, 0);
                if (file->file) {
                    file->AddToDataHandler();
                }
            }
        }
        Scaleform::GFx::Value wasDisabledVal;
        if (arModEntry.GetMember("update_wasDisabled", &wasDisabledVal) && wasDisabledVal.IsBool() && wasDisabledVal.GetBool()) {
            result = false;
        }
        for (BSScrapArray<BSFixedString>::iterator it = pluginFiles.begin(); result && it != pluginFiles.end(); ++it) {
            TESFile* file = BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetListFile(it->QString());
            if (file) {
                file->SetChecked(true);
            }
        }
        if (result) {
            Scaleform::GFx::Value undefVal;
            arModEntry.SetMember("uninstallQueued", undefVal);
            arModEntry.SetMember("installQueued", Scaleform::GFx::Value(true));
        }
    }
    return result;
}
}   // namespace ns_CreationClub_InstallCreation_NoUpdate
#pragma pop_macro("SF_INLINE")

// @f4 0x140b5a580  game/interface/menus/CreationClubMenu.cpp:612
namespace ns_CreationClub_CategorySearchRequest_ctor {
// src: PC_PDB_2019 0x140b5a580
// Game/Interface/Menus/CreationClubMenu.cpp

// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase (not declared in BSTArray.h yet; see there)
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* pAllocator);
void BSTArrayBase_ctor(BSTArrayBase* pBase);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // The real constructor runs both base constructors; they are called by placeholder (see BSTArray.h).
    // __assume stands in for base-subobject construction, which never null-checks this.
    BSTArray()
    {
        __assume(this != 0);
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }
};

namespace BSPlatform
{
    struct BSCreation;
}

namespace CreationClub
{
    enum ASYNC_REQUEST_TYPE
    {
    };

    // Layout from its subclasses' constructors; member names are placeholders (the real ones are not known).
    struct AsyncModRequest
    {
        AsyncModRequest(ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char* aAffectedContent)
            : uiID(aID), eType(aType), uiStatus(0x145), pAffectedContent(aAffectedContent)
        {
        }
        virtual ~AsyncModRequest();

        unsigned __int64 uiID;
        ASYNC_REQUEST_TYPE eType;
        unsigned int uiStatus;
        const char* pAffectedContent;
    };

    struct CreationListRequest : public AsyncModRequest
    {
        CreationListRequest(ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char* aAffectedContent);
        virtual ~CreationListRequest();

        BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator> _ReturnedContentList;
    };

    struct CategorySearchRequest : public CreationListRequest
    {
        CategorySearchRequest(ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char* aAffectedContent);
        virtual ~CategorySearchRequest();

        unsigned int _QueriedCategory;
    };

    inline CreationListRequest::CreationListRequest(ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char* aAffectedContent)
        : AsyncModRequest(aType, aID, aAffectedContent)
    {
    }

    CategorySearchRequest::CategorySearchRequest(ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char* aAffectedContent)
        : CreationListRequest(aType, aID, aAffectedContent), _QueriedCategory(0)
    {
    }
}
}   // namespace ns_CreationClub_CategorySearchRequest_ctor

// @f4 0x140b5a600  game/interface/menus/CreationClubMenu.cpp:594
namespace ns_CreationClub_CreationListRequest_ctor {
// src: PC_PDB_2019 0x140b5a600
// Game/Interface/Menus/CreationClubMenu.cpp

// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase (not declared in BSTArray.h yet; see there)
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* pAllocator);
void BSTArrayBase_ctor(BSTArrayBase* pBase);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // The real constructor runs both base constructors; they are called by placeholder (see BSTArray.h).
    // __assume stands in for base-subobject construction, which never null-checks this.
    BSTArray()
    {
        __assume(this != 0);
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }
};

namespace BSPlatform
{
    struct BSCreation;
}

namespace CreationClub
{
    enum ASYNC_REQUEST_TYPE
    {
    };

    // Layout from its subclasses' constructors; member names are placeholders (the real ones are not known).
    struct AsyncModRequest
    {
        AsyncModRequest(ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char* aAffectedContent)
            : uiID(aID), eType(aType), uiStatus(0x145), pAffectedContent(aAffectedContent)
        {
        }
        virtual ~AsyncModRequest();

        unsigned __int64 uiID;
        ASYNC_REQUEST_TYPE eType;
        unsigned int uiStatus;
        const char* pAffectedContent;
    };

    struct CreationListRequest : public AsyncModRequest
    {
        CreationListRequest(ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char* aAffectedContent);
        virtual ~CreationListRequest();

        BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator> _ReturnedContentList;
    };

    struct CategorySearchRequest : public CreationListRequest
    {
        CategorySearchRequest(ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char* aAffectedContent);
        virtual ~CategorySearchRequest();

        unsigned int _QueriedCategory;
    };

    CreationListRequest::CreationListRequest(ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char* aAffectedContent)
        : AsyncModRequest(aType, aID, aAffectedContent)
    {
    }
}
}   // namespace ns_CreationClub_CreationListRequest_ctor
