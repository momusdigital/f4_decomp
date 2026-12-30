// hkStringBuf: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkStringBuf
{
public:
    // src: PC_PDB_2019
    enum ReplaceType
    {
        REPLACE_ONE,
        REPLACE_ALL,
    };

    void setLength(int);
    const char *cString() const;
    int getLength() const;
    int indexOf(const char *, int, int) const;
    int indexOf(char, int, int) const;
    int indexOfCase(const char *) const;
    int lastIndexOf(const char *, int, int) const;
    int lastIndexOf(char, int, int) const;
    int compareTo(const char *) const;
    int compareToIgnoreCase(const char *) const;
    unsigned int startsWith(const char *) const;
    unsigned int startsWithCase(const char *) const;
    unsigned int endsWith(const char *) const;
    unsigned int endsWithCase(const char *) const;
    void clear();
    void printf(const char *, ...);
    void appendPrintf(const char *, ...);
    hkStringBuf &appendJoin(const char *, const char *, const char *, const char *, const char *, const char *);
    hkStringBuf &setJoin(const char *, const char *, const char *, const char *, const char *, const char *);
    void chompStart(int);
    void chompEnd(int);
    void slice(int, int);
    void set(const char *, int);
    void append(const char *, int);
    void insert(int, const char *, int);
    void pathBasename();
    void pathDirname();
    void pathNormalize();
    void pathExtension();
    hkStringBuf &pathAppend(const char *, const char *, const char *);
    unsigned int replace(const char *, const char *, int);
    unsigned int replace(char, char, int);
    void lowerCase();
    void upperCase();

    __declspec(align(8)) uint8_t m_string[0x90];   // hkInplaceArray<char,128,hkContainerTempAllocator>, 0x0
};   // 0x90
