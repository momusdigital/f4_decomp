// Functions of Havok/physics/physics/dynamics/world/commands/hknpInternalCommands in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <stdint.h>
#include "shared/hknpConstraintIdDiscriminant.h"
#include "hknpCollisionTypes.h"
#include "fields/hknpAddContactConstraintRangeCommand.h"
#include "fields/hknpCellIndexModifiedCommand.h"
#include "types/hkCommand.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpEventType.h"
#include "types/hknpEvent.h"
#include "types/hknpBinaryBodyEvent.h"
#include "types/hknpContactSolverEvent.h"
#include "types/hkSecondaryCommandDispatcher.h"

// @f4 0x141772910  Havok/physics/physics/dynamics/world/commands/hknpInternalCommands.cpp:176
namespace ns_hknpMotionWeldTOICommand_printCommand {
class hknpWorld;


struct hkcdManifold4
{
    char reserved0[0x10];
    hkVector4f m_normal;
    char reserved1[0x20];
    hkVector4f m_pos0;
    hkVector4f m_pos1;
    hkVector4f m_pos2;
    hkVector4f m_pos3;
};

class hknpContactSolverEvent
{
    void* m_vtable;
public:
    void calculateContactPointPositions(hknpWorld* world, hkcdManifold4* manifold) const;
};

class hknpMotionWeldTOICommand : public hknpContactSolverEvent
{
public:
    unsigned int m_bodyIds[2];
    void printCommand(hknpWorld* world, hkOstream& out) const;
};

extern "C" void hknpContactSolverEvent_calculateContactPointPositions(const hknpMotionWeldTOICommand* self, hknpWorld* world, hkcdManifold4* manifold);
extern "C" hkOstream* hkOstream_operator_shl_char_2(hkOstream* stream, const char* text);
extern "C" hkOstream* hkOstream_operator_shl_uint(hkOstream* stream, unsigned int value);
extern "C" hkOstream* hkOstream_operator_shl_hkVector4f(hkOstream* stream, const hkVector4f& value);
extern "C" char str_empty_14;

void hknpMotionWeldTOICommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    hkcdManifold4 manifold;
    hknpContactSolverEvent_calculateContactPointPositions(this, world, &manifold);

    unsigned int id1 = m_bodyIds[1];
    unsigned int id0 = m_bodyIds[0];

    hkOstream* stream = &out;
    stream = hkOstream_operator_shl_char_2(stream, "hknpMotionWeldTOICommand bodyIds=");
    stream = hkOstream_operator_shl_uint(stream, id0);
    stream = hkOstream_operator_shl_char_2(stream, &str_empty_14);
    stream = hkOstream_operator_shl_uint(stream, id1);
    stream = hkOstream_operator_shl_char_2(stream, " normal=");
    stream = hkOstream_operator_shl_hkVector4f(stream, manifold.m_normal);
    stream = hkOstream_operator_shl_char_2(stream, " pos0=");
    stream = hkOstream_operator_shl_hkVector4f(stream, manifold.m_pos0);
    stream = hkOstream_operator_shl_char_2(stream, " pos1=");
    stream = hkOstream_operator_shl_hkVector4f(stream, manifold.m_pos1);
    stream = hkOstream_operator_shl_char_2(stream, " pos2=");
    stream = hkOstream_operator_shl_hkVector4f(stream, manifold.m_pos2);
    stream = hkOstream_operator_shl_char_2(stream, " pos3=");
    stream = hkOstream_operator_shl_hkVector4f(stream, manifold.m_pos3);
}
}   // namespace ns_hknpMotionWeldTOICommand_printCommand

// @f4 0x141772a20  Havok/physics/physics/dynamics/world/commands/hknpInternalCommands.cpp:189
namespace ns_hknpAddContactConstraintRangeCommand_printCommand {
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hknpAddContactConstraintRangeCommand_printCommand(int64_t self,uint64_t world,uint64_t out)
{
  uint32_t bodyId_m_value;
  uint64_t value2;

  bodyId_m_value = ((fields::hknpAddContactConstraintRangeCommand *)self)->m_bodyId_m_value;
  value2 = hkOstream_operator_shl_char_2((uint64_t)(out), (uint64_t)("hknpAddContactConstraintRangeCommand idA="));
  hkOstream_operator_shl_uint((uint64_t)(value2), (uint64_t)(bodyId_m_value));
  return;
}
}   // namespace ns_hknpAddContactConstraintRangeCommand_printCommand

