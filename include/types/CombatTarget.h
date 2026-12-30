// CombatTarget: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimeStamp.h"
#include "shared/DetectionLevels.h"
#include "types/BGSWorldLocation.h"
#include "types/CombatActor.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatGroup;

class CombatTarget : public CombatActor
{
public:
    void SetSuspected(bool);
    void SetLost(bool);
    int GetDetectionLevel() const;
    void SaveGame(BGSSaveGameBuffer *, const CombatGroup *) const;
    void LoadGame(BGSLoadGameBuffer *, CombatGroup *);

    DetectionLevels DetectionLevel;   // 0x10
    float fStealthPoints;   // 0x14
    BGSWorldLocation LastKnownLocation;   // 0x18
    BGSWorldLocation LastDetectedLocation;   // 0x30
    BGSWorldLocation LastSeenLocation;   // 0x48
    BGSWorldLocation LastVisibleLocation;   // 0x60
    BGSWorldLocation LastAttackLocation;   // 0x78
    BGSWorldLocation LastDetectedEventLocation;   // 0x90
    AITimeStamp fLastSeenTimeStamp;   // 0xa8
    AITimeStamp fLastDetectedTimeStamp;   // 0xac
    AITimeStamp fLastKnownTimeStamp;   // 0xb0
    AITimeStamp fLastAttackTimeStamp;   // 0xb4
    AITimeStamp fLastDetectedEventTimeStamp;   // 0xb8
    AITimeStamp fSuspectedTimeStamp;   // 0xbc
    AITimeStamp fLostTimeStamp;   // 0xc0
    __declspec(align(4)) uint8_t hDetectingMember[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0xc4
    unsigned short usAttackerCount;   // 0xc8
};   // 0xd0
