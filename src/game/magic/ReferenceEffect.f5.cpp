// Functions of game/magic/ReferenceEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "types/BSTempEffect.h"

// @f4 0x140c7bf20  game/magic/ReferenceEffect.cpp:96


class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;
class TESForm : public BaseFormComponent
{
public:
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
    bool IsDisabled() const { return (iFormFlags >> 11) & 1; }
    // Placeholders for virtual slots this function does not use (keep the slot offsets).
    virtual void Unused008();
    virtual void Unused010();
    virtual void Unused018();
    virtual void Unused020();
    virtual void Unused028();
    virtual void Unused030();
    virtual void Unused038();
    virtual void Unused040();
    virtual void Unused048();
    virtual void Unused050();
    virtual void Unused058();
    virtual void Unused060();
    virtual void Unused068();
    virtual void Unused070();
    virtual void Unused078();
    virtual void Unused080();
    virtual void Unused088();
    virtual void Unused090();
    virtual void Unused098();
    virtual void Unused0A0();
    virtual void Unused0A8();
    virtual void Unused0B0();
    virtual void Unused0B8();
    virtual void Unused0C0();
    virtual void Unused0C8();
    virtual void Unused0D0();
    virtual void Unused0D8();
    virtual void Unused0E0();
    virtual void Unused0E8();
    virtual void Unused0F0();
    virtual void Unused0F8();
    virtual void Unused100();
    virtual void Unused108();
    virtual void Unused110();
    virtual void Unused118();
    virtual void Unused120();
    virtual void Unused128();
    virtual void Unused130();
    virtual void Unused138();
    virtual void Unused140();
    virtual void Unused148();
    virtual void Unused150();
    virtual void Unused158();
    virtual void Unused160();
    virtual void Unused168();
    virtual void Unused170();
    virtual void Unused178();
    virtual void Unused180();
    virtual void Unused188();
    virtual void Unused190();
    virtual void Unused198();
    virtual void Unused1A0();
    virtual void Unused1A8();
    virtual void Unused1B0();
    virtual void Unused1B8();
    virtual void Unused1C0();
    virtual void Unused1C8();
    virtual void Unused1D0();
    virtual void Unused1D8();
    virtual void Unused1E0();
    virtual void Unused1E8();
    virtual void Unused1F0();
    virtual void Unused1F8();
    virtual void Unused200();
    virtual void Unused208();
    virtual void Unused210();
    virtual void Unused218();
    virtual void Unused220();
    virtual void Unused228();
    virtual void Unused230();
    virtual void Unused238();
    virtual void Unused240();
    virtual void Unused248();
    virtual void Unused250();
    virtual void Unused258();
    virtual void Unused260();
    virtual void Unused268();
    virtual void Unused270();
    virtual void Unused278();
    virtual void Unused280();
    virtual void Unused288();
    virtual void Unused290();
    virtual void Unused298();
    virtual void Unused2A0();
    virtual void Unused2A8();
    virtual void Unused2B0();
    virtual void Unused2B8();
    virtual void Unused2C0();
    virtual void Unused2C8();
    virtual void Unused2D0();
    virtual void Unused2D8();
    virtual void Unused2E0();
    virtual void Unused2E8();
    virtual void Unused2F0();
    virtual void Unused2F8();
    virtual void Unused300();
    virtual void Unused308();
    virtual void Unused310();
    virtual void Unused318();
    virtual void Unused320();
    virtual void Unused328();
    virtual void Unused330();
    virtual void Unused338();
    virtual void Unused340();
    virtual void Unused348();
    virtual void Unused350();
    virtual void Unused358();
    virtual void Unused360();
    virtual void Unused368();
    virtual void Unused370();
    virtual void Unused378();
    virtual void Unused380();
    virtual void Unused388();
    virtual void Unused390();
    virtual void Unused398();
    virtual void Unused3A0();
    virtual void Unused3A8();
    virtual void Unused3B0();
    virtual void Unused3B8();
    virtual void Unused3C0();
    virtual void Unused3C8();
    virtual void Unused3D0();
    virtual void Unused3D8();
    virtual void Unused3E0();
    virtual void Unused3E8();
    virtual void Unused3F0();
    virtual void Unused3F8();
    virtual void Unused400();
    virtual void Unused408();
    virtual void Unused410();
    virtual void Unused418();
    virtual void Unused420();
    virtual void Unused428();
    virtual void Unused430();
    virtual void Unused438();
    virtual void Unused440();
    virtual void Unused448();
    virtual void Unused450();
    virtual void Unused458();
    virtual NiAVObject* Get3D() const;

    TESFileArray* SourceFiles;                // +08 TESFileContainer in the pdb
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    unsigned int iHandle;  // guess
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it (0x14000ab60).
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (arspObject->m_uiRefCount >> 11) != uiIndex)
            {
                ahHandle.iHandle = 0;
                arspObject = 0;
            }
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

class ReferenceEffectController
{
public:
    virtual void Unused000();
    virtual void Unused008();
    virtual void Unused010();
    virtual void Unused018();
    virtual void Unused020();
    virtual void Unused028();
    virtual void Unused030();
    virtual void Unused038();
    virtual void Unused040();
    virtual void Unused048();
    virtual void Unused050();
    virtual void Unused058();
    virtual void Unused060();
    virtual void Unused068();
    virtual void Unused070();
    virtual NiAVObject* GetTarget3D();   // reasoned name: returns the target reference's 3D
    virtual void Unused080();
    virtual void Unused088();
    virtual void Unused090();
    virtual void Unused098();
    virtual void Unused0A0();
    virtual void Unused0A8();
    virtual void Unused0B0();
    virtual void Unused0B8();
    virtual void Unused0C0();
    virtual void Unused0C8();
    virtual void Unused0D0();
    virtual void Unused0D8();
    virtual void Unused0E0();
    virtual void Unused0E8();
    virtual void Unused0F0();
    virtual void Unused0F8();
    virtual bool GetAllowNo3D() const;
};


class ReferenceEffect : public BSTempEffect
{
public:
    virtual bool Update(float afTimeDelta);

    ReferenceEffectController* pController;      // +0x30
    BSPointerHandle<TESObjectREFR> hTarget;      // +0x38
    BSPointerHandle<TESObjectREFR> hAimAtTarget; // +0x3C
    bool bFinished;                              // +0x40
    bool bOwnController;                         // +0x41
};

// src: PC_PDB_2019 0x140c7bf20
bool ReferenceEffect::Update(float afTimeDelta)
{
    fAge += afTimeDelta;

    bool bResult;
    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
    if (sptarget && !sptarget->IsDisabled() && !sptarget->IsDeleted() &&
        (sptarget->Get3D() || (pController && (pController->GetTarget3D() || pController->GetAllowNo3D()))))
    {
        bResult = true;
        bFinished = bFinished || (fLifetime >= 0.0f && fLifetime < fAge);
    }
    else
    {
        bResult = false;
    }
    return bResult;
}
