#include "f4_common.h"
#include "shared/BGSSaveLoadBuffer.h"

// src: PC_PDB_2019 0x1403ef430 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, slots, bases, layouts, the save helpers'
// layering)

class Actor;
class BGSLoadFormBuffer;
class TESBoundObject;
class TESForm;

// src: PDB 1.10.155 (the change flags this function tests, with their values)
enum CHANGE_TYPE
{
    CHANGE_REFR_SCALE = 0x10,
    CHANGE_REFR_INVENTORY = 0x20,
    CHANGE_REFR_EXTRA_OWNERSHIP = 0x40,
    CHANGE_REFR_BASEOBJECT = 0x80,
    CHANGE_REFR_EXTRA_LINK_REF = 0x100,
    CHANGE_REFR_EXTRA_WORKSHOP = 0x200,
    CHANGE_OBJECT_EXTRA_ITEM_DATA = 0x400,
    CHANGE_OBJECT_EXTRA_AMMO = 0x800,
    CHANGE_ACTOR_EXTRA_PACKAGE_DATA = 0x800,
    CHANGE_OBJECT_EXTRA_LOCK = 0x1000,
    CHANGE_ACTOR_EXTRA_MERCHANT_CONTAINER = 0x1000,
    CHANGE_DOOR_EXTRA_TELEPORT = 0x20000,
    CHANGE_ACTOR_EXTRA_DISMEMBERED_LIMBS = 0x20000,
    CHANGE_ACTOR_EXTRA_LEVELED_ACTOR = 0x40000,
    CHANGE_REFR_PROMOTED = 0x2000000,
    CHANGE_REFR_EXTRA_ACTIVATING_CHILDREN = 0x4000000,
    CHANGE_REFR_LEVELED_INVENTORY = 0x8000000,
    CHANGE_REFR_ANIMATION = 0x10000000,
    CHANGE_REFR_EXTRA_ENCOUNTER_ZONE = 0x20000000,
    CHANGE_REFR_EXTRA_GAME_ONLY = 0x80000000
};

// src: PDB 1.10.155 (member, CheckFlags and its parameter)
class BGSChangeFlags
{
public:
    bool CheckFlags(int aiFlags) const { return (iFlags & aiFlags) != 0; }

    int iFlags;
};

// src: PDB 1.10.155 (members): the form header is packed, as the PDB lays it out (9 bytes, the change flags at 3)
#include <pshpack1.h>
struct BGSSaveLoadFormHeader
{
    uint8_t unknown000[0x3];
    BGSChangeFlags iChangeFlags;
    uint8_t unknown007[0x1];
    unsigned char cVersion;
};
#include <poppack.h>


// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the two SaveData overloads used
// here and SaveSimpleData, SaveFormID, GetBufferPosition, StartVariableSizedValue and SaveVariableSizedValue, with
// their parameters); SaveData writes a value of its own size directly and hands any other size to SaveDataEndian, and
// SaveSimpleData grows the buffer when needed, as the game's own copies of them do (SaveData for float 0x1400088c0 and
// for unsigned char 0x140043f00)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const float* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(float))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(float), aiUnusuedMetaDataArg);
    }
    void SaveData(const unsigned char* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned char))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned char), aiUnusuedMetaDataArg);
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

    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);
    unsigned int GetBufferPosition() const { return iBufferPosition; }
    unsigned int StartVariableSizedValue();
    void SaveVariableSizedValue(unsigned int aiVariableValue, unsigned int aiPosition);

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (member, GetChangeFlags, GetVersion)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    BGSChangeFlags GetChangeFlags() { return Header.iChangeFlags; }
    unsigned char GetVersion() { return Header.cVersion; }

private:
    BGSSaveLoadFormHeader Header;
};

// src: PDB 1.10.155 (SaveGame)
class BGSLoadGameSubBuffer
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
};

// src: PDB 1.10.155 (SaveGame, GetSavedAnimation)
class ExtraDataList
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
    BGSLoadGameSubBuffer* GetSavedAnimation() const;
};

// src: PDB 1.10.155 (SaveGame)
class BGSInventoryList
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
};

// src: PDB 1.10.155 (member, operator->)
template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (members: the base object at 0x20)
struct OBJ_REFR
{
    uint8_t unknown000[0x20];
    TESBoundObject* pObjectReference;
    uint8_t unknown028[0x8];
};

// src: PDB 1.10.155 (member, IsActor, the save slots 16 to 18; the size, 0x20); IsActor tests the form type, as the
// game's own copy of it does (0x1400439a0)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void unknownVirtual008();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unknown028();
    virtual void unknown030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual bool CheckSaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    const Actor* IsActor() const;

private:
    uint8_t unknown008[0x12];
    unsigned char cFormType;
    uint8_t unknown01b[0x5];
};

// src: PDB 1.10.155 (the form type of actors)
enum ENUM_FORM_ID
{
    ACHR_ID = 0x41
};

