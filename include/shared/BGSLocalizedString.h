#pragma once
#include "f4_common.h"

// A string from the string tables.  src: PC_PDB_2019 (class name)
class TESFile;
class BGSLocalizedString {
public:
    // src: PC_PDB_2019 (bound name)
    BGSLocalizedString();
    ~BGSLocalizedString();
    const char* data;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const char *QString() const;
    void SetString(const char *);
    unsigned int QLength() const;
    bool QEmpty() const;
    bool GetEquals(const char *) const;
    bool GetEquals(const BGSLocalizedString &) const;
    void LoadChunk(TESFile &);
    static const BGSLocalizedString &QEmptyString();
};
