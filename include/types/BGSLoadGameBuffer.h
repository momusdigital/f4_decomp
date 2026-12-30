// BGSLoadGameBuffer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSSaveLoadScrapBuffer.h"

class BGSSaveLoadFile;
class BGSSaveLoadScrapBuffer;
class BSFixedString;
class BSFixedStringCS;
class NiColorA;
class NiMatrix3;
class NiPoint2;
class NiPoint3;
class NiPoint3A;
class NiQuaternion;
class hkQuaternionf;
class hkVector4f;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();
    virtual unsigned char GetVersion();
    void Load(BGSSaveLoadFile *, unsigned int);
    void Load(BGSSaveLoadFile *);
    const BGSSaveLoadScrapBuffer &GetBuffer() const;
    void SetBuffer(const BGSSaveLoadScrapBuffer &, unsigned int, unsigned int);
    void SetBufferSize(unsigned int);
    void CopyBuffer(const char *, unsigned int);
    bool LoadFormID(unsigned int &);
    void LoadStringA(BSFixedStringCS &);
    void LoadStringA(BSFixedString &);
    char *LoadStringA(char *);
    unsigned int LoadVariableSizedValue();
    void LoadDataEndian(void *, unsigned int, unsigned int);
    void LoadData(NiPoint3A *, unsigned int);
    void LoadData(NiMatrix3 *, unsigned int);
    void LoadData(NiColorA *, unsigned int);
    void LoadData(hkQuaternionf *, unsigned int);
    void LoadData(NiQuaternion *, unsigned int);
    void LoadData(hkVector4f *, unsigned int);
    void LoadData(NiPoint3 *, unsigned int);
    void LoadData(NiPoint2 *, unsigned int);
    void LoadData(double *, unsigned int);
    void LoadData(float *, unsigned int);
    void LoadData(unsigned __int64 *, unsigned int);
    void LoadData(__int64 *, unsigned int);
    void LoadData(unsigned int *, unsigned int);
    void LoadData(int *, unsigned int);
    void LoadData(unsigned short *, unsigned int);
    void LoadData(short *, unsigned int);
    void LoadData(unsigned char *, unsigned int);
    void LoadData(char *, unsigned int);
    void LoadData(bool *, unsigned int);
    void LoadDataHalf(NiMatrix3 *, unsigned int);
    void LoadDataHalf(NiColorA *, unsigned int);
    void LoadDataHalf(hkQuaternionf *, unsigned int);
    void LoadDataHalf(NiQuaternion *, unsigned int);
    void LoadDataHalf(hkVector4f *, unsigned int);
    void LoadDataHalf(NiPoint3 *, unsigned int);
    void LoadDataHalf(NiPoint2 *, unsigned int);
    void LoadDataHalf(float *, unsigned int);

    BGSSaveLoadScrapBuffer Buffer;   // 0x8
    unsigned int iBufferSize;   // 0x20
    unsigned int iBufferPosition;   // 0x24

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void DeleteBuffer();
    char *QBufferPtr();
    void AdvanceBuffer(unsigned int, unsigned int);
    void AdvanceBuffer(unsigned int);
    void LoadDataFromBuffer(void *, unsigned int);
};   // 0x28
