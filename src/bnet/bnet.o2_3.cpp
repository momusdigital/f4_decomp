// Functions of bnet/bnet in the original source (src: PDB 1.10.155).
#define _VARIADIC_MAX 10
#include "f4_common.h"
#include <algorithm>
#include <stdarg.h>
#include <string.h>
#include <stdint.h>
#include <functional>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <bitset>

// @f4 0x1425a7700
extern const char str_empty[];

// Name of a log level (0 to 6); anything else gives the shared default string.
const char* bnet_ToString_LoggerSeverity(int a_level)
{
	switch (a_level)
	{
	case 0: return "None";
	case 1: return "Trace";
	case 2: return "Debug";
	case 3: return "Info";
	case 4: return "Warning";
	case 5: return "Error";
	case 6: return "Critical";
	}
	return str_empty;
}

// @f4 0x1425a7ed0
// Returns zero.
int bnet_NullReturningAllocator() { return 0; }

// @f4 0x1425e6a90
// src: Server path literals
const char* bnet_EndpointRootPath(int server, bool useServicePath)
{
    switch (server) {
    case 1: if (useServicePath) return "/beam"; return "/agora_beam";
    case 2: if (useServicePath) return "/session"; return "";
    case 6: if (useServicePath) return "/mods"; return "";
    case 10: if (useServicePath) return "/vccs"; return "";
    case 11: if (useServicePath) return "/oauth"; return "";
    case 19: if (useServicePath) return "/cds"; return "";
    case 0: case 3: case 4: case 5: case 7: case 8: case 9:
    case 12: case 13: case 14: case 15: case 16: case 17: case 18:
        return "";
    default: return "Invalid Server";
    }
}

// @f4 0x1425e6b60
namespace BSPlatform {
    // src: reasoned name from neighboring BSPlatform::BNetResult async request handlers
    std::bitset<32> ClassifyBNetResult(int aiResult)
    {
        std::bitset<32> flags;

        switch (aiResult)
        {
        case 6:
            flags.set(5);
        case 5:
        case 11:
            flags.set(1);
            break;
        case 8:
            flags.set(7);
        case 3:
        case 4:
        case 7:
        case 9:
        case 10:
        case 17:
        case 18:
            flags.set(2);
            break;
        case 2:
            flags.set(1);
        case 1:
            flags.set(0);
            break;
        }

        return flags;
    }
}

// @f4 0x1425e6bf0
// Returns the name of an online service from its id (the Bethesda.net service list: Main, Beam, Session, ...),
// or an empty string for an id outside the list. Name unknown; the enum's real name is not known either.
const char* bnet_ToString_BNetServer(int aiService)
{
    switch (aiService)
    {
    case 0:  return "Main";
    case 1:  return "Beam";
    case 2:  return "Session";
    case 3:  return "Presence";
    case 4:  return "Entitlements";
    case 17: return "CloudSave";
    case 5:  return "Cdp";
    case 6:  return "Ugc";
    case 7:  return "Notification_REST";
    case 8:  return "Notification";
    case 9:  return "Friends";
    case 10: return "VCCS";
    case 11: return "OAuth";
    case 12: return "TitleStorage";
    case 13: return "Services";
    case 14: return "EventLogging";
    case 15: return "CMS";
    case 19: return "CDS";
    case 16: return "ProfanityFilter";
    case 18: return "Gsp";
    default: return "";
    }
}
