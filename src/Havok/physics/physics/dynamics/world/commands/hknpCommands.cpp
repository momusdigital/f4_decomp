// Functions of Havok/physics/physics/dynamics/world/commands/hknpCommands in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <new>
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <xmmintrin.h>
#include "shared/hknpApiCommand.h"
#include "hknpCollisionTypes.h"
#include "fields/hknpAttachBodyCommand.h"
#include "fields/hknpDestroyBodyCommand.h"
#include "fields/hknpEnableBodyDeactivationCommand.h"
#include "fields/hknpRebuildBodyCollisionCachesCommand.h"
#include "fields/hknpRemoveBodyCommand.h"
#include "fields/hknpReserved1VelocityCommand.h"
#include "fields/hknpReserved2VelocityCommand.h"
#include "fields/hknpReserved3VelocityCommand.h"
#include "fields/hknpReserved4VelocityCommand.h"
#include "fields/hknpReserved5VelocityCommand.h"
#include "fields/hknpReserved6VelocityCommand.h"
#include "fields/hknpReserved7VelocityCommand.h"
#include "fields/hknpReserved8VelocityCommand.h"
#include "fields/hknpReserved9VelocityCommand.h"
#include "fields/hknpSetBodyCollisionFilterInfoCommand.h"
#include "fields/hknpSetBodyMotionCommand.h"
#include "fields/hknpSetBodyShapeCommand.h"
#include "fields/hknpUpdateBodyCollisionCachesCommand.h"
#include "types/hkCommand.h"

// @f4 0x14176fd80  Havok/physics/physics/dynamics/world/commands/hknpCommands.cpp:44
namespace ns_hknpApiCommandProcessor_print {
struct Command
{
    uint32_t header; // +0x0
    uint16_t type; // +0x4
    uint32_t id; // +0x8
};

struct MotionCommand : Command
{
    uint32_t motionId; // +0xc
};

struct AddCommand : Command
{
    int additionMode; // +0xc
    char additionFlags; // +0x10
    hkBool lastAdded; // +0x11
};

struct DetachCommand : Command
{
    int updateMode; // +0xc
};

struct TransformCommand : Command
{
    int activation; // +0xc
    hkTransformf transform; // +0x10
};

struct OrientationCommand : Command
{
    int pivot; // +0xc
    int orientationActivation; // +0x10
    hkQuaternionf orientation; // +0x20
};

struct VectorCommand : Command
{
    hkVector4f vector; // +0x10
    hkVector4f secondVector; // +0x20
};

struct ReintegrationCommand : Command
{
    float fraction; // +0xc
};

struct MassCommand : Command
{
    float massOrNegativeDensity; // +0xc
};

struct LookAheadCommand : Command
{
    float distance; // +0xc
};

struct AttachCommand : Command
{
    int compoundId; // +0xc
    int inertia; // +0x10
};

struct ShapeCommand : Command
{
    uint32_t reservedc; // +0xc
    int shape; // +0x10
};

struct PropertiesCommand : Command
{
    uint16_t propertiesId; // +0xc
};

struct MaterialCommand : Command
{
    uint16_t materialId; // +0xc
    char materialCacheBehavior; // +0xe
};

struct QualityCommand : Command
{
    char qualityId; // +0xc
    char qualityCacheBehavior; // +0xd
};

struct ToggleCommand : Command
{
    hkBool enabled; // +0xc
};

struct FilterCommand : Command
{
    uint32_t filterInfo; // +0xc
};

struct FlagsCommand : Command
{
    uint8_t enableFlags; // +0xc
    uint32_t flags; // +0x10
};

struct MaterialValueCommand : Command
{
    uint16_t targetMaterial; // +0xc
    hkHalf halfValue; // +0xe
};

hkOstream* hkOstream_operator_shl_uint(hkOstream*, uint32_t);
hkOstream* hkOstream_operator_shl_int(hkOstream*, int);
hkOstream* hkOstream_operator_shl_hkBool(hkOstream*, hkBool);
hkOstream* hkOstream_operator_shl_char(hkOstream*, char);
hkOstream* hkOstream_operator_shl_ushort(hkOstream*, uint16_t);
hkOstream* hkOstream_operator_shl_float(hkOstream*, float);
hkOstream* hkOstream_operator_shl_hkVector4f(hkOstream*, const hkVector4f&);
hkOstream* hkOstream_operator_shl_hkTransformf(hkOstream*, const hkTransformf&);
hkOstream* hkOstream_operator_shl_hkQuaternionf(hkOstream*, const hkQuaternionf&);
hkOstream* hkOstream_operator_shl_char_2(hkOstream*, const char*);

class hknpApiCommandProcessor
{
public:
    void print(const Command& command, hkOstream& stream) const;
};

void hknpApiCommandProcessor::print(const Command& command, hkOstream& stream) const
{
    switch (command.type)
    {
    case 0:
    {
        uint32_t motion = reinterpret_cast<const MotionCommand&>(command).motionId;
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "createBody Id="), bodyId), " motionId="), motion);
        break;
    }
    case 1:
    {
        char flags = reinterpret_cast<const AddCommand&>(command).additionFlags;
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_hkBool(hkOstream_operator_shl_char_2(hkOstream_operator_shl_char(hkOstream_operator_shl_char_2(hkOstream_operator_shl_int(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "addBody Id="), bodyId), " additionMode="), reinterpret_cast<const AddCommand&>(command).additionMode), " additionFlags="), flags), " isLastInBatch="), reinterpret_cast<const AddCommand&>(command).lastAdded);
        break;
    }
    case 2:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "destroyBody Id="), bodyId);
        break;
    }
    case 3:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_hkBool(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "removeBody Id="), bodyId), " isLastInBatch="), reinterpret_cast<const ToggleCommand&>(command).enabled);
        break;
    }
    case 4:
    {
        uint32_t compound = reinterpret_cast<const AttachCommand&>(command).compoundId;
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_int(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "atachBody Id="), bodyId), " to "), compound), " updateInertia="), reinterpret_cast<const AttachCommand&>(command).inertia);
        break;
    }
    case 5:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_int(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "detachBody Id="), bodyId), " updateInertia="), reinterpret_cast<const DetachCommand&>(command).updateMode);
        break;
    }
    case 6:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_int(hkOstream_operator_shl_char_2(hkOstream_operator_shl_hkTransformf(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "setBodyTransform Id="), bodyId), " transform="), reinterpret_cast<const TransformCommand&>(command).transform), " activationBehavior="), reinterpret_cast<const TransformCommand&>(command).activation);
        break;
    }
    case 7:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_int(hkOstream_operator_shl_char_2(hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "setBodyPosition Id="), bodyId), " position="), reinterpret_cast<const VectorCommand&>(command).vector), " activationBehavior="), reinterpret_cast<const TransformCommand&>(command).activation);
        break;
    }
    case 8:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_int(hkOstream_operator_shl_char_2(hkOstream_operator_shl_int(hkOstream_operator_shl_char_2(hkOstream_operator_shl_hkQuaternionf(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "setBodyOrientation Id="), bodyId), " orientation="), reinterpret_cast<const OrientationCommand&>(command).orientation), " pivot="), reinterpret_cast<const OrientationCommand&>(command).pivot), " activationBehavior="), reinterpret_cast<const OrientationCommand&>(command).orientationActivation);
        break;
    }
    case 9:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_char_2(hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "setBodyVelocity Id="), bodyId), " linearVelocity="), reinterpret_cast<const VectorCommand&>(command).vector), " angularVelocity="), reinterpret_cast<const VectorCommand&>(command).secondVector);
        break;
    }
    case 10:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "setBodyLinearVelocity Id="), bodyId), " linearVelocity="), reinterpret_cast<const VectorCommand&>(command).vector);
        break;
    }
    case 11:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "setBodyAngularVelocity Id="), bodyId), " angularVelocity="), reinterpret_cast<const VectorCommand&>(command).vector);
        break;
    }
    case 12:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "applyLinearImpulse Id="), bodyId), " impulse="), reinterpret_cast<const VectorCommand&>(command).vector);
        break;
    }
    case 13:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "applyAngularImpulse Id="), bodyId), " impulse="), reinterpret_cast<const VectorCommand&>(command).vector);
        break;
    }
    case 14:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_char_2(hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "applyPointImpulse Id="), bodyId), " impulse="), reinterpret_cast<const VectorCommand&>(command).vector), " position="), reinterpret_cast<const VectorCommand&>(command).secondVector);
        break;
    }
    case 15:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_char_2(hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "setPointVelocity Id="), bodyId), " velocity="), reinterpret_cast<const VectorCommand&>(command).vector), " position="), reinterpret_cast<const VectorCommand&>(command).secondVector);
        break;
    }
    case 16:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_float(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "reintegrateBody Id="), bodyId), " t="), reinterpret_cast<const ReintegrationCommand&>(command).fraction);
        break;
    }
    case 17:
    {
        uint32_t motion = reinterpret_cast<const MotionCommand&>(command).motionId;
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "setBodyMotion Id="), bodyId), " motionId="), motion);
        break;
    }
    case 18:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_float(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "setBodyMass Id="), bodyId), " massOrNegativeDensity="), reinterpret_cast<const MassCommand&>(command).massOrNegativeDensity);
        break;
    }
    case 19:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "setBodyCenterOfMass Id="), bodyId), " com="), reinterpret_cast<const VectorCommand&>(command).vector);
        break;
    }
    case 20:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_int(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "setBodyShape Id="), bodyId), " shape="), reinterpret_cast<const ShapeCommand&>(command).shape);
        break;
    }
    case 21:
    {
        uint16_t properties = reinterpret_cast<const PropertiesCommand&>(command).propertiesId;
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_ushort(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "setBodyMotionProperties Id="), bodyId), " propertiesId="), properties);
        break;
    }
    case 22:
    {
        uint16_t material = reinterpret_cast<const MaterialCommand&>(command).materialId;
        uint32_t bodyId = command.id;
        char behavior = reinterpret_cast<const MaterialCommand&>(command).materialCacheBehavior;
        hkOstream_operator_shl_char(hkOstream_operator_shl_char_2(hkOstream_operator_shl_ushort(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "setBodyMaterial Id="), bodyId), " materialId="), material), " cacheBehavior="), behavior);
        break;
    }
    case 23:
    {
        char quality = reinterpret_cast<const QualityCommand&>(command).qualityId;
        uint32_t bodyId = command.id;
        hkOstream* out = hkOstream_operator_shl_char(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "setBodyQuality Id="), bodyId), " qualityId="), quality);
        char behavior = reinterpret_cast<const QualityCommand&>(command).qualityCacheBehavior;
        hkOstream_operator_shl_char(hkOstream_operator_shl_char_2(out, " cacheBehavior="), behavior);
        break;
    }
    case 24:
    {
        uint32_t bodyId = command.id;
        if (static_cast<bool>(reinterpret_cast<const ToggleCommand&>(command).enabled))
            hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "activateBody Id="), bodyId);
        else
            hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "deactivateBody Id="), bodyId);
        break;
    }
    case 25:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "setBodyCollisionFilterInfo Id="), bodyId), " filterInfo="), reinterpret_cast<const FilterCommand&>(command).filterInfo);
        break;
    }
    case 26:
    {
        bool enable = reinterpret_cast<const FlagsCommand&>(command).enableFlags != 0;
        uint32_t bodyId = command.id;
        const char* action = enable ? "enable" : "disable";
        hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "updateBodyFlagsCommand Id="), bodyId), action), " flags="), reinterpret_cast<const FlagsCommand&>(command).flags);
        break;
    }
    case 27:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "rebuildBodyCollisionCaches Id="), bodyId);
        break;
    }
    case 28:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "updateBodyCollisionCaches Id="), bodyId);
        break;
    }
    case 29:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_hkBool(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "enableBodyDeactivationCommand Id="), bodyId), "value="), reinterpret_cast<const ToggleCommand&>(command).enabled);
        break;
    }
    case 30:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_char_2(hkOstream_operator_shl_float(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "setBodyCollisionLookAheadDistance Id="), bodyId), " distance="), reinterpret_cast<const LookAheadCommand&>(command).distance), " tempExpansionVelocity="), reinterpret_cast<const VectorCommand&>(command).vector);
        break;
    }
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "Reserved "), bodyId);
        break;
    }
    case 40:
        hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_char_2(&stream, "setGravity "), reinterpret_cast<const VectorCommand&>(command).vector);
        break;
    case 41:
    {
        float value = reinterpret_cast<const MaterialValueCommand&>(command).halfValue.getFloat32();
        uint16_t material = reinterpret_cast<const MaterialValueCommand&>(command).targetMaterial;
        hkOstream_operator_shl_float(hkOstream_operator_shl_char_2(hkOstream_operator_shl_ushort(hkOstream_operator_shl_char_2(&stream, "setMaterialFriction Id="), material), " dynamicFriction="), value);
        break;
    }
    case 42:
    {
        float value = reinterpret_cast<const MaterialValueCommand&>(command).halfValue.getFloat32();
        uint16_t material = reinterpret_cast<const MaterialValueCommand&>(command).targetMaterial;
        hkOstream_operator_shl_float(hkOstream_operator_shl_char_2(hkOstream_operator_shl_ushort(hkOstream_operator_shl_char_2(&stream, "setMaterialRestitution Id="), material), " restitution="), value);
        break;
    }
    case 43:
    case 44:
    case 45:
    case 46:
    case 47:
    case 48:
    case 49:
    case 50:
        break;
    default:
        return;
    }
}
}   // namespace ns_hknpApiCommandProcessor_print

