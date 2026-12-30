// BGSEntryPointFunction: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class TESObjectREFR;

class BGSEntryPointFunction
{
public:
    // src: PC_PDB_2019
    enum ENTRY_POINT_FUNCTION_TYPE
    {
        VALUE_FUNCTION,
        LEVELED_LIST_FUNCTION,
        ACTIVATE_FUNCTION,
        SPECIAL_FUNCTION,
        SELECT_SPELL_FUNCTION,
        SET_BOOLEAN_GRAPH_VARIABLE_FUNCTION,
        SET_TEXT_FUNCTION,
        ENTRY_POINT_FUNCTION_TYPE_COUNT,
    };

    static void AddActorValueMultFunction(TESObjectREFR *, int, unsigned char, void **, void *);
    static void MultiplyActorValueMultFunction(TESObjectREFR *, int, unsigned char, void **, void *);
    static void MultiplyOnePlusActorValueMultFunction(TESObjectREFR *, int, unsigned char, void **, void *);
    static void AddLeveledListToTargetFunction(TESObjectREFR *, int, unsigned char, void **, void *);
    static void AddActivateChoiceFunction(TESObjectREFR *, int, unsigned char, void **, void *);
    static void SetBooleanGraphVariableFunction(TESObjectREFR *, int, unsigned char, void **, void *);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void ExecuteFunction(int, TESObjectREFR *, int, unsigned char, void **, void *);
    static bool CheckFunctionArguments(int, unsigned char, TESObjectREFR *, int, unsigned char, void **, void *);
    static void SetValueFunction(TESObjectREFR *, int, unsigned char, void **, void *);
    static void AddValueFunction(TESObjectREFR *, int, unsigned char, void **, void *);
    static void MultiplyValueFunction(TESObjectREFR *, int, unsigned char, void **, void *);
    static void AddRangeToValueFunction(TESObjectREFR *, int, unsigned char, void **, void *);
    static void SetToActorValueMultFunction(TESObjectREFR *, int, unsigned char, void **, void *);
    static void AbsoluteValueFunction(TESObjectREFR *, int, unsigned char, void **, void *);
    static void NegativeAbsoluteValueFunction(TESObjectREFR *, int, unsigned char, void **, void *);
    static void SelectSpellFunction(TESObjectREFR *, int, unsigned char, void **, void *);
    static void SetTextFunction(TESObjectREFR *, int, unsigned char, void **, void *);
};   // 0x1
