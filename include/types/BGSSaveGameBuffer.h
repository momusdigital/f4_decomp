// BGSSaveGameBuffer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSSaveLoadBuffer.h"

class Actor;
class BGSSaveLoadBuffer;
class BGSSaveLoadFile;
class NiColorA;
class NiMatrix3;
class NiPoint2;
class NiPoint3;
class NiPoint3A;
class NiQuaternion;
class TESForm;
class TESObjectREFR;
class hkQuaternionf;
class hkVector4f;

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    virtual TESForm *GetForm();
    virtual TESObjectREFR *GetReference();
    virtual Actor *GetActor();
    unsigned char GetVersion() const;
    void Save(BGSSaveLoadFile *, unsigned int);
    void Save(BGSSaveLoadFile *);
    unsigned int GetBufferPosition() const;
    const BGSSaveLoadBuffer &GetBuffer() const;
    void ClearPosition();
    unsigned int GetDataSize();
    void SaveFormID(const TESForm *, unsigned int);
    void SaveFormID(unsigned int, unsigned int);
    void SaveString(const char *, unsigned int);
    unsigned int StartVariableSizedValue();
    void SaveVariableSizedValue(unsigned int, unsigned int);
    void SaveVariableSizedValue(unsigned int);
    void SaveDataEndian(const void *, unsigned int, unsigned int, unsigned int);
    void SaveData(const NiPoint3A *, unsigned int, unsigned int);
    void SaveData(const NiMatrix3 *, unsigned int, unsigned int);
    void SaveData(const NiColorA *, unsigned int, unsigned int);
    void SaveData(const hkQuaternionf *, unsigned int, unsigned int);
    void SaveData(const NiQuaternion *, unsigned int, unsigned int);
    void SaveData(const hkVector4f *, unsigned int, unsigned int);
    void SaveData(const NiPoint3 *, unsigned int, unsigned int);
    void SaveData(const NiPoint2 *, unsigned int, unsigned int);
    void SaveData(const double *, unsigned int, unsigned int);
    void SaveData(const float *, unsigned int, unsigned int);
    void SaveData(const unsigned __int64 *, unsigned int, unsigned int);
    void SaveData(const __int64 *, unsigned int, unsigned int);
    void SaveData(const unsigned int *, unsigned int, unsigned int);
    void SaveData(const int *, unsigned int, unsigned int);
    void SaveData(const unsigned short *, unsigned int, unsigned int);
    void SaveData(const short *, unsigned int, unsigned int);
    void SaveData(const unsigned char *, unsigned int, unsigned int);
    void SaveData(const char *, unsigned int, unsigned int);
    void SaveData(const bool *, unsigned int, unsigned int);
    void SaveDataToBuffer(const void *, unsigned int, bool);
    void SaveDataToBuffer(const void *, unsigned int, unsigned int, bool);
    void ExpandBuffer(unsigned int);
    void ShiftBuffer(unsigned int, int);

    BGSSaveLoadBuffer Buffer;   // 0x8
    unsigned int iBufferSize;   // 0x10
    unsigned int iBufferPosition;   // 0x14
};   // 0x18