// @f4 0x1417706c0  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:23
namespace ns_hknpAddBodyCommand_executeCommand {


class hknpActivationBehavior
{
public:
	enum Enum
	{
		ACTIVATE = 0,
		DONT_ACTIVATE = 1
	};
};


class hknpWorld
{
public:
	enum PivotLocation
	{
		PIVOT_CENTER = 0,
		PIVOT_CORNER = 1
	};

	enum AdditionMode
	{
		ADD_MODE_NORMAL = 0,
		ADD_MODE_LAST = 1
	};

	enum AdditionFlagsEnum
	{
		ADD_FLAG_NONE = 0
	};

	void setBodyOrientation(hknpBodyId bodyId, const hkQuaternionf& orientation, PivotLocation pivot, hknpActivationBehavior::Enum activation);
	void addBodies(const hknpBodyId* bodies, int numBodies, AdditionMode mode, hkFlags<AdditionFlagsEnum, unsigned char> flags);
};

class hknpAddBodyCommand
{
public:
	void executeCommand(hknpWorld* world) const;

private:
	unsigned __int64 m_commandHeader;
	hknpBodyId m_bodyId;
	hknpWorld::AdditionMode m_additionMode;
	hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char> m_additionFlags;
	bool m_isLastInBatch;
};

// src: PC_PDB_2019 0x1417706c0
void hknpAddBodyCommand::executeCommand(hknpWorld* world) const
{
	world->addBodies(&m_bodyId, 1, m_additionMode, m_additionFlags);
}
}   // namespace ns_hknpAddBodyCommand_executeCommand

