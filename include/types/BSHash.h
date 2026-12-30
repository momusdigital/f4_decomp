// BSHash: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSHash
{
public:
    // src: PC_PDB_2019
    enum HASHPROCESS
    {
        HASH_FILENAME,
        HASH_DIRECTORY,
        HASH_NORMAL,
    };

    const unsigned __int64 &Hash();
    int Compare(BSHash *);
    int Compare(BSHash &);
    int WildCardCompare(BSHash *);
    int WildCardCompare(BSHash &);
    static void Create(const char *, const char *, BSHash &);
    static void MakeDirAndFile(const char *, BSHash &, BSHash &);

    unsigned char cLast;   // 0x0
    unsigned char cLast2;   // 0x1
    unsigned char cLength;   // 0x2
    unsigned char cFirst;   // 0x3
    unsigned int iCRC;   // 0x4

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void MakeHashString(char *);
};   // 0x8
