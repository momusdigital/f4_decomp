// NiString: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class NiColor;
class NiColorA;
class NiPoint3;

class NiString
{
public:
    unsigned int Length() const;
    void SetAt(unsigned int, char);
    int CompareNoCase(const char *) const;
    bool EqualsNoCase(const char *) const;
    NiString GetSubstring(unsigned int, const char *) const;
    NiString GetSubstring(unsigned int, unsigned int) const;
    unsigned int Find(const char *, unsigned int) const;
    unsigned int Find(char, unsigned int) const;
    bool Contains(const char *) const;
    bool ContainsNoCase(const char *) const;
    unsigned int FindReverse(char) const;
    unsigned int FindOneOf(const char *, unsigned int) const;
    NiString Mid(unsigned int, unsigned int) const;
    NiString Left(unsigned int) const;
    NiString Right(unsigned int) const;
    void Replace(const char *, const char *);
    void Format(const char *, ...);
    void ToUpper();
    void ToLower();
    void Reverse();
    void TrimLeft(char);
    void TrimRight(char);
    void Concatenate(char);
    void Concatenate(const char *);
    bool ToBool(bool &);
    bool ToFloat(float &);
    bool ToInt(int &);
    bool ToPoint3(NiPoint3 &);
    bool ToRGB(NiColor &);
    bool ToRGBA(NiColorA &);
    static NiString FromFloat(float);
    static NiString FromInt(int);
    static NiString FromRGBA(NiColorA &);
    char *MakeExternalCopy();
    static char *Allocate(unsigned __int64);
    static char *AllocateAndCopy(const char *);
    static char *AllocateAndCopyHandle(char *);
    static void Deallocate(char *&);
    static void IncRefCount(char *&, bool);
    static void DecRefCount(char *&, bool);
    static unsigned __int64 GetLength(char *&, bool);
    static unsigned __int64 GetRefCount(char *&, bool);
    static unsigned __int64 GetBufferSize(char *&, bool);
    static void SetLength(char *&, unsigned __int64);
    static char *GetRealBufferStart(char *&);
    bool Resize(unsigned int);
    void CalcLength();
    void CopyOnWrite(bool);
    void CopyOnWriteAndResize(unsigned int, bool);
    char *vformat(const char *, char *);

    char *m_kHandle;   // 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool IsEmpty() const;
    void Empty();
    static NiString FromBool(bool);
    static NiString FromPoint3(NiPoint3 &);
    static NiString FromRGB(NiColor &);
    void SetBuffer(char *&);
};   // 0x8