// @f4 0x141770750  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:38
namespace ns_hknpAttachBodyCommand_executeCommand {
// hknpAttachBodyCommand: body id at +0x0c, update flag at +0x10, and an
// address-taken payload word at +0x08.
struct hknpAttachBodyCommand {
    unsigned long long pad00;   // +0x00
    unsigned int m_bodyId_m_value;       // +0x08
    int m_compoundBodyId;       // +0x0c
    int m_updateInertia;        // +0x10
};

struct hknpWorld {
    unsigned long long opaque;
};

extern void hknpWorld_attachBodies(hknpWorld* world, int bodyId, unsigned long long* payload,
                          int one, int updateInertia);

// src: PC_PDB_2019 0x141770750
void hknpAttachBodyCommand_executeCommand(const hknpAttachBodyCommand* self, hknpWorld* world)
{
    hknpWorld_attachBodies(world, self->m_compoundBodyId,
                  (unsigned long long*)&self->m_bodyId_m_value, 1, self->m_updateInertia);
}
}   // namespace ns_hknpAttachBodyCommand_executeCommand

// @f4 0x141770a00  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:58
namespace ns_hknpSetBodyOrientationCommand_executeCommand {


class hknpActivationBehavior
{
public:
	enum Enum
	{
		ACTIVATE = 0,
		DONT_ACTIVATE = 1
	};
};


class hknpWorld
{
public:
	enum PivotLocation
	{
		PIVOT_CENTER = 0,
		PIVOT_CORNER = 1
	};

	enum AdditionMode
	{
		ADD_MODE_NORMAL = 0,
		ADD_MODE_LAST = 1
	};

	enum AdditionFlagsEnum
	{
		ADD_FLAG_NONE = 0
	};

	void setBodyOrientation(hknpBodyId bodyId, const hkQuaternionf& orientation, PivotLocation pivot, hknpActivationBehavior::Enum activation);
	void addBodies(const hknpBodyId* bodies, int numBodies, AdditionMode mode, hkFlags<AdditionFlagsEnum, unsigned char> flags);
};

class hknpSetBodyOrientationCommand
{
public:
	void executeCommand(hknpWorld* world) const;

private:
	unsigned __int64 m_commandHeader;
	hknpBodyId m_bodyId;
	hknpWorld::PivotLocation m_pivot;
	hknpActivationBehavior::Enum m_activationBehavior;
	unsigned int m_reserved[3];
	hkQuaternionf m_orientation;
};

// src: PC_PDB_2019 0x141770a00
void hknpSetBodyOrientationCommand::executeCommand(hknpWorld* world) const
{
	world->setBodyOrientation(m_bodyId, m_orientation, m_pivot, m_activationBehavior);
}
}   // namespace ns_hknpSetBodyOrientationCommand_executeCommand

// @f4 0x141770cc0  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:372
namespace ns_hknpActivateBodyCommand_printCommand {
class hknpWorld;
extern const char str_activateBody_Id[];
extern const char str_deactivateBody_Id[];

void* hkOstream_operator_shl_char_2(void* logger, const char* message);
void hkOstream_operator_shl_uint(void* stream, int id);

struct hknpActivateBodyCommand {
    uint64_t unk00;
    int m_bodyId;
    uint8_t m_active;
    void printCommand(hknpWorld* unusedArg, void* logger) const;
};

void hknpActivateBodyCommand::printCommand(hknpWorld* world, void* out) const
{
    int id = m_bodyId;
    void* stream;

    if (m_active)
        stream = hkOstream_operator_shl_char_2(out, str_activateBody_Id);
    else
        stream = hkOstream_operator_shl_char_2(out, str_deactivateBody_Id);

    hkOstream_operator_shl_uint(stream, id);
}
}   // namespace ns_hknpActivateBodyCommand_printCommand

// @f4 0x141770d00  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:262
namespace ns_hknpAddBodyCommand_printCommand {
// hknpAddBodyCommand::printCommand
// src: PC_PDB_2019 0x141770d00 (Havok/Physics/Physics/Dynamics/World/Commands/hknpCommands.cpp)




class hknpWorld
{
public:
    enum AdditionMode { };          // values not needed here
    enum AdditionFlagsEnum { };
};



struct hknpApiCommand : public hkCommand
{
    hknpBodyId m_bodyId;   // 08
};

struct hknpAddBodyCommand : public hknpApiCommand
{
    void printCommand(hknpWorld* world, hkOstream& out) const;

    hknpWorld::AdditionMode m_additionMode;                                  // 0c
    hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char> m_additionFlags;    // 10
    hkBool m_isLastInBatch;                                                  // 11
};

void hknpAddBodyCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    out << "addBody Id=" << m_bodyId.value() << " additionMode=" << m_additionMode << " additionFlags=" << (char)m_additionFlags.get()
        << " isLastInBatch=" << m_isLastInBatch;
}
}   // namespace ns_hknpAddBodyCommand_printCommand

// @f4 0x141770da0  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:322
namespace ns_hknpApplyAngularImpulseCommand_printCommand {
struct hkOstream;

hkOstream* hkOstream_operator_shl_char_2(hkOstream* out, const char* text);       // hkOstream::operator<< (a string)
hkOstream* hkOstream_operator_shl_uint(hkOstream* out, int value);              // hkOstream::operator<< (a number)
hkOstream* hkOstream_operator_shl_hkVector4f(hkOstream* out, const __m128* vector);   // hkOstream::operator<< (an hkVector4f)

struct hknpApplyAngularImpulseCommand {
    char unk00[8];
    int m_bodyId;       // 08
    char unk0c[4];
    __m128 m_impulse;   // 10
    void printCommand(void* world, hkOstream* out) const;
};

// src: PC_PDB_2019 0x141770da0 (hknpApplyAngularImpulseCommand::printCommand); the text is the strings in the function.
// Prints the command: its name, the body id and the vector.
void hknpApplyAngularImpulseCommand::printCommand(void* world, hkOstream* out) const
{
    int id = m_bodyId;
    const __m128* vector = &m_impulse;
    hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(out, "applyAngularImpulse Id="), id), " impulse="), vector);
}
}   // namespace ns_hknpApplyAngularImpulseCommand_printCommand

// @f4 0x141770df0  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:317
namespace ns_hknpApplyLinearImpulseCommand_printCommand {
class hknpWorld;

class hkOstream
{
public:
    hkOstream& operator<<(const char* s);
    hkOstream& operator<<(unsigned int i);
    hkOstream& operator<<(const hkVector4f& v);
};

struct hknpApiCommand
{
    uint8_t m_header[8];
    uint32_t m_bodyId;
    uint32_t m_pad;
};

struct hknpApplyLinearImpulseCommand : hknpApiCommand
{
    void printCommand(hknpWorld* world, hkOstream& out) const;
    hkVector4f m_impulse;
};

// src: PC_PDB_2019 0x141770df0
void hknpApplyLinearImpulseCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    unsigned int id = m_bodyId;
    const hkVector4f& impulse = m_impulse;
    out << "applyLinearImpulse Id=" << id << " impulse=" << impulse;
}
}   // namespace ns_hknpApplyLinearImpulseCommand_printCommand

// @f4 0x141770e40  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:327
namespace ns_hknpApplyPointImpulseCommand_printCommand {
class hknpWorld;

__declspec(align(16)) class hkVector4f
{
public:
    float m_quad[4];
};

class hkOstream
{
public:
    hkOstream& operator<<(const char* str);
    hkOstream& operator<<(unsigned int val);
    hkOstream& operator<<(const hkVector4f& vec);
};

struct hknpApplyPointImpulseCommand : public hknpApiCommand
{
    uint32_t m_bodyId;
    hkVector4f m_impulse;
    hkVector4f m_position;

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

// src: PC_PDB_2019 0x141770e40
void hknpApplyPointImpulseCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    const uint32_t id = m_bodyId;
    const hkVector4f& pos = m_position;
    const hkVector4f& imp = m_impulse;
    out << "applyPointImpulse Id=" << id << " impulse=" << imp << " position=" << pos;
}
}   // namespace ns_hknpApplyPointImpulseCommand_printCommand

