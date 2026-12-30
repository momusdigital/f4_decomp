// Functions of shared/tesforms/gameplay/TESScript in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSimpleList.h"
#include "TESForm.h"
#include "types/SCRIPT_LOCAL.h"
#include "types/SCRIPT_EFFECT_DATA.h"

// @f4 0x1404e10e0  shared/tesforms/gameplay/TESScript.cpp:558

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(uint32_t formID, uint32_t flags);
    uint32_t StartVariableSizedValue();
    void SaveVariableSizedValue(uint32_t value, uint32_t position);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = value;
                const uint32_t size = m_size + sizeof(T);
                if (size > m_capacity)
                    ExpandBuffer(size);
                *(T*)(m_buffer + m_size) = copy;
                m_size = size;
            }
        }
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t Header[0x10];   // 18
    TESForm* pForm;         // 28
};


// src: PC_PDB_2019 (SCRIPT_REFERENCED_OBJECT)
struct SCRIPT_REFERENCED_OBJECT
{
    uint8_t pad00[0x18];
    uint32_t uiVariableID;  // 18
};

// src: PC_PDB_2019 (ACTION_OBJECT)
struct ACTION_OBJECT
{
    TESForm* pForm;     // 00
    uint32_t uiFlags;   // 08
};


class Script
{
public:
    uint8_t pad00[0x60];
    BSSimpleList<SCRIPT_REFERENCED_OBJECT*> listRefObjects;     // 60
};

class ScriptLocals
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    void AddActionObject(TESForm* form);

    // src: reasoned name (is the variable one of the script's reference variables)
    bool IsReferenceVariable(uint32_t id) const
    {
        if (m_pMasterScript) {
            for (const BSSimpleList<SCRIPT_REFERENCED_OBJECT*>* node = &m_pMasterScript->listRefObjects; node && node->m_item; node = node->m_pkNext) {
                if (node->m_item->uiVariableID == id)
                    return true;
            }
        }
        return false;
    }

    // src: reasoned name (finds the action object of a form)
    ACTION_OBJECT* GetActionObject(TESForm* form) const
    {
        for (BSSimpleList<ACTION_OBJECT*>* node = m_pActionList; node && node->m_item; node = node->m_pkNext) {
            ACTION_OBJECT* action = node->m_item;
            if (action->pForm == form)
                return action;
        }
        return 0;
    }

    // src: reasoned name (reads an action flag of a form, adding its action object when missing)
    bool GetActionFlag(TESForm* form, uint32_t flag)
    {
        ACTION_OBJECT* action = GetActionObject(form);
        if (action) {
            if (action->uiFlags & flag)
                return true;
        } else {
            AddActionObject(form);
        }
        return false;
    }

    Script* m_pMasterScript;                        // 00
    char m_cFlags;                                  // 08
    BSSimpleList<ACTION_OBJECT*>* m_pActionList;    // 10
    BSSimpleList<SCRIPT_LOCAL*>* m_pLocalList;      // 18
    SCRIPT_EFFECT_DATA* m_pScriptEffectData;        // 20
};

// src: PC_PDB_2019 0x1404e10e0
void ScriptLocals::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    uint32_t count = 0;
    const uint32_t position = apSaveGameBuffer->StartVariableSizedValue();
    for (BSSimpleList<SCRIPT_LOCAL*>* node = m_pLocalList; node; node = node->m_pkNext) {
        SCRIPT_LOCAL* local = node->m_item;
        if (local && 0.0f != local->fValue) {
            if (IsReferenceVariable(local->uiID)) {
                const uint32_t formID = *(uint32_t*)&local->fValue;
                const uint32_t ivarID = local->uiID | 0x80000000;
                apSaveGameBuffer->Write(ivarID);
                apSaveGameBuffer->SaveFormID(formID, 0);
            } else {
                apSaveGameBuffer->Write(local->uiID);
                apSaveGameBuffer->Write(local->fValue);
            }
            ++count;
        }
    }
    apSaveGameBuffer->SaveVariableSizedValue(count, position);
    const bool bhasScriptEffectData = m_pScriptEffectData != 0;
    apSaveGameBuffer->Write(bhasScriptEffectData);
    if (bhasScriptEffectData)
        apSaveGameBuffer->SaveDataEndian(m_pScriptEffectData, sizeof(SCRIPT_EFFECT_DATA), 1, 0);
    const bool bonLoadFlagSet = GetActionFlag(0, 0x1000);
    apSaveGameBuffer->Write(bonLoadFlagSet);
}
