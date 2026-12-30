// Functions of game/ai/combat/CombatManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "Setting.h"

// @f4 0x141084ba0  game/ai/combat/CombatManager.cpp:367
namespace ns_CombatManager_AddCombatant {
extern __declspec(thread) int32_t etMemContextS;

struct AllocContextGuard
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

extern void* operator_new(size_t size);

class CombatGroup
{
public:
    bool AddTarget(class Actor* apTarget);
    bool AddMember(class Actor* apActor);
    void RemoveAllMembers();
};

class CombatController
{
public:
    static void* operator new(size_t size) { return operator_new(size); }
    CombatController(class Actor* apActor, CombatGroup* apGroup);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t Map_pTerminator;
    uint64_t unk20;
    uint64_t Map_pTable;
    uint64_t unk30;
    uint64_t unk38;
    CombatGroup* pCombatGroup;
    uint64_t unk48[41];
};

class Actor
{
public:
    bool CanAttackActor(Actor* apTarget);

    uint64_t unk00[101];
    CombatController* pCombatController;
};

class CombatManager
{
public:
    CombatGroup* CreateCombatGroup();
    bool AddCombatant(Actor* apActor, Actor* apTarget);
};

extern void* operator_new(size_t size);
extern bool Actor_CanAttackActor(Actor* apActor, Actor* apTarget);
extern bool CombatGroup_AddTarget(CombatGroup* apGroup, Actor* apTarget);
extern bool CombatGroup_AddMember(CombatGroup* apGroup, Actor* apActor);
extern void CombatGroup_RemoveAllMembers(CombatGroup* apGroup);
extern CombatGroup* CombatManager_CreateCombatGroup(CombatManager* apMgr);

// src: PC_PDB_2019 0x141084ba0
bool CombatManager::AddCombatant(Actor* apActor, Actor* apTarget)
{
    AllocContextGuard guard;
    guard.Enter(0x71);

    if (apActor->pCombatController == 0)
    {
        if (!Actor_CanAttackActor(apActor, apTarget))
        {
            guard.Leave();
            return false;
        }

        CombatGroup* pGroup = CombatManager_CreateCombatGroup(this);
        if (!CombatGroup_AddMember(pGroup, apActor) || !CombatGroup_AddTarget(pGroup, apTarget))
        {
            CombatGroup_RemoveAllMembers(pGroup);
            guard.Leave();
            return false;
        }

        apActor->pCombatController = new CombatController(apActor, pGroup);
        guard.Leave();
        return true;
    }

    bool added = CombatGroup_AddTarget(apActor->pCombatController->pCombatGroup, apTarget);
    guard.Leave();
    return added;
}
}   // namespace ns_CombatManager_AddCombatant