// @f4 0x141773040  Havok/physics/physics/dynamics/world/commands/hknpInternalCommands.cpp:195
namespace ns_hknpInternalCommandProcessor_print {



// src: PDB 1.10.155 (class, base, the constructor and its parameter names, the member, the nested enumeration and its
// enumerators, the size, 0xc)
class hknpInternalCommand : public hkCommand
{
public:
    enum SecondaryType
    {
        CMD_CELL_INDEX_MODIFIED = 0,
        CMD_ATOM_SOLVER_FORCE_CLIPPED = 1,
        CMD_VALIDATE_TRIGGER_EVENT = 2,
        CMD_MOTION_WELD_TOI = 3,
        CMD_ADD_CONSTRAINT_RANGE = 4,
        CMD_EMPTY = 5
    };

    hknpInternalCommand(hknpBodyId bodyId, unsigned short subType, int sizeInBytes);

    hknpBodyId m_bodyId; // 0x8
};

class hknpWorld;
class hknpSolverData;

// src: PDB 1.10.155 (struct, base, the constructor and its parameter names, the members, the size, 0x10)
struct hknpCellIndexModifiedCommand : hknpInternalCommand
{
    hknpCellIndexModifiedCommand(hknpBodyId id, unsigned char oldIndex, unsigned char newIndex);

    void printCommand(hknpWorld* world, hkOstream& out) const;

    unsigned char m_oldCellIndex; // 0xc
    unsigned char m_newCellIndex; // 0xd
};

// src: PDB 1.10.155 (struct, base, the constructor and its parameter names, the members, the size, 0x18)
struct hknpAtomSolverForceClippedCommand : hknpInternalCommand
{
    hknpAtomSolverForceClippedCommand(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> constraintId,
                                      int atomIndex, const hkSimdFloat32& impulseFactor);

    void printCommand(hknpWorld* world, hkOstream& out) const;

    float m_impulseFactor; // 0xc
    hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> m_constraintId; // 0x10
    int m_atomIndex;                                                                // 0x14
};

// src: PDB 1.10.155 (struct, base, the constructor and its parameter name, the size, 0xc)
struct hknpEmptyInternalCommand : hknpInternalCommand
{
    void printCommand(hknpWorld* world, hkOstream& stream) const;
};




class hknpContactJacobian;

// src: PDB 1.10.155 (struct, the nested enumeration and its enumerators)
namespace hknpContactSolverType
{
    enum Enum
    {
        STREAM = 0,
        MX = 1,
        NUM_TYPES = 2
    };
}


// src: PDB 1.10.155 (struct, base, the constructor and its parameter names, the size, 0x20)
struct hknpValidateTriggerEventCommand : hknpContactSolverEvent
{
    hknpValidateTriggerEventCommand(hknpBodyId idA, hknpBodyId idB);

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

// src: PDB 1.10.155 (struct, base, the constructor and its parameter names, the size, 0x20)
struct hknpMotionWeldTOICommand : hknpContactSolverEvent
{
    hknpMotionWeldTOICommand(hknpBodyId idA, hknpBodyId idB);

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

// src: PDB 1.10.155 (namespace, struct, class, members, the constructors and their parameter names, the size, 0x10)
namespace hkBlockStreamBase
{
    struct Block;

    // src: PDB 1.10.155 (class, members, the constructor, the size, 0x10)
    class Range
    {
    public:
        Range();

        Block* m_startBlock;              // 0x0
        unsigned short m_startByteLocation; // 0x8
        unsigned short m_startBlockNumElements; // 0xa
        int m_numElements;                // 0xc
    };

    // src: PDB 1.10.155 (class, base, the constructor, the size, 0x20, the gap named by its offset)
    class LinkedRange : public Range
    {
    public:
        LinkedRange();