// @f4 0x141770ec0  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:277
namespace ns_hknpAttachBodyCommand_printCommand {
extern uint8_t str_to[];
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_int(uint64_t, uint64_t);
extern uint64_t hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hknpAttachBodyCommand_printCommand(int64_t self,uint64_t world,uint64_t out)
{
  uint32_t compoundBodyId_m_value;
  uint32_t bodyId_m_value;
  uint64_t value3;

  compoundBodyId_m_value = ((fields::hknpAttachBodyCommand *)self)->m_compoundBodyId_m_value;
  bodyId_m_value = ((fields::hknpAttachBodyCommand *)self)->m_bodyId_m_value;
  value3 = hkOstream_operator_shl_char_2((uint64_t)(out), (uint64_t)("atachBody Id="));
  value3 = hkOstream_operator_shl_uint((uint64_t)(value3), (uint64_t)(bodyId_m_value));
  value3 = hkOstream_operator_shl_char_2((uint64_t)(value3), (uint64_t)(str_to));
  value3 = hkOstream_operator_shl_uint((uint64_t)(value3), (uint64_t)(compoundBodyId_m_value));
  value3 = hkOstream_operator_shl_char_2((uint64_t)(value3), (uint64_t)(" updateInertia="));
  hkOstream_operator_shl_int((uint64_t)(value3), (uint64_t)(*(uint32_t *)&((fields::hknpAttachBodyCommand *)self)->m_updateInertia));
  return;
}
}   // namespace ns_hknpAttachBodyCommand_printCommand

// @f4 0x141770f40  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:252
namespace ns_hknpCreateBodyCommand_printCommand {
class hknpWorld;
void* hkOstream_operator_shl_char_2(void* stream, const char* text);
void* hkOstream_operator_shl_uint(void* stream, uint32_t value);

struct hknpCreateBodyCommand
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t m_bodyId;
    uint32_t m_motionId;
    void printCommand(hknpWorld* unused, void* stream);
};

void hknpCreateBodyCommand::printCommand(hknpWorld* world, void* out)
{
    uint32_t bodyId = m_motionId;
    uint32_t motionId = m_bodyId;
    void* result = hkOstream_operator_shl_char_2(out, "createBody Id=");
    result = hkOstream_operator_shl_uint(result, motionId);
    result = hkOstream_operator_shl_char_2(result, " motionId=");
    hkOstream_operator_shl_uint(result, bodyId);
}
}   // namespace ns_hknpCreateBodyCommand_printCommand

// @f4 0x141770f90  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:257
namespace ns_hknpDestroyBodyCommand_printCommand {
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hknpDestroyBodyCommand_printCommand(int64_t self,uint64_t world,uint64_t out)
{
  uint32_t bodyId_m_value;
  uint64_t value2;

  bodyId_m_value = ((fields::hknpDestroyBodyCommand *)self)->m_bodyId_m_value;
  value2 = hkOstream_operator_shl_char_2((uint64_t)(out), (uint64_t)("destroyBody Id="));
  hkOstream_operator_shl_uint((uint64_t)(value2), (uint64_t)(bodyId_m_value));
  return;
}
}   // namespace ns_hknpDestroyBodyCommand_printCommand

// @f4 0x141770fc0  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:272
namespace ns_hknpDetachBodyCommand_printCommand {
class hknpWorld;
struct hknpDetachBodyCommand
{
    uint64_t unk00;
    uint32_t m_bodyId;
    uint32_t m_updateInertia;
    void printCommand(hknpWorld* unused, void* stream);
};

void* hkOstream_operator_shl_char_2(void* stream, const char* text);
void* hkOstream_operator_shl_uint(void* stream, uint32_t value);
void hkOstream_operator_shl_int(void* stream, uint32_t value);

void hknpDetachBodyCommand::printCommand(hknpWorld* world, void* out)
{
    uint32_t bodyId = m_bodyId;
    void* result = hkOstream_operator_shl_char_2(out, "detachBody Id=");
    result = hkOstream_operator_shl_uint(result, bodyId);
    result = hkOstream_operator_shl_char_2(result, " updateInertia=");
    hkOstream_operator_shl_int(result, m_updateInertia);
}
}   // namespace ns_hknpDetachBodyCommand_printCommand

// @f4 0x141771020  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:405
namespace ns_hknpEnableBodyDeactivationCommand_printCommand {
extern void hkOstream_operator_shl_hkBool(uint64_t, uint64_t);
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern uint64_t hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hknpEnableBodyDeactivationCommand_printCommand(int64_t self,uint64_t world,uint64_t out)
{
  uint32_t bodyId_m_value;
  uint64_t value2;

  bodyId_m_value = ((fields::hknpEnableBodyDeactivationCommand *)self)->m_bodyId_m_value;
  value2 = hkOstream_operator_shl_char_2((uint64_t)(out), (uint64_t)("enableBodyDeactivationCommand Id="));
  value2 = hkOstream_operator_shl_uint((uint64_t)(value2), (uint64_t)(bodyId_m_value));
  value2 = hkOstream_operator_shl_char_2((uint64_t)(value2), (uint64_t)("value="));
  hkOstream_operator_shl_hkBool((uint64_t)(value2), (uint64_t)(*(uint8_t *)&((fields::hknpEnableBodyDeactivationCommand *)self)->m_enableDeactivation_m_bool));
  return;
}
}   // namespace ns_hknpEnableBodyDeactivationCommand_printCommand

// @f4 0x141771070  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:395
namespace ns_hknpRebuildBodyCollisionCachesCommand_printCommand {
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hknpRebuildBodyCollisionCachesCommand_printCommand(int64_t self,uint64_t world,uint64_t out)
{
  uint32_t bodyId_m_value;
  uint64_t value2;

  bodyId_m_value = ((fields::hknpRebuildBodyCollisionCachesCommand *)self)->m_bodyId_m_value;
  value2 = hkOstream_operator_shl_char_2((uint64_t)(out), (uint64_t)("rebuildBodyCollisionCaches Id="));
  hkOstream_operator_shl_uint((uint64_t)(value2), (uint64_t)(bodyId_m_value));
  return;
}
}   // namespace ns_hknpRebuildBodyCollisionCachesCommand_printCommand

// @f4 0x1417710a0  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:312
namespace ns_hknpReintegrateBodyCommand_printCommand {
class hknpWorld;
extern char str_t[];

void* hkOstream_operator_shl_char_2(void* self, const char* text);
void* hkOstream_operator_shl_uint(void* self, uint32_t value);
void* hkOstream_operator_shl_float(void* self, float value);

struct hknpReintegrateBodyCommand
{
    void* unk00;
    uint32_t m_bodyId;
    float m_t;
    void* printCommand(hknpWorld* unused, void* logger);
};

void* hknpReintegrateBodyCommand::printCommand(hknpWorld* world, void* out)
{
    uint32_t id = m_bodyId;
    void* result = hkOstream_operator_shl_char_2(out, "reintegrateBody Id=");
    result = hkOstream_operator_shl_uint(result, id);
    result = hkOstream_operator_shl_char_2(result, str_t);
    return hkOstream_operator_shl_float(result, m_t);
}
}   // namespace ns_hknpReintegrateBodyCommand_printCommand

