// ControlMap: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"

class BSFixedString;
class BSFixedStringCS;
class InputEvent;

class ControlMap : public BSTSingletonSDM<ControlMap,BSTSingletonSDMOpStaticBuffer>
{
public:
    void SwitchGamepadBindings(int);
    void SaveRemappings();
    void LoadRemappingsFromFile();
    void MapToUserEvent(InputEvent *);
    void PushInputContext(int);
    bool PopInputContext(int);
    bool IsEventDefined(const BSFixedString &);
    void SetTextEntryMode(bool);
    bool GetButtonNameFromUserEvent(const BSFixedString &, const int, unsigned int, BSFixedStringCS &);
    void RefreshLinkedMappings();
    void ClearControlMap();
    void ParseInputKey(const char *, BSTArray<int,BSTArrayHeapAllocator> &, int) const;
    void AddToLinkedMappings(BSTArray<int,BSTArrayHeapAllocator> &, const BSFixedString &, int, int, const char *);
    unsigned short GetMappings(int, unsigned char *, unsigned int);
    void SetMappings(int, const unsigned char *, unsigned int);
    bool DoRemapButton(const BSFixedString &, int, int, BSFixedString &, int &);
    void DoLoadControlMapFile(const char *);

    void *pControlMapA[33];   // ControlMap::InputContext *, 0x8
    __declspec(align(8)) uint8_t LinkedMappingsA[0x18];   // BSTArray<ControlMap::LinkedMapping,BSTArrayHeapAllocator>, 0x110
    __declspec(align(8)) uint8_t ContextPriorityStack[0x18];   // BSTArray<enum UserEvents::INPUT_CONTEXT_ID,BSTArrayHeapAllocator>, 0x128
    unsigned char byTextEntryCount;   // 0x140
    bool bIgnoreKeyboardMouse;   // 0x141
    bool bIgnoreActivateDisabledEvents;   // 0x142
    int pcGamePadMapType;   // 0x144

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool RemapButton(const BSFixedString &, int, int);
    void ClearRemappings();
    void SetInputContext(int, bool);
    void DoPS3AcceptButtonSwap(int &) const;
};   // 0x148
