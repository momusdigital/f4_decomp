// src/f4staging/f4blk_141330000_8_o2_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>

// @f4 0x141338b00
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141338b00 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0
    };
}

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual BSStorageDefs::ErrorCode Read(uint64_t auiSize, void* apBuffer) const;    // 0x04

    // reads one value; the value is left alone when the read fails
    template <class T>
    BSStorageDefs::ErrorCode ReadValue(T& arValue) const
    {
        T kValue;
        BSStorageDefs::ErrorCode eResult = Read(sizeof(T), &kValue);
        if (eResult == BSStorageDefs::kSuccess)
            arValue = kValue;
        return eResult;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Add(const T& arItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), QAllocSize(), sizeof(T));
        if (uiIndex != (uint32_t)-1)
        {
            T* pItem = (T*)QBuffer() + uiIndex;
            if (pItem)
                new (pItem) T(arItem);
        }
    }
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arRhs) : pObject(arRhs.pObject)
    {
        if (arRhs.pObject)
            arRhs.pObject->IncRef();
    }
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p && p->DecRef() == 0)
            delete p;
    }

    bool operator==(const BSTSmartPointer& arRhs) const { return pObject == arRhs.pObject; }

    T* pObject;
};

namespace BSScript
{
    class Object
    {
    public:
        ~Object();

        void IncRef();
        uint32_t DecRef();

        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    };

    // an error message built only when it is shown
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
    };

    namespace ErrorLogger
    {
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };
    }

    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual void Unk09();
        virtual void Unk0A();
        virtual void Unk0B();
        virtual void Unk0C();
        virtual void Unk0D();
        virtual void Unk0E();
        virtual void Unk0F();
        virtual void Unk10();
        virtual void Unk11();
        virtual void Unk12();
        virtual void Unk13();
        virtual void Unk14();
        virtual void Unk15();
        virtual void Unk16();
        virtual void Unk17();
        virtual void Unk18();
        virtual void Unk19();
        virtual void Unk1A();
        virtual void Unk1B();
        virtual void Unk1C();
        virtual void Unk1D();
        virtual void Unk1E();
        virtual void Unk1F();
        virtual void Unk20();
        virtual void Unk21();
        virtual void Unk22();
        virtual void Unk23();
        virtual void Unk24();
        virtual void Unk25();
        virtual void Unk26();
        virtual void Unk27();
        virtual void Unk28();
        virtual void Unk29();
        virtual void Unk2A();
        virtual void Unk2B();
        virtual void Unk2C();
        virtual void Unk2D();
        virtual void Unk2E();
        virtual void Unk2F();
        virtual void Unk30();
        virtual void Unk31();
        virtual void Unk32();
        virtual void Unk33();
        virtual void Unk34();
        virtual void Unk35();
        virtual void Unk36();
        virtual void Unk37();
        virtual void Unk38();
        virtual void Unk39();
        virtual void Unk3A();
        virtual void Unk3B();
        virtual void Unk3C();
        virtual void PostError(const ICachedErrorMessage& arMessage, ErrorLogger::Severity aeSeverity) const;    // 0x3d
    };

    class IVMSaveLoadInterface
    {
    public:
        virtual ~IVMSaveLoadInterface();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual void Unk09();
        virtual void Unk0A();
        virtual bool GetObjectFromHandle(uint64_t aHandle, BSTSmartPointer<Object>& arspObject) const;    // 0x0b
    };
}

namespace GameScript
{
    namespace LoadGameHelper
    {
        // src: PC_PDB_2019 0x141338b00
        bool LoadListeners(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSStorage& aStorage, BSTArray<BSTSmartPointer<BSScript::Object>, BSTArrayHeapAllocator>& arListenerArray, bool& arDataValid) throw()
        {
            uint32_t uiCount = 0;
            bool bResult = aStorage.ReadValue(uiCount) == BSStorageDefs::kSuccess;
            for (uint32_t i = 0; i < uiCount && bResult; ++i)
            {
                uint64_t hObject;
                if (aStorage.Read(sizeof(hObject), &hObject) == BSStorageDefs::kSuccess)
                {
                    bResult = true;
                    BSTSmartPointer<BSScript::Object> spObject;
                    if (aSaveLoadInterface.GetObjectFromHandle(hObject, spObject))
                        arListenerArray.Add(spObject);
                    else
                        arDataValid = false;
                }
                else
                    bResult = false;
            }
            return bResult;
        }
    }
}
}   // namespace f4m_141338b00
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