// @f4 0x1417710f0  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:267
namespace ns_hknpRemoveBodyCommand_printCommand {
extern void hkOstream_operator_shl_hkBool(uint64_t, uint64_t);
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern uint64_t hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hknpRemoveBodyCommand_printCommand(int64_t self,uint64_t world,uint64_t out)
{
  uint32_t bodyId_m_value;
  uint64_t value2;

  bodyId_m_value = ((fields::hknpRemoveBodyCommand *)self)->m_bodyId_m_value;
  value2 = hkOstream_operator_shl_char_2((uint64_t)(out), (uint64_t)("removeBody Id="));
  value2 = hkOstream_operator_shl_uint((uint64_t)(value2), (uint64_t)(bodyId_m_value));
  value2 = hkOstream_operator_shl_char_2((uint64_t)(value2), (uint64_t)(" isLastInBatch="));
  hkOstream_operator_shl_hkBool((uint64_t)(value2), (uint64_t)(*(uint8_t *)&((fields::hknpRemoveBodyCommand *)self)->m_isLastInBatch_m_bool));
  return;
}
}   // namespace ns_hknpRemoveBodyCommand_printCommand

// @f4 0x141771140  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:430
namespace ns_hknpReserved1VelocityCommand_printCommand {
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hknpReserved1VelocityCommand_printCommand(int64_t self,uint64_t world,uint64_t out)
{
  uint32_t bodyId_m_value;
  uint64_t value2;

  bodyId_m_value = ((fields::hknpReserved1VelocityCommand *)self)->m_bodyId_m_value;
  value2 = hkOstream_operator_shl_char_2((uint64_t)(out), (uint64_t)("Reserved "));
  hkOstream_operator_shl_uint((uint64_t)(value2), (uint64_t)(bodyId_m_value));
  return;
}
}   // namespace ns_hknpReserved1VelocityCommand_printCommand

// @f4 0x141771170  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:435
namespace ns_hknpReserved2VelocityCommand_printCommand {
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hknpReserved2VelocityCommand_printCommand(int64_t self,uint64_t world,uint64_t out)
{
  uint32_t bodyId_m_value;
  uint64_t value2;

  bodyId_m_value = ((fields::hknpReserved2VelocityCommand *)self)->m_bodyId_m_value;
  value2 = hkOstream_operator_shl_char_2((uint64_t)(out), (uint64_t)("Reserved "));
  hkOstream_operator_shl_uint((uint64_t)(value2), (uint64_t)(bodyId_m_value));
  return;
}
}   // namespace ns_hknpReserved2VelocityCommand_printCommand

// @f4 0x1417711a0  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:440
namespace ns_hknpReserved3VelocityCommand_printCommand {
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hknpReserved3VelocityCommand_printCommand(int64_t self,uint64_t world,uint64_t out)
{
  uint32_t bodyId_m_value;
  uint64_t value2;

  bodyId_m_value = ((fields::hknpReserved3VelocityCommand *)self)->m_bodyId_m_value;
  value2 = hkOstream_operator_shl_char_2((uint64_t)(out), (uint64_t)("Reserved "));
  hkOstream_operator_shl_uint((uint64_t)(value2), (uint64_t)(bodyId_m_value));
  return;
}
}   // namespace ns_hknpReserved3VelocityCommand_printCommand

// @f4 0x1417711d0  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:445
namespace ns_hknpReserved4VelocityCommand_printCommand {
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hknpReserved4VelocityCommand_printCommand(int64_t self,uint64_t world,uint64_t out)
{
  uint32_t bodyId_m_value;
  uint64_t value2;

  bodyId_m_value = ((fields::hknpReserved4VelocityCommand *)self)->m_bodyId_m_value;
  value2 = hkOstream_operator_shl_char_2((uint64_t)(out), (uint64_t)("Reserved "));
  hkOstream_operator_shl_uint((uint64_t)(value2), (uint64_t)(bodyId_m_value));
  return;
}
}   // namespace ns_hknpReserved4VelocityCommand_printCommand

// @f4 0x141771200  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:450
namespace ns_hknpReserved5VelocityCommand_printCommand {
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hknpReserved5VelocityCommand_printCommand(int64_t self,uint64_t world,uint64_t out)
{
  uint32_t bodyId_m_value;
  uint64_t value2;

  bodyId_m_value = ((fields::hknpReserved5VelocityCommand *)self)->m_bodyId_m_value;
  value2 = hkOstream_operator_shl_char_2((uint64_t)(out), (uint64_t)("Reserved "));
  hkOstream_operator_shl_uint((uint64_t)(value2), (uint64_t)(bodyId_m_value));
  return;
}
}   // namespace ns_hknpReserved5VelocityCommand_printCommand

// @f4 0x141771230  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:455
namespace ns_hknpReserved6VelocityCommand_printCommand {
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hknpReserved6VelocityCommand_printCommand(int64_t self,uint64_t world,uint64_t out)
{
  uint32_t bodyId_m_value;
  uint64_t value2;

  bodyId_m_value = ((fields::hknpReserved6VelocityCommand *)self)->m_bodyId_m_value;
  value2 = hkOstream_operator_shl_char_2((uint64_t)(out), (uint64_t)("Reserved "));
  hkOstream_operator_shl_uint((uint64_t)(value2), (uint64_t)(bodyId_m_value));
  return;
}
}   // namespace ns_hknpReserved6VelocityCommand_printCommand

// @f4 0x141771260  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:460
namespace ns_hknpReserved7VelocityCommand_printCommand {
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hknpReserved7VelocityCommand_printCommand(int64_t self,uint64_t world,uint64_t out)
{
  uint32_t bodyId_m_value;
  uint64_t value2;

  bodyId_m_value = ((fields::hknpReserved7VelocityCommand *)self)->m_bodyId_m_value;
  value2 = hkOstream_operator_shl_char_2((uint64_t)(out), (uint64_t)("Reserved "));
  hkOstream_operator_shl_uint((uint64_t)(value2), (uint64_t)(bodyId_m_value));
  return;
}
}   // namespace ns_hknpReserved7VelocityCommand_printCommand

// @f4 0x141771290  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:465
namespace ns_hknpReserved8VelocityCommand_printCommand {
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hknpReserved8VelocityCommand_printCommand(int64_t self,uint64_t world,uint64_t out)
{
  uint32_t bodyId_m_value;
  uint64_t value2;

  bodyId_m_value = ((fields::hknpReserved8VelocityCommand *)self)->m_bodyId_m_value;
  value2 = hkOstream_operator_shl_char_2((uint64_t)(out), (uint64_t)("Reserved "));
  hkOstream_operator_shl_uint((uint64_t)(value2), (uint64_t)(bodyId_m_value));
  return;
}
}   // namespace ns_hknpReserved8VelocityCommand_printCommand

// @f4 0x1417712c0  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:470
namespace ns_hknpReserved9VelocityCommand_printCommand {
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hknpReserved9VelocityCommand_printCommand(int64_t self,uint64_t world,uint64_t out)
{
  uint32_t bodyId_m_value;
  uint64_t value2;

  bodyId_m_value = ((fields::hknpReserved9VelocityCommand *)self)->m_bodyId_m_value;
  value2 = hkOstream_operator_shl_char_2((uint64_t)(out), (uint64_t)("Reserved "));
  hkOstream_operator_shl_uint((uint64_t)(value2), (uint64_t)(bodyId_m_value));
  return;
}
}   // namespace ns_hknpReserved9VelocityCommand_printCommand