// src: PDB 1.10.155 (bases)
class TESBoundObject : public TESForm
{
};

// src: PDB 1.10.155 (base, members, SaveGame, GetRawScale, ConvertScale and its parameter, SaveAnimation; the size,
// 0x110); the scale is kept in hundredths, as the game's own copies of GetRawScale and ConvertScale read it
// (0x14017e9e0, 0x14017ddf0)
class TESObjectREFR : public TESForm
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    float ConvertScale(unsigned short ausScale) const { return ausScale * 0.01f; }
    float GetRawScale() const { return ConvertScale(usRefScale); }
    bool SaveAnimation(BGSSaveFormBuffer* apSaveGameBuffer) const;

private:
    uint8_t InitComponent[0xA0];
    OBJ_REFR data;
    uint8_t unknown0f0[0x8];
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
    unsigned short usRefScale;
    uint8_t unknown10a[0x6];
};

// src: PDB 1.10.155 (base)
class Actor : public TESObjectREFR
{
};

inline const Actor* TESForm::IsActor() const
{
    return cFormType == ACHR_ID ? static_cast<const Actor*>(this) : 0;
}

// Saves the form, then each part of the reference whose change flag is set: its base object, its scale, the extra
// data (an actor's extra data flags differ from other references' ones), its inventory, and its animation (a saved
// one waiting to be written again, or the current one after the form's version, sized). The metadata argument is
// unused by these writes and the game's code shows no value for it: written 0.
void TESObjectREFR::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    TESForm::SaveGame(apSaveGameBuffer);

    if (apSaveGameBuffer->GetChangeFlags().CheckFlags(CHANGE_REFR_BASEOBJECT))
        apSaveGameBuffer->SaveFormID(data.pObjectReference, 0);
    if (apSaveGameBuffer->GetChangeFlags().CheckFlags(CHANGE_REFR_SCALE))
    {
        float fscale = GetRawScale();
        apSaveGameBuffer->SaveData(&fscale, sizeof(fscale), 0);
    }
    if (apSaveGameBuffer->GetChangeFlags().CheckFlags(
            IsActor() ? CHANGE_REFR_EXTRA_OWNERSHIP | CHANGE_REFR_EXTRA_LINK_REF | CHANGE_REFR_EXTRA_WORKSHOP |
                            CHANGE_ACTOR_EXTRA_PACKAGE_DATA | CHANGE_ACTOR_EXTRA_MERCHANT_CONTAINER |
                            CHANGE_ACTOR_EXTRA_DISMEMBERED_LIMBS | CHANGE_ACTOR_EXTRA_LEVELED_ACTOR |
                            CHANGE_REFR_PROMOTED | CHANGE_REFR_EXTRA_ACTIVATING_CHILDREN |
                            CHANGE_REFR_EXTRA_ENCOUNTER_ZONE | CHANGE_REFR_EXTRA_GAME_ONLY
                      : CHANGE_REFR_EXTRA_OWNERSHIP | CHANGE_REFR_EXTRA_LINK_REF | CHANGE_REFR_EXTRA_WORKSHOP |
                            CHANGE_OBJECT_EXTRA_ITEM_DATA | CHANGE_OBJECT_EXTRA_AMMO | CHANGE_OBJECT_EXTRA_LOCK |
                            CHANGE_DOOR_EXTRA_TELEPORT | CHANGE_REFR_PROMOTED |
                            CHANGE_REFR_EXTRA_ACTIVATING_CHILDREN | CHANGE_REFR_EXTRA_ENCOUNTER_ZONE |
                            CHANGE_REFR_EXTRA_GAME_ONLY))
        spExtraList->SaveGame(apSaveGameBuffer);
    if (apSaveGameBuffer->GetChangeFlags().CheckFlags(CHANGE_REFR_INVENTORY | CHANGE_REFR_LEVELED_INVENTORY))
        pInventoryList->SaveGame(apSaveGameBuffer);
    if (apSaveGameBuffer->GetChangeFlags().CheckFlags(CHANGE_REFR_ANIMATION))
    {
        BGSLoadGameSubBuffer* psavedAnimation = spExtraList->GetSavedAnimation();
        if (!psavedAnimation)
        {
            unsigned char ucversion = apSaveGameBuffer->GetVersion();
            apSaveGameBuffer->SaveData(&ucversion, sizeof(ucversion), 0);
            unsigned int uiposition = apSaveGameBuffer->StartVariableSizedValue();
            unsigned int uistart = apSaveGameBuffer->GetBufferPosition();
            SaveAnimation(apSaveGameBuffer);
            apSaveGameBuffer->SaveVariableSizedValue(apSaveGameBuffer->GetBufferPosition() - uistart, uiposition);
        }
        else
        {
            psavedAnimation->SaveGame(apSaveGameBuffer);
        }
    }
}
