#pragma once
// The members of TrespassPackage by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct TrespassPackage
{
    char pad00[0x8];
    void *SourceFiles_pArray;   // 0x08
    unsigned int iFormFlags;   // 0x10
    unsigned int iFormID;   // 0x14
    unsigned short sInGameFormFlags;   // 0x18
    unsigned char cFormType;   // 0x1a
    char pad1b[0x5];
    unsigned int PackData_iPackFlags;   // 0x20
    char PackData_cPackType;   // 0x24
    char PackData_cInterruptOverrideType;   // 0x25
    unsigned char PackData_ucMaxSpeed;   // 0x26
    char pad27[0x1];
    unsigned short PackData_iFOBehaviorFlags;   // 0x28
    unsigned short PackData_iPackageSpecificFlags;   // 0x2a
    char pad2c[0x4];
    void *pPackData;   // 0x30
    void *pPackLoc;   // 0x38
    void *pPackTarg;   // 0x40
    void *pIdleCollection;   // 0x48
    char packSched_PSData_eMonth;   // 0x50
    char packSched_PSData_eDayOfWeek;   // 0x51
    char packSched_PSData_cDate;   // 0x52
    char packSched_PSData_cHour;   // 0x53
    char packSched_PSData_cMin;   // 0x54
    char pad55[0x3];
    int packSched_PSData_iDuration;   // 0x58
    char pad5c[0x4];
    void *packConditions_pHead;   // 0x60
    void *pCombatStyle;   // 0x68
    void *pOwnerQuest;   // 0x70
    void *OnBegin_pIdle;   // 0x78
    int OnBegin_eType;   // 0x80
    int OnBegin_TopicSubtypeUnion_eMode;   // 0x84
    unsigned int OnBegin_TopicSubtypeUnion_uiSpecificTopicID;   // 0x88
    char pad8c[0x4];
    void *OnEnd_pIdle;   // 0x90
    int OnEnd_eType;   // 0x98
    int OnEnd_TopicSubtypeUnion_eMode;   // 0x9c
    unsigned int OnEnd_TopicSubtypeUnion_uiSpecificTopicID;   // 0xa0
    char pada4[0x4];
    void *OnChange_pIdle;   // 0xa8
    int OnChange_eType;   // 0xb0
    int OnChange_TopicSubtypeUnion_eMode;   // 0xb4
    unsigned int OnChange_TopicSubtypeUnion_uiSpecificTopicID;   // 0xb8
    char padbc[0x4];
    int ePROCEDURE_TYPE;   // 0xc0
    unsigned int uiRefCount;   // 0xc4
    float fwarningtimer;   // 0xc8
    int iwarning;   // 0xcc
    void *pOwner;   // 0xd0
    int iCrimeNumber;   // 0xd8
    int iwarninglevel;   // 0xdc
    int iNumberActors;   // 0xe0
    char pade4[0x4];
};
}