// @f4 0x1417712f0  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:307
namespace ns_hknpSetBodyAngularVelocityCommand_printCommand {
struct hkOstream;

hkOstream* hkOstream_operator_shl_char_2(hkOstream* out, const char* text);       // hkOstream::operator<< (a string)
hkOstream* hkOstream_operator_shl_uint(hkOstream* out, int value);              // hkOstream::operator<< (a number)
hkOstream* hkOstream_operator_shl_hkVector4f(hkOstream* out, const __m128* vector);   // hkOstream::operator<< (an hkVector4f)

struct hknpSetBodyAngularVelocityCommand {
    char unk00[8];
    int m_bodyId;       // 08
    char unk0c[4];
    __m128 m_angularVelocity;   // 10
    void printCommand(void* world, hkOstream* out) const;
};

// src: PC_PDB_2019 0x1417712f0 (hknpSetBodyAngularVelocityCommand::printCommand); the text is the strings in the function.
// Prints the command: its name, the body id and the vector.
void hknpSetBodyAngularVelocityCommand::printCommand(void* world, hkOstream* out) const
{
    int id = m_bodyId;
    const __m128* vector = &m_angularVelocity;
    hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(out, "setBodyAngularVelocity Id="), id), " angularVelocity="), vector);
}
}   // namespace ns_hknpSetBodyAngularVelocityCommand_printCommand

// @f4 0x141771340  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:347
namespace ns_hknpSetBodyCenterOfMassCommand_printCommand {
struct hkOstream;

hkOstream* hkOstream_operator_shl_char_2(hkOstream* out, const char* text);       // hkOstream::operator<< (a string)
hkOstream* hkOstream_operator_shl_uint(hkOstream* out, int value);              // hkOstream::operator<< (a number)
hkOstream* hkOstream_operator_shl_hkVector4f(hkOstream* out, const __m128* vector);   // hkOstream::operator<< (an hkVector4f)

struct hknpSetBodyCenterOfMassCommand {
    char unk00[8];
    int m_bodyId;       // 08
    char unk0c[4];
    __m128 m_com;   // 10
    void printCommand(void* world, hkOstream* out) const;
};

// src: PC_PDB_2019 0x141771340 (hknpSetBodyCenterOfMassCommand::printCommand); the text is the strings in the function.
// Prints the command: its name, the body id and the vector.
void hknpSetBodyCenterOfMassCommand::printCommand(void* world, hkOstream* out) const
{
    int id = m_bodyId;
    const __m128* vector = &m_com;
    hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(out, "setBodyCenterOfMass Id="), id), " com="), vector);
}
}   // namespace ns_hknpSetBodyCenterOfMassCommand_printCommand

// @f4 0x141771390  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:384
namespace ns_hknpSetBodyCollisionFilterInfoCommand_printCommand {
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern uint64_t hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hknpSetBodyCollisionFilterInfoCommand_printCommand(int64_t self,uint64_t world,uint64_t out)
{
  uint32_t bodyId_m_value;
  uint64_t value2;

  bodyId_m_value = ((fields::hknpSetBodyCollisionFilterInfoCommand *)self)->m_bodyId_m_value;
  value2 = hkOstream_operator_shl_char_2((uint64_t)(out), (uint64_t)("setBodyCollisionFilterInfo Id="));
  value2 = hkOstream_operator_shl_uint((uint64_t)(value2), (uint64_t)(bodyId_m_value));
  value2 = hkOstream_operator_shl_char_2((uint64_t)(value2), (uint64_t)(" filterInfo="));
  hkOstream_operator_shl_uint((uint64_t)(value2), (uint64_t)(((fields::hknpSetBodyCollisionFilterInfoCommand *)self)->m_collisionFilterInfo));
  return;
}
}   // namespace ns_hknpSetBodyCollisionFilterInfoCommand_printCommand

// @f4 0x1417713e0  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:425
namespace ns_hknpSetBodyCollisionLookAheadDistanceCommand_printCommand {
class hknpWorld;

__declspec(align(16)) class hkVector4f
{
public:
    float m_quad[4];
};

class hkOstream
{
public:
    hkOstream& operator<<(const char* str);
    hkOstream& operator<<(unsigned int val);
    hkOstream& operator<<(float val);
    hkOstream& operator<<(const hkVector4f& vec);
};

struct hknpSetBodyCollisionLookAheadDistanceCommand : public hknpApiCommand
{
    uint32_t m_bodyId;
    float m_distance;
    hkVector4f m_tempExpansionVelocity;

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

// src: PC_PDB_2019 0x1417713e0
void hknpSetBodyCollisionLookAheadDistanceCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    const uint32_t id = m_bodyId;
    out << "setBodyCollisionLookAheadDistance Id=" << id << " distance=" << m_distance << " tempExpansionVelocity=" << m_tempExpansionVelocity;
}
}   // namespace ns_hknpSetBodyCollisionLookAheadDistanceCommand_printCommand

// @f4 0x141771460  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:302
namespace ns_hknpSetBodyLinearVelocityCommand_printCommand {
struct hkOstream;

hkOstream* hkOstream_operator_shl_char_2(hkOstream* out, const char* text);       // hkOstream::operator<< (a string)
hkOstream* hkOstream_operator_shl_uint(hkOstream* out, int value);              // hkOstream::operator<< (a number)
hkOstream* hkOstream_operator_shl_hkVector4f(hkOstream* out, const __m128* vector);   // hkOstream::operator<< (an hkVector4f)

struct hknpSetBodyLinearVelocityCommand {
    char unk00[8];
    int m_bodyId;       // 08
    char unk0c[4];
    __m128 m_linearVelocity;   // 10
    void printCommand(void* world, hkOstream* out) const;
};

// src: PC_PDB_2019 0x141771460 (hknpSetBodyLinearVelocityCommand::printCommand); the text is the strings in the function.
// Prints the command: its name, the body id and the vector.
void hknpSetBodyLinearVelocityCommand::printCommand(void* world, hkOstream* out) const
{
    int id = m_bodyId;
    const __m128* vector = &m_linearVelocity;
    hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(out, "setBodyLinearVelocity Id="), id), " linearVelocity="), vector);
}
}   // namespace ns_hknpSetBodyLinearVelocityCommand_printCommand

// @f4 0x1417714b0  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:337
namespace ns_hknpSetBodyMassCommand_printCommand {
class hknpWorld;


struct hknpSetBodyMassCommand : public hknpApiCommand
{
    uint32_t m_bodyId;
    float m_massOrNegativeDensity;

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

// src: PC_PDB_2019 0x1417714b0
void hknpSetBodyMassCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    const uint32_t id = m_bodyId;
    out << "setBodyMass Id=" << id << " massOrNegativeDensity=" << m_massOrNegativeDensity;
}
}   // namespace ns_hknpSetBodyMassCommand_printCommand

// @f4 0x141771500  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:362
namespace ns_hknpSetBodyMaterialCommand_printCommand {
class hknpWorld;


hkOstream& hkOstream_operator_shl_char(hkOstream& out, uint8_t value);
hkOstream& hkOstream_operator_shl_char_2(hkOstream& out, const char* text);
hkOstream& hkOstream_operator_shl_ushort(hkOstream& out, uint16_t value);
hkOstream& hkOstream_operator_shl_uint(hkOstream& out, uint32_t value);

class hknpSetBodyMaterialCommand
{
public:
    uint8_t data[8];
    uint32_t m_material;
    uint16_t m_material_m_value;
    uint8_t m_collisionCacheBehavior;

    // src: PC_PDB_2019 0x141771500
    void printCommand(hknpWorld* world, hkOstream& out) const;
};

void hknpSetBodyMaterialCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    uint16_t materialId = m_material_m_value;
    uint32_t id = m_material;
    uint8_t cacheBehavior = m_collisionCacheBehavior;

