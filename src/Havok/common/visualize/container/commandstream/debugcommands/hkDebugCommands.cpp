// Functions of Havok/common/visualize/container/commandstream/debugcommands/hkDebugCommands in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <new>
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "types/hkCommand.h"

// @f4 0x141769bf0  Havok/common/visualize/container/commandstream/debugcommands/hkDebugCommands.cpp:16
struct LocalizationRecord
{
    uint32_t unk00;
    uint16_t unk04;
    uint16_t unk06;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10[2];
    uint64_t unk20[2];
};

extern void* hkSingleton_hkDebugDisplay_s_instance;
extern uint32_t hkDebugDisplayProcess_m_tag;

void hkDebugDisplay_displayLine(void* table, uint64_t* first, uint64_t* second,
                   uint32_t value, uint32_t flags, uint32_t fallback);

void hkDebugCommandProcessor_exec(void* unused, LocalizationRecord* record)
{
    if (record->unk04 == 0) {
        hkDebugDisplay_displayLine(hkSingleton_hkDebugDisplay_s_instance, record->unk10, record->unk20,
                      record->unk08, 0, hkDebugDisplayProcess_m_tag);
    }
}

// @f4 0x141769c40  Havok/common/visualize/container/commandstream/debugcommands/hkDebugCommands.cpp:41
namespace ns_hkDebugCommandProcessor_print {
// Havok 2014.1 hkColor.h
class hkColor
{
public:
    typedef hkUint32 Argb;
};


class hkSecondaryCommandDispatcher : public hkReferencedObject
{
public:
    virtual ~hkSecondaryCommandDispatcher() {}
    virtual void exec(const hkCommand& command) = 0;
    virtual void print(const hkCommand& command, hkOstream& stream) const {}
};

// Havok 2014.1 hkDebugCommands.h
class hkDebugCommand : public hkCommand
{
public:
    enum
    {
        CMD_DEBUG_LINE,
    };
};

struct hkEmptyDebugCommand : public hkDebugCommand
{
    __forceinline void printCommand(hkOstream& stream) const {}
};

template <int X> struct hkDebugCommandTypeDiscriminator { typedef hkEmptyDebugCommand CommandType; };

struct hkDebugLineCommand : public hkDebugCommand
{
    void printCommand(hkOstream& stream) const;

    hkColor::Argb m_color;
    hkVector4 m_start;
    hkVector4 m_end;
};
template <> struct hkDebugCommandTypeDiscriminator<hkDebugCommand::CMD_DEBUG_LINE> { typedef hkDebugLineCommand CommandType; };

class hkDebugCommandProcessor : public hkSecondaryCommandDispatcher
{
public:
    virtual void exec(const hkCommand& command);
    virtual void print(const hkCommand& command, hkOstream& stream) const;
};

__forceinline void hkDebugLineCommand::printCommand(hkOstream& stream) const
{
    stream << "hkDebugLineCommand Start=" << m_start << " End=" << m_end << " Color=" << m_color;
}

// Prints a debug command by its secondary type.
// src: PC_PDB_2019 0x141769c40
void hkDebugCommandProcessor::print(const hkCommand& command, hkOstream& stream) const
{
    switch (command.m_secondaryType)
    {
        case 0: static_cast<const hkDebugCommandTypeDiscriminator<0>::CommandType&>(command).printCommand(stream); break;
        case 1: static_cast<const hkDebugCommandTypeDiscriminator<1>::CommandType&>(command).printCommand(stream); break;
        case 2: static_cast<const hkDebugCommandTypeDiscriminator<2>::CommandType&>(command).printCommand(stream); break;
        case 3: static_cast<const hkDebugCommandTypeDiscriminator<3>::CommandType&>(command).printCommand(stream); break;
        case 4: static_cast<const hkDebugCommandTypeDiscriminator<4>::CommandType&>(command).printCommand(stream); break;
        case 5: static_cast<const hkDebugCommandTypeDiscriminator<5>::CommandType&>(command).printCommand(stream); break;
        case 6: static_cast<const hkDebugCommandTypeDiscriminator<6>::CommandType&>(command).printCommand(stream); break;
        case 7: static_cast<const hkDebugCommandTypeDiscriminator<7>::CommandType&>(command).printCommand(stream); break;
        case 8: static_cast<const hkDebugCommandTypeDiscriminator<8>::CommandType&>(command).printCommand(stream); break;
    }
}
}   // namespace ns_hkDebugCommandProcessor_print

// @f4 0x141769d30  Havok/common/visualize/container/commandstream/debugcommands/hkDebugCommands.cpp:33
namespace ns_hkDebugLineCommand_printCommand {


struct hkDebugCommand {
    uint64_t m_pad;
};

struct hkDebugLineCommand : hkDebugCommand {
    unsigned int m_color;
    uint32_t m_pad0C;
    hkVector4f m_start;
    hkVector4f m_end;

    void printCommand(hkOstream& out) const;
};

// src: PC_PDB_2019 0x141769d30
void hkDebugLineCommand::printCommand(hkOstream& out) const {
    out << "hkDebugLineCommand Start=" << m_start << " End=" << m_end << " Color=" << m_color;
}
}   // namespace ns_hkDebugLineCommand_printCommand
