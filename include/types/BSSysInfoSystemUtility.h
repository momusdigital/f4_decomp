// BSSysInfoSystemUtility: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSSysInfoSystemUtility
{
public:
    // src: PC_PDB_2019
    enum LANGUAGE
    {
        LANGUAGE_NONE,
        LANGUAGE_ENGLISH,
        LANGUAGE_FRENCH,
        LANGUAGE_ITALIAN,
        LANGUAGE_GERMAN,
        LANGUAGE_SPANISH,
        LANGUAGE_MEXICAN_SPANISH,
        LANGUAGE_POLISH,
        LANGUAGE_JAPANESE,
        LANGUAGE_DUTCH,
        LANGUAGE_PORTUGUESE,
        LANGUAGE_BRAZILIAN_PORTUGUESE,
        LANGUAGE_RUSSIAN,
        LANGUAGE_KOREAN,
        LANGUAGE_CHINESE_TRADITIONAL,
        LANGUAGE_CHINESE_SIMPLIFIED,
        LANGUAGE_FINNISH,
        LANGUAGE_SWEDISH,
        LANGUAGE_DANISH,
        LANGUAGE_NORWEGIAN,
        LANGUAGE_UNKNOWN,
        MAX_LANGUAGES,
    };

    virtual ~BSSysInfoSystemUtility();
    virtual void DoInitialize();
    virtual void DoDestroy();
    static BSSysInfoSystemUtility &QInstance();
    static int GetLanguage(const char *);
    static int GetEFIGSLanguage(const int);

    int eLanguage;   // 0x8
    unsigned int uiGamepadButtonAssignment[16];   // 0xc

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Initialize();
    void Destroy();
};   // 0x50