    hkOstream& stream = hkOstream_operator_shl_char_2(out, "setBodyMaterial Id=");
    hkOstream& stream2 = hkOstream_operator_shl_uint(stream, id);
    hkOstream& stream3 = hkOstream_operator_shl_char_2(stream2, " materialId=");
    hkOstream& stream4 = hkOstream_operator_shl_ushort(stream3, materialId);
    hkOstream& stream5 = hkOstream_operator_shl_char_2(stream4, " cacheBehavior=");
    hkOstream_operator_shl_char(stream5, cacheBehavior);
}
}   // namespace ns_hknpSetBodyMaterialCommand_printCommand

// @f4 0x141771580  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:342
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern uint64_t hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hknpSetBodyMotionCommand_printCommand(int64_t self,uint64_t world,uint64_t out)
{
  uint32_t motionId_m_value;
  uint32_t bodyId_m_value;
  uint64_t value3;

  motionId_m_value = ((fields::hknpSetBodyMotionCommand *)self)->m_motionId_m_value;
  bodyId_m_value = ((fields::hknpSetBodyMotionCommand *)self)->m_bodyId_m_value;
  value3 = hkOstream_operator_shl_char_2((uint64_t)(out), (uint64_t)("setBodyMotion Id="));
  value3 = hkOstream_operator_shl_uint((uint64_t)(value3), (uint64_t)(bodyId_m_value));
  value3 = hkOstream_operator_shl_char_2((uint64_t)(value3), (uint64_t)(" motionId="));
  hkOstream_operator_shl_uint((uint64_t)(value3), (uint64_t)(motionId_m_value));
  return;
}

// @f4 0x1417715d0  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:357
namespace ns_hknpSetBodyMotionPropertiesCommand_printCommand {
class hknpWorld;
struct hknpSetBodyMotionPropertiesCommand
{
    uint64_t unk00;
    uint32_t m_bodyId;
    uint16_t m_motionProperties;
    void printCommand(hknpWorld* unused, void* stream);
};

void* hkOstream_operator_shl_char_2(void* stream, const char* text);
void* hkOstream_operator_shl_uint(void* stream, uint32_t value);
void hkOstream_operator_shl_ushort(void* stream, uint16_t value);

void hknpSetBodyMotionPropertiesCommand::printCommand(hknpWorld* world, void* out)
{
    uint16_t propertiesId = m_motionProperties;
    uint32_t bodyId = m_bodyId;

    void* result = hkOstream_operator_shl_char_2(out, "setBodyMotionProperties Id=");
    result = hkOstream_operator_shl_uint(result, bodyId);
    result = hkOstream_operator_shl_char_2(result, " propertiesId=");
    hkOstream_operator_shl_ushort(result, propertiesId);
}
}   // namespace ns_hknpSetBodyMotionPropertiesCommand_printCommand

// @f4 0x141771620  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:292
namespace ns_hknpSetBodyOrientationCommand_printCommand {
class hknpWorld;

__declspec(align(16)) class hkQuaternionf
{
public:
    float m_vec[4];
};

class hkOstream
{
public:
    hkOstream& operator<<(const char* str);
    hkOstream& operator<<(unsigned int val);
    hkOstream& operator<<(int val);
    hkOstream& operator<<(const hkQuaternionf& q);
};

struct hknpSetBodyOrientationCommand : public hknpApiCommand
{
    uint32_t m_bodyId;
    int m_pivot;
    int m_activationBehavior;
    hkQuaternionf m_orientation;

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

// src: PC_PDB_2019 0x141771620
void hknpSetBodyOrientationCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    const uint32_t id = m_bodyId;
    out << "setBodyOrientation Id=" << id << " orientation=" << m_orientation << " pivot=" << m_pivot << " activationBehavior=" << m_activationBehavior;
}
}   // namespace ns_hknpSetBodyOrientationCommand_printCommand

// @f4 0x1417716b0  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:287
namespace ns_hknpSetBodyPositionCommand_printCommand {
class hknpWorld;

__declspec(align(16)) class hkVector4f
{
public:
    float m_quad[4];
};

class hkOstream
{
public:
    hkOstream& operator<<(const char* str);
    hkOstream& operator<<(unsigned int val);
    hkOstream& operator<<(int val);
    hkOstream& operator<<(const hkVector4f& vec);
};

struct hknpSetBodyPositionCommand : public hknpApiCommand
{
    uint32_t m_bodyId;
    int m_activationBehavior;
    hkVector4f m_position;

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

// src: PC_PDB_2019 0x1417716b0
void hknpSetBodyPositionCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    const uint32_t id = m_bodyId;
    out << "setBodyPosition Id=" << id << " position=" << m_position << " activationBehavior=" << m_activationBehavior;
}
}   // namespace ns_hknpSetBodyPositionCommand_printCommand

// @f4 0x141771730  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:367
namespace ns_hknpSetBodyQualityCommand_printCommand {
struct hknpWorld;


struct hknpSetBodyQualityCommand
{
    uint8_t pad0[8];
    uint32_t m_qualityId;
    unsigned char m_qualityIdByte;
    unsigned char m_collisionCacheBehavior;

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

extern char str_setBodyQuality_Id[];
extern char str_qualityId[];
extern char str_cacheBehavior[];

hkOstream& hkOstream_operator_shl_char(hkOstream& stream, char value);
hkOstream& hkOstream_operator_shl_char_2(hkOstream& stream, const char* text);
hkOstream& hkOstream_operator_shl_uint(hkOstream& stream, unsigned int value);

// src: PC_PDB_2019 0x141771730
void hknpSetBodyQualityCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    unsigned char qualityId = m_qualityIdByte;
    unsigned int id = m_qualityId;
    const hknpSetBodyQualityCommand* self = this;
    hkOstream& stream = hkOstream_operator_shl_char_2(out, str_setBodyQuality_Id);
    hkOstream& stream2 = hkOstream_operator_shl_uint(stream, id);
    hkOstream& stream3 = hkOstream_operator_shl_char_2(stream2, str_qualityId);
    hkOstream& stream4 = hkOstream_operator_shl_char(stream3, (char)qualityId);
    unsigned char cacheBehavior = self->m_collisionCacheBehavior;
    hkOstream& stream5 = hkOstream_operator_shl_char_2(stream4, str_cacheBehavior);
    hkOstream_operator_shl_char(stream5, (char)cacheBehavior);
}
}   // namespace ns_hknpSetBodyQualityCommand_printCommand

// @f4 0x1417717b0  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:352
namespace ns_hknpSetBodyShapeCommand_printCommand {
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_int(uint64_t, uint64_t);
extern uint64_t hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hknpSetBodyShapeCommand_printCommand(int64_t self,uint64_t world,uint64_t out)
{
  uint32_t bodyId_m_value;
  uint64_t value2;

  bodyId_m_value = ((fields::hknpSetBodyShapeCommand *)self)->m_bodyId_m_value;
  value2 = hkOstream_operator_shl_char_2((uint64_t)(out), (uint64_t)("setBodyShape Id="));
  value2 = hkOstream_operator_shl_uint((uint64_t)(value2), (uint64_t)(bodyId_m_value));
  value2 = hkOstream_operator_shl_char_2((uint64_t)(value2), (uint64_t)(" shape="));
  hkOstream_operator_shl_int((uint64_t)(value2), (uint64_t)(*(uint32_t *)(self + 0x10)));
  return;
}
}   // namespace ns_hknpSetBodyShapeCommand_printCommand

