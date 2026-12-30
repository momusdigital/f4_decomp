// Functions of game/misc/ActorUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Actor.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "shared/HandleManager.h"
#include "shared/HandleRefObject.h"

// @f4 0x140ca6be0  game/misc/ActorUtils.cpp:814
namespace ns_ActorUtils_GetSynchronizedAnimationPartner {
template <uint32_t A, uint32_t B>
class BSUntypedPointerHandle { public: uint32_t m_uiHandleValue; };


template <class T, class U>
class BSPointerHandle { public: BSPointerHandle() {} BSPointerHandle(const BSPointerHandle& o) : m_Handle(o.m_Handle) {} U m_Handle; };

class TESObjectREFR;


class TESObjectREFR
{
public:
    char pad000[0x1a];
    uint8_t formType;                       // 0x1a
    char pad01b[5];
    HandleRefObject handleRef;              // 0x20
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

class Actor : public TESObjectREFR {};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& out);
};

void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

template <class T>
class BSScrapArray : public BSScrapArrayAllocator
{
public:
    BSScrapArray() { heap = 0; data = 0; capacity = 0; BSTArrayBase_ctor(&base); }
    ~BSScrapArray()
    {
        if (data)
        {
            Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
    T& operator[](uint32_t i) { return ((T*)data)[i]; }

    BSTArrayBase base;
};

class BGSSynchronizedAnimationManager
{
public:
    bool FindSceneCharacters(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > h,
        BSScrapArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >& out) const;
};

extern BGSSynchronizedAnimationManager* BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;     // pinstanceS

namespace ActorUtils { Actor* GetSynchronizedAnimationPartner(Actor& arActor); }

// src: PC_PDB_2019 0x140ca6be0
Actor* ActorUtils::GetSynchronizedAnimationPartner(Actor& arActor)
{
    typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Handle;
    Actor* result = 0;
    Handle hactor = arActor.GetHandle();
    BSScrapArray<Handle> sceneCharacterArray;
    if (BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager->FindSceneCharacters(hactor, sceneCharacterArray))
    {
        for (uint32_t i = 0; i < sceneCharacterArray.base.size && !result; ++i)
        {
            if (sceneCharacterArray[i].m_Handle.m_uiHandleValue != hactor.m_Handle.m_uiHandleValue)
            {
                NiPointer<TESObjectREFR> spref;
                spref.m_pObject = 0;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(sceneCharacterArray[i], spref);
                result = 0;
                if (spref.m_pObject)
                {
                    if (spref.m_pObject->formType == 0x41)
                        result = (Actor*)spref.m_pObject;
                    HandleRefObject* ref = &spref.m_pObject->handleRef;
                    if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
                        ref->DeleteThis();
                }
            }
        }
    }
    return result;
}
}   // namespace ns_ActorUtils_GetSynchronizedAnimationPartner
