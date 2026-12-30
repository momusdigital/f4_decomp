#include "f4_common.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "types/DoorTeleportData.h"

// src: PC_PDB_2019 0x14140c7c0

class BSFixedString {
public:
    BSFixedString() throw();
    ~BSFixedString() throw();

    void* data;
};


class TESObjectCELL {
public:
    uint8_t unk_0000[0x40];
    uint8_t flags;
};

class TESWorldSpace;



namespace BSScript {

class ICachedErrorMessage {
public:
    ICachedErrorMessage() throw();
    virtual ~ICachedErrorMessage() throw();
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T a_message) : message(a_message) {}

    T message;
    BSFixedString string;
};

}  // namespace Internal

namespace ErrorLogger {
enum Severity {
    kInfo,
    kWarning,
    kError,
    kFatal
};
}  // namespace ErrorLogger

class IVirtualMachine {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void ReportError(const ICachedErrorMessage& message, unsigned int stackId, ErrorLogger::Severity severity);
};

}  // namespace BSScript

class TESObjectREFR {
public:
    uint8_t unk_0000[0xb8];
    TESObjectCELL* parentCell;
    uint8_t unk_00c0[0x10];
    NiPoint3 location;

    DoorTeleportData* GetTeleport() const;
    TESWorldSpace* GetWorldspace();
};

class TES {
public:
    void PreloadInterior(TESObjectCELL* cell);
    void PreloadWorld(TESWorldSpace* worldSpace, int x, int y, bool flag);

    uint8_t unk_0000[0x58];
    TESObjectCELL* gridCells;
};

namespace GameScript {
void LogFormError(const TESForm* form, const char* message, BSScript::IVirtualMachine* vm, unsigned int stackId, BSScript::ErrorLogger::Severity severity);
}

extern TES* tes_2;
extern const char str_PreloadTargetArea_called_for_exterior_wh[];

static int CellCoord(float value)
{
    float truncated = (float)(int)value;
    if (!(value - truncated >= 0.0f)) {
        truncated -= 1.0f;
    }
    return (int)truncated >> 12;
}

namespace GameScript {
namespace {
void mem_ObjectReference_PreloadTargetArea(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf) throw()
{
    DoorTeleportData* teleport = apSelf->GetTeleport();
    TESObjectCELL* cell;
    if (teleport) {
        cell = teleport->GetTeleportCell();
    } else {
        cell = apSelf->parentCell;
    }
    if (cell && (cell->flags & 1)) {
        tes_2->PreloadInterior(cell);
        return;
    }
    if (tes_2->gridCells) {
        TESWorldSpace* worldSpace = 0;
        int x = 0;
        int y = 0;
        if (teleport) {
            worldSpace = teleport->GetTeleportWorldSpace();
        }
        if (teleport && worldSpace) {
            x = CellCoord(teleport->GetTeleportPosition().x);
            y = CellCoord(teleport->GetTeleportPosition().y);
        } else {
            worldSpace = apSelf->GetWorldspace();
            x = CellCoord(apSelf->location.x);
            y = CellCoord(apSelf->location.y);
        }
        if (worldSpace) {
            tes_2->PreloadWorld(worldSpace, x, y, false);
        } else {
            GameScript::LogFormError((const TESForm*)apSelf, "Could not find a valid worldspace to preload.", apVM, auiStackID, BSScript::ErrorLogger::kError);
        }
    } else {
        BSScript::Internal::CachedErrorMessageImpl<const char*> error(str_PreloadTargetArea_called_for_exterior_wh);
        apVM->ReportError(error, auiStackID, BSScript::ErrorLogger::kError);
    }
}
}
}