// @f4 0x141771800  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:282
namespace ns_hknpSetBodyTransformCommand_printCommand {
// src: PC_PDB_2019 0x141771800 (hknpSetBodyTransformCommand::printCommand, hknpCommands.cpp)

class hknpWorld;



struct hknpActivationBehavior
{
	enum Enum { ACTIVATE, DO_NOT_ACTIVATE };
};


struct hkCommand
{
	unsigned short m_secondaryType;
	unsigned short m_sizePaddedTo16;
	unsigned char m_filterBits;
	unsigned char m_primaryType;
};


struct hknpSetBodyTransformCommand : public hknpApiCommand
{
	hknpBodyId m_bodyId;
	hknpActivationBehavior::Enum m_activationBehavior;
	hkTransformf m_transform;

	void printCommand(hknpWorld* world, hkOstream& out) const;
};

void hknpSetBodyTransformCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
	out << "setBodyTransform Id=" << m_bodyId.value()
		<< " transform=" << m_transform
		<< " activationBehavior=" << m_activationBehavior;
}
}   // namespace ns_hknpSetBodyTransformCommand_printCommand

// @f4 0x141771880  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:297
namespace ns_hknpSetBodyVelocityCommand_printCommand {
class hknpWorld;

__declspec(align(16)) class hkVector4f
{
public:
    float m_quad[4];
};

class hkOstream
{
public:
    hkOstream& operator<<(const char* str);
    hkOstream& operator<<(unsigned int val);
    hkOstream& operator<<(const hkVector4f& vec);
};

struct hknpSetBodyVelocityCommand : public hknpApiCommand
{
    uint32_t m_bodyId;
    hkVector4f m_linVelocity;
    hkVector4f m_angVelocity;

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

// src: PC_PDB_2019 0x141771880
void hknpSetBodyVelocityCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    const uint32_t id = m_bodyId;
    const hkVector4f& ang = m_angVelocity;
    const hkVector4f& lin = m_linVelocity;
    out << "setBodyVelocity Id=" << id << " linearVelocity=" << lin << " angularVelocity=" << ang;
}
}   // namespace ns_hknpSetBodyVelocityCommand_printCommand

// @f4 0x141771900  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:415
namespace ns_hknpSetMaterialFrictionCommand_printCommand {
struct hknpWorld;

struct hkOstream
{
    uint8_t pad00[0x18];
};

struct hknpSetMaterialFrictionCommand
{
    uint8_t pad00[0xc];
    uint16_t m_materialId;
    int16_t m_dynamicFriction;

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

extern const char str_setMaterialFriction_Id[];
extern const char str_dynamicFriction[];

extern "C" {
    hkOstream& hkOstream_operator_shl_char_2(hkOstream& out, const char* text);
    hkOstream& hkOstream_operator_shl_ushort(hkOstream& out, uint16_t value);
    hkOstream& hkOstream_operator_shl_float(hkOstream& out, float value);
}

// src: PC_PDB_2019 0x141771900
void hknpSetMaterialFrictionCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    union {
        uint32_t bits;
        float value;
    } friction;

    friction.bits = static_cast<uint32_t>(static_cast<int>(m_dynamicFriction) << 16);
    uint16_t materialId = m_materialId;

    hkOstream* stream = &hkOstream_operator_shl_char_2(out, str_setMaterialFriction_Id);
    stream = &hkOstream_operator_shl_ushort(*stream, materialId);
    stream = &hkOstream_operator_shl_char_2(*stream, str_dynamicFriction);
    hkOstream_operator_shl_float(*stream, friction.value);
}
}   // namespace ns_hknpSetMaterialFrictionCommand_printCommand

// @f4 0x141771960  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:420
namespace ns_hknpSetMaterialRestitutionCommand_printCommand {
class hknpWorld;


struct hkHalf
{
    float getFloat() const
    {
        union
        {
            int32_t i;
            float f;
        } u;
        u.i = static_cast<int32_t>(m_value) << 16;
        return u.f;
    }

    int16_t m_value;
};


struct hknpApiCommand
{
    uint32_t m_pad[3];
};

struct hknpSetMaterialRestitutionCommand : public hknpApiCommand
{
    hknpMaterialId m_materialId;
    hkHalf m_restitution;

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

// src: PC_PDB_2019 0x141771960
void hknpSetMaterialRestitutionCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    const uint16_t id = m_materialId.m_value;
    out << "setMaterialRestitution Id=" << id << " restitution=" << m_restitution.getFloat();
}
}   // namespace ns_hknpSetMaterialRestitutionCommand_printCommand

// @f4 0x1417719c0  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:332
namespace ns_hknpSetPointVelocityCommand_printCommand {

class hkOstream {
public:
    uint8_t pad[24];
    hkOstream& operator<<(const char* str);
    hkOstream& operator<<(unsigned int val);
    hkOstream& operator<<(const hkVector4f& vec);
};

class hknpWorld;

struct hknpApiCommand {
    uint64_t unk0;
    unsigned int m_bodyId;
};

struct hknpSetPointVelocityCommand : public hknpApiCommand {
    hkVector4f m_velocity;
    hkVector4f m_position;

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

// src: PC_PDB_2019 0x1417719c0
void hknpSetPointVelocityCommand::printCommand(hknpWorld* world, hkOstream& out) const {
    unsigned int id = m_bodyId;
    const hkVector4f& velocity = m_velocity;
    const hkVector4f& position = m_position;
    out << "setPointVelocity Id=" << id << " velocity=" << velocity << " position=" << position;
}
}   // namespace ns_hknpSetPointVelocityCommand_printCommand

// @f4 0x141771a40  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:410
namespace ns_hknpSetWorldGravityCommand_printCommand {

class hknpWorld;


struct hkCommand
{
    uint16_t m_sizePaddedTo16;
    uint8_t  m_filterBits;
    uint8_t  m_primaryType;
    uint16_t m_secondaryType;
};


struct hknpSetWorldGravityCommand : public hknpApiCommand
{
    void printCommand(hknpWorld* world, hkOstream& out) const;

    hkVector4f m_gravity;
};

// src: PC_PDB_2019 0x141771a40
void hknpSetWorldGravityCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    out << "setGravity " << m_gravity;
}
}   // namespace ns_hknpSetWorldGravityCommand_printCommand

// @f4 0x141771a70  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:400
namespace ns_hknpUpdateBodyCollisionCachesCommand_printCommand {
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hknpUpdateBodyCollisionCachesCommand_printCommand(int64_t self,uint64_t world,uint64_t out)
{
  uint32_t bodyId_m_value;
  uint64_t value2;

  bodyId_m_value = ((fields::hknpUpdateBodyCollisionCachesCommand *)self)->m_bodyId_m_value;
  value2 = hkOstream_operator_shl_char_2((uint64_t)(out), (uint64_t)("updateBodyCollisionCaches Id="));
  hkOstream_operator_shl_uint((uint64_t)(value2), (uint64_t)(bodyId_m_value));
  return;
}
}   // namespace ns_hknpUpdateBodyCollisionCachesCommand_printCommand

// @f4 0x141771aa0  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:389
namespace ns_hknpUpdateBodyFlagsCommand_printCommand {
class hknpWorld;


struct hknpApiCommand
{
    uint8_t m_header[8];
    uint32_t m_bodyId;
};

struct hknpUpdateBodyFlagsCommand : hknpApiCommand
{
    void printCommand(hknpWorld* world, hkOstream& out) const;
    bool m_enable;
    uint32_t m_flags;
};

// src: PC_PDB_2019 0x141771aa0
void hknpUpdateBodyFlagsCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    unsigned int id = m_bodyId;
    const char* state = m_enable ? "enable" : "disable";
    out << "updateBodyFlagsCommand Id=" << id << state << " flags=" << m_flags;
}
}   // namespace ns_hknpUpdateBodyFlagsCommand_printCommand
