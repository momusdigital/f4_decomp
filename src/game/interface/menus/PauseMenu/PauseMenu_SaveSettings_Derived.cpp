#include "f4_common.h"
#include "MemoryManager.h"
#include "Actor.h"
#include "NiPointer.h"

// src: PC_PDB_2019 0x140b800f0 (function name)
// src: PDB 1.10.155 (class, struct, member, enumerator and layout of the stand-in types; untouched ranges are gaps named by their offset)

enum DifficultyLevel
{
    DIFFICULTY_VERY_EASY = 0,
    DIFFICULTY_LOW = 0,
    DIFFICULTY_EASY = 1,
    DIFFICULTY_NORMAL = 2,
    DIFFICULTY_HARD = 3,
    DIFFICULTY_VERY_HARD = 4,
    DIFFICULTY_SURVIVAL = 5,
    DIFFICULTY_TRUE_SURVIVAL = 6,
    DIFFICULTY_HIGH = 6,
};

enum WARNING_TYPES
{
    WARN_MENUS = 0x14,
};


// src: PDB 1.10.155 (members)
class PlayerCharacter : public Actor
{
public:
    DifficultyLevel GetDifficultyLevel() const;
    void SetDifficultyLevel(DifficultyLevel aeLevel, bool abShowMessage, bool abForce);
    bool IsPipboyLightOn() const;
    void ShowPipboyLight(bool abLightOn, bool abForce);
};

// src: PDB 1.10.155 (member)
namespace PowerArmor
{
    bool QActorInPowerArmor(const Actor& arActor);
}


// PlayerCharacter::pPlayer (src: PDB 1.10.155), the game's singleton smart pointer the shared map does not name
extern NiPointer<PlayerCharacter> pPlayer_2;

// src: PDB 1.10.155 (members, QValue, QHasValue, ClearValue)
template <class T>
class BSTOptional
{
public:
    T& QValue() { return AlignedBuffer; }
    bool QHasValue() const { return hasValue; }
    void ClearValue() { if (hasValue) hasValue = false; }

    T AlignedBuffer;  // 000
    bool hasValue;  // 004
};

// src: PDB 1.10.155 (members)
class StartMenuBase
{
public:
    virtual ~StartMenuBase();

    unsigned char unknown008[0x1f0];                            // 008
    BSTOptional<DifficultyLevel> CurrentDisplayDifficultyLevel;  // 1f8
    unsigned char unknown200[0x28];                              // 200
};

// src: PDB 1.10.155 (base, members)
class PauseMenu : public StartMenuBase
{
public:
    virtual ~PauseMenu();

protected:
    virtual void SaveSettings_Derived();

public:
    unsigned char unknown228[0x40];  // 228
};

// src: PDB 1.10.155 (members)
class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int uiRefCount;  // 000
};

// src: PDB 1.10.155 (members, operator())
class IMessageBoxCallback : public BSIntrusiveRefCounted
{
public:
    virtual ~IMessageBoxCallback() {}
    virtual void operator()(char acResponse) = 0;
};

// src: PDB 1.10.155 (base, constructor, member)
class DefaultMessageBoxCallback : public IMessageBoxCallback
{
public:
    DefaultMessageBoxCallback(void (*afpCallback)(char)) : fpCallback(afpCallback) {}
    virtual void operator()(char acResponse);

    void (*fpCallback)(char);  // 010
};

// src: PDB 1.10.155 (base, member)
class MessageMenuManager
{
public:
    void Create(const char* apTitle, const char* apMessage, IMessageBoxCallback* apCallback, WARNING_TYPES aeWarning,
                const char* apButton1, const char* apButton2, const char* apButton3, const char* apButton4, bool abFlag);
};

// the MessageMenuManager singleton instance (src: PDB 1.10.155), a static the shared map does not name
extern MessageMenuManager* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;

namespace
{
    void SetToSurvivalConfirm(char acResponse);

    // src: PDB 1.10.155 (base, constructor, member)
    class ExitSurvivalModeCallback : public IMessageBoxCallback
    {
    public:
        ExitSurvivalModeCallback(DifficultyLevel aeLevel) : eLevel(aeLevel) {}
        virtual void operator()(char acResponse);

        DifficultyLevel eLevel;  // 010
    };
}

// src: PC_PDB_2019 0x1400030d0
inline void* operator new(size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

// src: PC_PDB_2019 0x140003110 (the parameter apPtr)
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x140b800f0
void PauseMenu::SaveSettings_Derived()
{
    if (CurrentDisplayDifficultyLevel.QHasValue())
    {
        DifficultyLevel eDisplayed = CurrentDisplayDifficultyLevel.QValue();
        DifficultyLevel eCurrent = pPlayer_2->GetDifficultyLevel();
        if (eCurrent <= DIFFICULTY_VERY_HARD && eDisplayed == DIFFICULTY_TRUE_SURVIVAL)
        {
            BSTSingletonSDMBase_pinstanceS_MessageMenuManager->Create("", "$SetToSurvivalConfirmMessage", new DefaultMessageBoxCallback(SetToSurvivalConfirm),
                                  WARN_MENUS, "$No", "$Yes", 0, 0, false);
        }
        else if (eCurrent == DIFFICULTY_TRUE_SURVIVAL && eDisplayed <= DIFFICULTY_VERY_HARD)
        {
            BSTSingletonSDMBase_pinstanceS_MessageMenuManager->Create("", "$ExitSurvivalConfirmMessage", new ExitSurvivalModeCallback(eDisplayed),
                                  WARN_MENUS, "$No", "$Yes", 0, 0, false);
        }
        else
        {
            pPlayer_2->SetDifficultyLevel(eDisplayed, false, true);
        }
        CurrentDisplayDifficultyLevel.ClearValue();
    }
    if (pPlayer_2 && !PowerArmor::QActorInPowerArmor(*pPlayer_2) && pPlayer_2->IsPipboyLightOn())
    {
        pPlayer_2->ShowPipboyLight(false, false);
        pPlayer_2->ShowPipboyLight(true, false);
    }
}