        unsigned char unknown010[0x10]; // 0x10
    };
}

// src: PDB 1.10.155 (class, base, the constructor and its parameter name, the size, 0x30, the gap named by its offset)
class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
public:
    hknpCsJacRange(unsigned char solverId);

    unsigned char unknown020[0x10]; // 0x20
};

// src: PDB 1.10.155 (class, base, the constructor and its parameter name, the size, 0x40, the gap named by its offset)
class hknpCsJacAndTempsRange : public hknpCsJacRange
{
public:
    hknpCsJacAndTempsRange(unsigned char solverId);

    unsigned char unknown030[0x10]; // 0x30
};

class hknpCsContactJacGrid;

// src: PDB 1.10.155 (class, base, the constructor, the size, 0x50, the gap named by its offset)
class hknpCsContactJacRange : public hknpCsJacAndTempsRange
{
public:
    hknpCsContactJacRange();

    unsigned char unknown040[0x10]; // 0x40
};

// src: PDB 1.10.155 (struct, base, the constructor and its parameter name, the members, the size, 0x70)
struct hknpAddContactConstraintRangeCommand : hknpInternalCommand
{
    hknpAddContactConstraintRangeCommand(hknpBodyId idA);

    void printCommand(hknpWorld* world, hkOstream& out) const;

    hknpCsContactJacRange m_range; // 0x10
    hknpCsContactJacGrid* m_grid;  // 0x60
    int m_linkIndex;               // 0x68
    unsigned int m_sortKey;        // 0x6c
};


// src: PDB 1.10.155 (class, base, the constructor and its parameter name, the overrides declared, the members, the size, 0x28)
class hknpInternalCommandProcessor : public hkSecondaryCommandDispatcher
{
public:
    hknpInternalCommandProcessor(hknpWorld* world);

    virtual void exec(const hkCommand& command);
    virtual void print(const hkCommand& command, hkOstream& stream) const;

    hknpWorld* m_world;                                     // 0x10
    hknpSolverData* m_solverData;                           // 0x18
    hknpSimulationThreadContext* m_simulationThreadContext; // 0x20
};

// The four printCommand bodies below are written force-inlined: the game inlines them into print, and plain inline
// DIFFERs (measured); the SDK header declaring them is not shipped.
// @f4-second-body 0x1417732e0
__forceinline void hknpCellIndexModifiedCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    out << "CellIndexModifiedCommand Id=" << m_bodyId.value() << " OldCellIndex=" << int(m_oldCellIndex)
        << " NewCellIndex=" << int(m_newCellIndex);
}

// @f4-second-body 0x1417732b0
__forceinline void hknpAtomSolverForceClippedCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    out << "hknpAtomSolverForceClippedCommand factor=" << m_impulseFactor;
}

// @f4-second-body 0x141773370
__forceinline void hknpValidateTriggerEventCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    out << "hknpValidateTriggerEventCommand id[0]=" << m_bodyIds[0].value() << " id[1]=" << m_bodyIds[1].value();
}

// @f4-second-body 0x141773360
__forceinline void hknpEmptyInternalCommand::printCommand(hknpWorld* world, hkOstream& stream) const
{
}

// src: PC_PDB_2019 0x141773040
void hknpInternalCommandProcessor::print(const hkCommand& command, hkOstream& stream) const
{
    switch (command.m_secondaryType)
    {
    case hknpInternalCommand::CMD_CELL_INDEX_MODIFIED:
        static_cast<const hknpCellIndexModifiedCommand&>(command).printCommand(m_world, stream);
        break;
    case hknpInternalCommand::CMD_ATOM_SOLVER_FORCE_CLIPPED:
        static_cast<const hknpAtomSolverForceClippedCommand&>(command).printCommand(m_world, stream);
        break;
    case hknpInternalCommand::CMD_VALIDATE_TRIGGER_EVENT:
        static_cast<const hknpValidateTriggerEventCommand&>(command).printCommand(m_world, stream);
        break;
    case hknpInternalCommand::CMD_MOTION_WELD_TOI:
        static_cast<const hknpMotionWeldTOICommand&>(command).printCommand(m_world, stream);
        break;
    case hknpInternalCommand::CMD_ADD_CONSTRAINT_RANGE:
        static_cast<const hknpAddContactConstraintRangeCommand&>(command).printCommand(m_world, stream);
        break;
    case hknpInternalCommand::CMD_EMPTY:
        static_cast<const hknpEmptyInternalCommand&>(command).printCommand(m_world, stream);
        break;
    case 6:
        static_cast<const hknpEmptyInternalCommand&>(command).printCommand(m_world, stream);
        break;
    case 7:
        static_cast<const hknpEmptyInternalCommand&>(command).printCommand(m_world, stream);
        break;
    case 8:
        static_cast<const hknpEmptyInternalCommand&>(command).printCommand(m_world, stream);
        break;
    }
}
}   // namespace ns_hknpInternalCommandProcessor_print

