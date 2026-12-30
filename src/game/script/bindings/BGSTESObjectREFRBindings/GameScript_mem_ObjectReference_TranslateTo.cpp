#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"

#include "BSExtraData.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include "shared/HandleManager.h"
#include "types/ExtraRefrPath.h"
#include "types/BaseExtraList.h"

// src: PC_PDB_2019 0x140411410
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;


ObjectRefHandle* TESObjectREFR_GetHandle(TESObjectREFR*, ObjectRefHandle*);
void BSReadWriteLock_LockForRead(BSReadWriteLock*);
void BSReadWriteLock_UnlockRead(BSReadWriteLock*);
void BSFixedString_ctor(BSFixedString*) throw(); // Q14: This constructor cannot throw.
void BSFixedString_dtor(BSFixedString*) throw(); // Q14: Interned string cleanup cannot throw.
ExtraRefrPath* ExtraRefrPath_ctor(void*);
void ExtraRefrPath_SetupTranslation(ExtraRefrPath*, const NiPoint3&, const NiPoint3&, const NiPoint3&,
                   const NiPoint3&, float, float);


// src: PC_PDB_2019 0x140042fa0
class ExtraDataList
{
public:
    uint32_t refCount;
    BaseExtraList extraData;
    BSReadWriteLock lock;

    BSExtraData* AddExtra(BSExtraData* extra);
};

// src: reasoned name for the scope of a read lock.
class ExtraListReadLock
{
public:
    explicit ExtraListReadLock(BSReadWriteLock* lock) : lock_(lock)
    {
        BSReadWriteLock_LockForRead(lock_);
    }

    void Unlock()
    {
        if (lock_)
            BSReadWriteLock_UnlockRead(lock_);
    }

private:
    BSReadWriteLock* lock_;
};

// src: PC_PDB_2019 0x14000ab60
template<class T>
class NiPointer
{
public:
    NiPointer(T* object = nullptr) : object_(object)
    {
        if (object_)
            object_->IncRefCount();
    }

    void Release()
    {
        if (object_)
            object_->DecRefCount();
    }

private:
    T* object_;
};


template<class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(ObjectRefHandle& handle, NiPointer<T>& object);
};

// src: PC_PDB_2019 0x1403e14d0
class TESObjectCELL
{
public:
    static void QueueMovingRefOperation(TESObjectREFR* object, bool add);
};

namespace TESObjectREFRTranslationEvent
{
enum REFR_TRANSLATION_EVENT_TYPE
{
    kFailed = 0
};
}

namespace TESObjectREFR_Events
{
void SendTranslationEvent(const NiPointer<TESObjectREFR>& object,
                          TESObjectREFRTranslationEvent::REFR_TRANSLATION_EVENT_TYPE event);
}

namespace BSScript
{
// src: PC_PDB_2019 0x14270a120
class ICachedErrorMessage
{
public:
    ICachedErrorMessage() throw(); // Q14: The base constructor cannot throw.
    virtual ~ICachedErrorMessage() throw(); // Q14: The base destructor cannot throw.
};

namespace Internal
{
// src: reasoned name for a scoped interned message string.
class ErrorMessageString : public BSFixedString
{
public:
    ErrorMessageString() { BSFixedString_ctor(this); }
    ~ErrorMessageString() { BSFixedString_dtor(this); }
};

// src: PC_PDB_2019 0x142d8dce0
template<class Message>
class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    explicit CachedErrorMessageImpl(Message message) : message_(message) {}

private:
    Message message_;
    ErrorMessageString cachedMessage_;
};
}

// src: PC_PDB_2019 IVirtualMachine::PostErrorToLogger
class IVirtualMachine
{
public:
    void PostErrorToLogger(const ICachedErrorMessage& message, unsigned int stackID,
                           unsigned int severity) const throw()
    {
        typedef void (*PostErrorMethod)(const IVirtualMachine*, const ICachedErrorMessage&,
                                        unsigned int, unsigned int);
        const size_t postErrorSlot = 60; // src: reasoned from virtual dispatch.
        (*reinterpret_cast<const PostErrorMethod* const*>(this))[postErrorSlot](
            this, message, stackID, severity);
    }
};

// src: PC_PDB_2019 0x140405e50
inline NiRefObject* GetLoaded3D(const TESObjectREFR* object)
{
    typedef NiRefObject* (*Get3DMethod)(const TESObjectREFR*);
    const size_t get3DSlot = 140; // src: reasoned from virtual dispatch.
    return (*reinterpret_cast<const Get3DMethod* const*>(object))[get3DSlot](object);
}
}

extern const char str_Failed_to_setup_moving_reference_because[];
extern const float DEG_TO_RAD_BGSTESObjectREFRBindings;

namespace GameScript
{
namespace
{
// src: PC_PDB_2019 0x1414107a0
void mem_ObjectReference_TranslateTo(BSScript::IVirtualMachine* apVM, unsigned int auiStackID,
                                    TESObjectREFR* apSelf, float arg1, float arg2, float arg3,
                                    float arg4, float arg5, float arg6, float arg7,
                                    float arg8)
{
    TESObjectCELL* parentCell = apSelf->pParentCell;
    NiRefObject* loaded3D = BSScript::GetLoaded3D(apSelf);
    if (loaded3D)
        loaded3D->IncRefCount();
    ObjectRefHandle hself;
    TESObjectREFR_GetHandle(apSelf, &hself);
    NiPointer<TESObjectREFR> spself;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hself, spself);

    if (parentCell && loaded3D)
    {
        ExtraRefrPath* path;
        {
            ExtraDataList* extraList = apSelf->spExtraList.pPtr;
            ExtraListReadLock lock(&extraList->lock);
            const unsigned char refrPathType = 0xa1; // src: reasoned from the extra data lookup.
            path = reinterpret_cast<ExtraRefrPath*>(extraList->extraData.GetExtraData(refrPathType));
            lock.Unlock();
        }
        if (!path)
        {
            const size_t extraRefrPathSize = 0x70; // src: reasoned from the path allocation.
            void* storage = MemoryManager::Instance().Allocate(extraRefrPathSize, 0, false);
            path = storage ? ExtraRefrPath_ctor(storage) : nullptr;
            apSelf->spExtraList.pPtr->AddExtra(path);
            const int refrPathChange = INT32_MIN; // src: reasoned from the change flag.
            apSelf->AddChange(refrPathChange);
        }

        const float degreesToRadians = DEG_TO_RAD_BGSTESObjectREFRBindings;
        ExtraRefrPath_SetupTranslation(path, apSelf->data.Location, apSelf->data.Angle, NiPoint3(arg1, arg2, arg3),
                      NiPoint3(degreesToRadians * arg4, degreesToRadians * arg5,
                               degreesToRadians * arg6),
                      arg7, degreesToRadians * arg8);
        TESObjectCELL::QueueMovingRefOperation(apSelf, true);
    }
    else
    {
        {
            BSScript::Internal::CachedErrorMessageImpl<const char*> message(str_Failed_to_setup_moving_reference_because);
            apVM->PostErrorToLogger(message, auiStackID, 2);
        }
        TESObjectREFR_Events::SendTranslationEvent(spself, TESObjectREFRTranslationEvent::kFailed);
    }
    // Q14: Release the handle reference before the loaded scene object.
    spself.Release();
    if (loaded3D)
        loaded3D->DecRefCount();
}
}
}
