#include "f4_common.h"
#include "MemoryManager.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"

#include <functional>
#include "shared/DynamicMemoryManagementPol.h"

// src: PC_PDB_2019 0x1400030d0
inline void* operator new(size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

// src: PC_PDB_2019
namespace Scaleform {
namespace GFx {
class Value {
public:
    enum ValueType : uint32_t {
        VT_DisplayObject = 10,
        VTF_Managed = 1 << 6,
        VTF_TypeMask = 0x8F
    };

    class ObjectInterface {
    public:
        void ObjectAddRef(Value* value, void* object);
        void ObjectRelease(Value* value, void* object);
        bool Invoke(void* object, Value* result, const char* name, const Value* args,
                    uint64_t numArgs, bool displayObject);
    };

    union ValueUnion {
        void* pObject;
        const char* pString;
        const char** pStringManaged;
    };

    // Q14: Placement construction follows the native callback lifetime.
    __declspec(nothrow) Value(const Value& other)
        : pObjectInterface(nullptr), Type(other.Type), mValue(other.mValue), DataAux(other.DataAux)
    {
        if (other.IsManaged()) {
            pObjectInterface = other.pObjectInterface;
            pObjectInterface->ObjectAddRef(this, mValue.pObject);
        }
    }

    ~Value()
    {
        if (IsManaged())
            pObjectInterface->ObjectRelease(this, mValue.pObject);
    }

    const char* GetString() const
    {
        return IsManaged() ? *mValue.pStringManaged : mValue.pString;
    }

    bool Invoke(const char* name, Value* result = nullptr, const Value* args = nullptr,
                uint64_t numArgs = 0) const
    {
        return pObjectInterface->Invoke(mValue.pObject, result, name, args, numArgs,
                                        (Type & VTF_TypeMask) == VT_DisplayObject);
    }

private:
    bool IsManaged() const
    {
        return ((Type >> 6) & 1) != 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}
}

// src: PC_PDB_2019 for the string and its memory policy

template <class CharT, int MaxSize, class MemoryPolicy>
class BSStringT {
public:
    bool Set(const CharT* text, uint64_t length = 0);

    // Q14: Explicit member cleanup keeps the string release in the account caller.
    __declspec(nothrow) ~BSStringT()
    {
        CharT* data = pData;
        if (data) {
            MemoryManager::Instance().Deallocate(data, false);
            pData = nullptr;
        }
    }

private:
    CharT* pData;
    uint16_t length;
    uint16_t capacity;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// src: PC_PDB_2019 for the array type and bases
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // Q14: Explicit member cleanup keeps the array release in the account caller.
    __declspec(nothrow) ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }

    const T& operator[](uint32_t index) const
    {
        return static_cast<const T*>(this->data)[index];
    }
};

// src: PC_PDB_2019 for the platform types and methods
namespace BSPlatform {

// src: RTTI for the quick-account callback's heap object
struct QuickAccountCallbackVTable;
}

extern const BSPlatform::QuickAccountCallbackVTable std_Func_impl_vftable_lambda_6d435926;

namespace BSPlatform {
enum BNetResult : int {
    BNetSuccess = 0
};

// src: reasoned layout from the account constructor, cleanup and accepted document ID
class BSBNetAccountInfo {
public:
    // Q14: The caller constructs the account in aligned storage.
    __declspec(nothrow) BSBNetAccountInfo();
    ~BSBNetAccountInfo() {}
    void AcceptLegalDocument(int documentId);

    BSString emailAddress;
    BSString password;
    bool newsChecked;
    bool coppaChecked;
    BSTArray<int> acceptedLegalDocuments;
};

// src: reasoned layout from the legal document stride and ID
class BSLegalDocument {
public:
    int documentId;
    int documentType;
    BSString name;
    BSString version;
    BSString url;
    uint64_t timestamp;
};

class BSBethesdaPlatform {
public:
    BNetResult Logout();
};

typedef std::function<void(BNetResult, uint64_t)> QuickAccountFunction;

// src: RTTI for the heap-stored callback and its allocator
struct QuickAccountClosure {
    // Q14: In-place construction of the callback uses the native dispatch table.
    __declspec(nothrow) explicit QuickAccountClosure(const Scaleform::GFx::Value& email)
        : dispatch(&std_Func_impl_vftable_lambda_6d435926), emailAddress(email)
    {}

    const QuickAccountCallbackVTable* dispatch;
    Scaleform::GFx::Value emailAddress;
    std::allocator<QuickAccountFunction> allocator;
};

// src: reasoned layout for the platform's by-value callback argument
struct QuickAccountArgument {
    std::aligned_storage<24, 8>::type inlineStorage;
    QuickAccountClosure* closure;
};
}

// src: PC_PDB_2019 for the async call and its by-value callback parameter
uint64_t BSPlatform_BSBethesdaPlatform_CreateQuickAccountAsync(BSPlatform::BSBethesdaPlatform* platform,
                       const BSPlatform::BSBNetAccountInfo& accountInfo,
                       BSPlatform::QuickAccountArgument& completion);

extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;
extern BSTArray<BSPlatform::BSLegalDocument> LoginFunctions_LegalDocsA;
extern Scaleform::GFx::Value LoginFunctions_ManagerObj;

namespace LoginFunctions {
void ShowSpinnerText(const char* text);
// src: PC_PDB_2019 0x1412a3c00
void CreateQuickAccount(Scaleform::GFx::Value& astrEmailAddress, bool aCoppaChecked,
                        bool aNewsChecked)
{
    BSTSingletonSDMBase_pinstanceS_BSPlatform->Logout();
    ShowSpinnerText("$Creating quick account...");

    std::aligned_storage<sizeof(BSPlatform::BSBNetAccountInfo),
                         __alignof(BSPlatform::BSBNetAccountInfo)>::type accountStorage;
    new (&accountStorage) BSPlatform::BSBNetAccountInfo;
    BSPlatform::BSBNetAccountInfo& quickAcctInfo =
        reinterpret_cast<BSPlatform::BSBNetAccountInfo&>(accountStorage);
    quickAcctInfo.emailAddress.Set(astrEmailAddress.GetString());
    quickAcctInfo.coppaChecked = aCoppaChecked;
    quickAcctInfo.newsChecked = aNewsChecked;

    for (uint32_t index = 0; index < LoginFunctions_LegalDocsA.size; ++index)
        quickAcctInfo.AcceptLegalDocument(LoginFunctions_LegalDocsA[index].documentId);

    uint64_t requestId;
    {
        std::aligned_storage<sizeof(Scaleform::GFx::Value),
                             __alignof(Scaleform::GFx::Value)>::type emailStorage;
        new (&emailStorage) Scaleform::GFx::Value(astrEmailAddress);
        Scaleform::GFx::Value& callbackEmail =
            reinterpret_cast<Scaleform::GFx::Value&>(emailStorage);
        std::allocator<BSPlatform::QuickAccountClosure> allocator;
        BSPlatform::QuickAccountClosure* closure = allocator.allocate(1);
        new (closure) BSPlatform::QuickAccountClosure(callbackEmail);

        // The native call takes ownership of the heap-stored callback.
        BSPlatform::QuickAccountArgument completion;
        completion.closure = closure;
        requestId = BSPlatform_BSBethesdaPlatform_CreateQuickAccountAsync(BSTSingletonSDMBase_pinstanceS_BSPlatform, quickAcctInfo, completion);
        callbackEmail.~Value();
    }

    if (requestId == UINT64_MAX)
        LoginFunctions_ManagerObj.Invoke("OnLoginSuccess");

    quickAcctInfo.acceptedLegalDocuments.~BSTArray();
    quickAcctInfo.password.~BSString();
    quickAcctInfo.emailAddress.~BSString();
}
}
