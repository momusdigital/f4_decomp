// IPathBuilderTracker: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSPathingLocation;

class IPathBuilderTracker
{
public:
    virtual ~IPathBuilderTracker();
    virtual void TrackMessageWithPathingLocation(const BSPathingLocation &, unsigned int, const char *, char *);
    virtual void TrackMessage(unsigned int, const char *, char *);
    virtual void TrackNavmeshSearchResult();
    void Message(const char *, ...);
    void Warning(const char *, ...);
    void Error(const char *, ...);
    void MessageWithPathingLocation(const BSPathingLocation &, const char *, ...);
};   // 0x8
