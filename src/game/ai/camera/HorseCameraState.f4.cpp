// Functions of game/ai/camera/HorseCameraState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "Setting.h"
#include "shared/BGSSaveLoadBuffer.h"
#include "BSPointerHandle.h"
#include "types/BGSLoadFormBuffer.h"

// @f4 0x1412478b0  game/ai/camera/HorseCameraState.cpp:204
namespace ns_HorseCameraState_SaveGame {
// src: PC_PDB_2019 0x1412478b0 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, slots, bases, layouts, the save helpers' layering)

class TESObjectREFR;
class Actor;

// src: PDB 1.10.155 (IncRefCount, DecRefCount, QHandleEntryIndex): the low ten bits of the count word are the
// references, which the game's own copy of DecRefCount (0x14000aa20) tests, the bits from 11 up the object's handle entry
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155 (member, the constructor, the destructor, operator= and its parameter, the conversion and
// operator->)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    // takes a reference to the new object before it lets go of the old one
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (member, IsBitwiseNull, SetBitwiseNull, QIndex, QAge): the index in the low bits, the age above it
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    void SetBitwiseNull() { iBits = 0; }
    unsigned int QIndex() const { return iBits & ((1 << IndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << AgeBits) - 1) << IndexBits); }

    unsigned int iBits;
};


// src: PDB 1.10.155 (Entry with its members, IsValid, IsInUse, QAge)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        // in use (bit 26) and of the handle's age
        bool IsValid(unsigned int auiAge) const { return IsInUse() && QAge() == auiAge; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3E00000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5>>::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager;

// src: PDB 1.10.155 (GetSmartPointer and its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // the object a handle names, counted; a handle whose entry is free, of another age or of another object is
    // cleared
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            unsigned int uiIndex = aHandle.QIndex();
            unsigned int uiAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
            if (!rEntry.IsValid(uiAge) || spSmartPointerOut->QHandleEntryIndex() != uiIndex)
            {
                aHandle.SetBitwiseNull();
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter): the object the handle names, or none
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PDB 1.10.155 (base)
class Actor : public TESObjectREFR
{
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, SaveFormID, the SaveFormID template
// for a handle with its local spForm, the SaveData overloads used here and SaveSimpleData, with their parameters);
// SaveData writes a value of its own size directly and hands any other size to SaveDataEndian, and SaveSimpleData grows
// the buffer when needed; the handle overload resolves the handle and saves the form it names, as the game's own copies
// of them do (SaveData for bool 0x140006c00, float 0x1400088c0; SaveSimpleData<bool> 0x140002410, SaveSimpleData<float>
// 0x1400086d0; SaveFormID<Actor, BSUntypedPointerHandle<21,5> > 0x14001e1d0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const bool* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(bool))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(bool), aiUnusuedMetaDataArg);
    }
    void SaveData(const float* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(float))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(float), aiUnusuedMetaDataArg);
    }
    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

    template <class T, class Untyped>
    void SaveFormID(BSPointerHandle<T, Untyped> ahHandle, unsigned int aiUnusuedMetaDataArg)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> > spForm(ahHandle);
        SaveFormID(spForm, aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};


// src: PDB 1.10.155 (the virtual destructor, SaveGame, LoadGame and Revert in slots 14 to 16; the size, 0x28)
class TESCameraState
{
public:
    virtual ~TESCameraState();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void Begin();
    virtual void End();
    virtual void Update();
    virtual void GetRotation();
    virtual void GetTranslation();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer* apLoadGameBuffer);

private:
    uint8_t unknown008[0x20];
};

// src: PDB 1.10.155 (base, SaveGame; the size, 0x138)
class ThirdPersonState : public TESCameraState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

private:
    uint8_t unknown028[0x110];
};

// src: PDB 1.10.155 (base, members, SaveGame; the size, 0x148)
class HorseCameraState : public ThirdPersonState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hMount;
    float fLastHorseHeading;
    bool bAtMaxHorseAngle;
};

// Saves the third-person camera, then whether the camera is at the mount's widest angle, the mount the handle names
// (none when the handle is stale) and the mount's last heading. The metadata argument is unused by these writes and the
// game's code shows no value for it: written 0.
void HorseCameraState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    ThirdPersonState::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&bAtMaxHorseAngle, sizeof(bAtMaxHorseAngle), 0);
    apSaveGameBuffer->SaveFormID(hMount, 0);
    apSaveGameBuffer->SaveData(&fLastHorseHeading, sizeof(fLastHorseHeading), 0);
}
}   // namespace ns_HorseCameraState_SaveGame

// @f4 0x142bef080
// src: PC_PDB_2019 0x142ac3f90: fHorseMaxUpwardPitch. One definition, two functions: its dynamic initializer 0x142ac3f90 and its atexit
// destructor 0x142bef080.
SettingT<GameSettingCollection> fHorseMaxUpwardPitch("fHorseMaxUpwardPitch", 25.0f);

// @f4 0x142bef0c0
// src: PC_PDB_2019 0x142ac4020: fOverShoulderHorseAddY_G. One definition, two functions: its dynamic initializer 0x142ac4020 and its atexit
// destructor 0x142bef0c0.
SettingT<INISettingCollection> fOverShoulderHorseAddY_G("fOverShoulderHorseAddY:Camera", -300.0f);

// @f4 0x142bef100
// src: PC_PDB_2019 0x142ac4090: fOverShoulderHorsePosX_G. One definition, two functions: its dynamic initializer 0x142ac4090 and its atexit
// destructor 0x142bef100.
SettingT<INISettingCollection> fOverShoulderHorsePosX_G("fOverShoulderHorsePosX:Camera", 0.0f);

// @f4 0x142bef180
// src: PC_PDB_2019 0x142ac4170: fOverShoulderRangedMountedAddY_G. One definition, two functions: its dynamic initializer 0x142ac4170 and its atexit
// destructor 0x142bef180.
SettingT<GameSettingCollection> fOverShoulderRangedMountedAddY_G("fOverShoulderRangedMountedAddY", -150.0f);

// @f4 0x142bef1c0
// src: PC_PDB_2019 0x142ac41e0: fOverShoulderRangedMountedPosX_G. One definition, two functions: its dynamic initializer 0x142ac41e0 and its atexit
// destructor 0x142bef1c0.
SettingT<GameSettingCollection> fOverShoulderRangedMountedPosX_G("fOverShoulderRangedMountedPosX", 0.0f);

// @f4 0x142bef200
// src: PC_PDB_2019 0x142ac4250: fOverShoulderRangedMountedPosZ_G. One definition, two functions: its dynamic initializer 0x142ac4250 and its atexit
// destructor 0x142bef200.
SettingT<GameSettingCollection> fOverShoulderRangedMountedPosZ_G("fOverShoulderRangedMountedPosZ", 90.0f);
