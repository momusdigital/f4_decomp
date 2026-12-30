#include "f4_common.h"
#include "TESForm.h"
#include "shared/BGSSaveLoadBuffer.h"

// src: PC_PDB_2019 0x1403c0a00 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, slots, bases, layouts, the save helpers'
// layering)

class BGSLoadFormBuffer;
class SeenData;

// src: PDB 1.10.155 (the four change flags this function tests, with their values)
enum CHANGE_TYPE
{
    CHANGE_CELL_FLAGS = 2,
    CHANGE_CELL_FULLNAME = 4,
    CHANGE_CELL_OWNERSHIP = 8,
    CHANGE_CELL_SEENDATA = 0x80000000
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
    uint8_t unknown007[0x2];
};
#include <poppack.h>


// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overload used here,
// SaveSimpleData, SaveString and SaveFormID, with their parameters); SaveData writes a value of its own size directly
// and hands any other size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own
// copies of them do (SaveData for unsigned short 0x140043f70, SaveSimpleData<unsigned short> 0x140041a20)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned short* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned short))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned short), aiUnusuedMetaDataArg);
    }
    void SaveString(const char* apString, unsigned int aiUnusuedMetaDataArg);
    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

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

// src: PDB 1.10.155 (member, GetChangeFlags)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    BGSChangeFlags GetChangeFlags() { return Header.iChangeFlags; }

private:
    BGSSaveLoadFormHeader Header;
};


// src: PDB 1.10.155 (the virtual destructor and slots 1 to 8, GetFullName; the size, 0x10)
class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void unknownVirtual008();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unknown028();
    virtual void unknown030();
    virtual void GetFullNameLength();
    virtual const char* GetFullName() const;

private:
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (the virtual destructor, SaveGame in slot 1)
class SeenData
{
public:
    virtual ~SeenData();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PDB 1.10.155 (GetSeenData)
class ExtraDataList
{
public:
    SeenData* GetSeenData() const;
};

// src: PDB 1.10.155 (member, operator->)
template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (bases, members, SaveGame, GetOwner; the size, 0xF0)
class TESObjectCELL : public TESForm, public TESFullName
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    TESForm* GetOwner() const;

private:
    uint8_t unknown030[0x10];
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    uint8_t unknown044[0x4];
    BSTSmartPointer<ExtraDataList> spExtraList;
    uint8_t unknown050[0xA0];
};

// Saves the form, then each part of the cell whose change flag is set: its flags (only the ones a save keeps, mask
// 0x2264, with the game flags), what was seen of it, its full name and its owner. The metadata argument is unused by
// these writes and the game's code shows no value for it: written 0.
void TESObjectCELL::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    TESForm::SaveGame(apSaveGameBuffer);

    if (apSaveGameBuffer->GetChangeFlags().CheckFlags(CHANGE_CELL_FLAGS))
    {
        unsigned short stempCellFlags = (sCellFlags & 0x2264) | sCellGameFlags;
        apSaveGameBuffer->SaveData(&stempCellFlags, sizeof(stempCellFlags), 0);
    }
    if (apSaveGameBuffer->GetChangeFlags().CheckFlags(CHANGE_CELL_SEENDATA))
        spExtraList->GetSeenData()->SaveGame(apSaveGameBuffer);
    if (apSaveGameBuffer->GetChangeFlags().CheckFlags(CHANGE_CELL_FULLNAME))
        apSaveGameBuffer->SaveString(GetFullName(), 0);
    if (apSaveGameBuffer->GetChangeFlags().CheckFlags(CHANGE_CELL_OWNERSHIP))
        apSaveGameBuffer->SaveFormID(GetOwner(), 0);
}