// @f4 0x1417732b0  Havok/physics/physics/dynamics/world/commands/hknpInternalCommands.cpp:165
namespace ns_hknpAtomSolverForceClippedCommand_printCommand {
class hknpWorld;
void* hkOstream_operator_shl_char_2(void* stream, const char* text);
void hkOstream_operator_shl_float(void* stream, float value);

struct hknpAtomSolverForceClippedCommand {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t m_bodyId;
    float m_impulseFactor;
    void printCommand(hknpWorld* unused, void* stream);
};

void hknpAtomSolverForceClippedCommand::printCommand(hknpWorld* world, void* out)
{
    void* result = hkOstream_operator_shl_char_2(out, "hknpAtomSolverForceClippedCommand factor=");
    hkOstream_operator_shl_float(result, m_impulseFactor);
}
}   // namespace ns_hknpAtomSolverForceClippedCommand_printCommand

// @f4 0x1417732e0  Havok/physics/physics/dynamics/world/commands/hknpInternalCommands.cpp:159
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern uint64_t hkOstream_operator_shl_int(uint64_t, uint64_t);
extern uint64_t hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hknpCellIndexModifiedCommand_printCommand(int64_t self,uint64_t world,uint64_t out)
{
  uint8_t newCellIndex;
  uint8_t oldCellIndex;
  uint32_t bodyId_m_value;
  uint64_t value4;

  bodyId_m_value = ((fields::hknpCellIndexModifiedCommand *)self)->m_bodyId_m_value;
  newCellIndex = ((fields::hknpCellIndexModifiedCommand *)self)->m_newCellIndex;
  oldCellIndex = ((fields::hknpCellIndexModifiedCommand *)self)->m_oldCellIndex;
  value4 = hkOstream_operator_shl_char_2((uint64_t)(out), (uint64_t)("CellIndexModifiedCommand Id="));
  value4 = hkOstream_operator_shl_uint((uint64_t)(value4), (uint64_t)(bodyId_m_value));
  value4 = hkOstream_operator_shl_char_2((uint64_t)(value4), (uint64_t)(" OldCellIndex="));
  value4 = hkOstream_operator_shl_int((uint64_t)(value4), (uint64_t)(oldCellIndex));
  value4 = hkOstream_operator_shl_char_2((uint64_t)(value4), (uint64_t)(" NewCellIndex="));
  hkOstream_operator_shl_int((uint64_t)(value4), (uint64_t)(newCellIndex));
  return;
}

// @f4 0x141773370  Havok/physics/physics/dynamics/world/commands/hknpInternalCommands.cpp:170
class hknpWorld;
extern char str_hknpValidateTriggerEventCommand_id_0[];
extern char str_id_1[];

struct hknpValidateTriggerEventCommand
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t id0;
    uint32_t id1;
    void printCommand(hknpWorld* unused, void* stream) const;
};

void* hkOstream_operator_shl_char_2(void* stream, const char* text);
void* hkOstream_operator_shl_uint(void* stream, uint32_t value);

void hknpValidateTriggerEventCommand::printCommand(hknpWorld* unused, void* stream) const
{
    uint32_t id1 = this->id1;
    uint32_t id0 = this->id0;
    void* result = hkOstream_operator_shl_char_2(stream, str_hknpValidateTriggerEventCommand_id_0);
    result = hkOstream_operator_shl_uint(result, id0);
    result = hkOstream_operator_shl_char_2(result, str_id_1);
    hkOstream_operator_shl_uint(result, id1);
}
