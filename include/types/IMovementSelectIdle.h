// IMovementSelectIdle: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "IMovementInterface.h"

class BSFixedString;
struct ISelectIdleFilter;
struct IdleMovementData;
struct IdleResultMovementData;
struct IdleSelectionMovementData;
class MovementCorrection;

class IMovementSelectIdle : public IMovementInterface
{
public:
    // src: PC_PDB_2019
    enum MOVEMENT_IDLE_TYPE
    {
        MOVEMENT_IDLE_INVALID = -1,
        MOVEMENT_IDLE_PATH_START,
        MOVEMENT_IDLE_PATH_END,
        MOVEMENT_IDLE_LARGE_DELTA,
    };

    // src: PC_PDB_2019
    enum SYNC_CHANNEL
    {
        SYNC_IDLE_LOCOMOTION,
        SYNC_DIRECTION,
    };

    virtual ~IMovementSelectIdle();
    virtual bool SelectIdle(const IdleSelectionMovementData &, ISelectIdleFilter &, IdleResultMovementData &);
    virtual bool RetrieveIdleData(const unsigned int, const BSFixedString &, const int &, IdleMovementData &) const;
    virtual void PlayIdle();
    virtual bool StopIdle(float) const;
    virtual void FlushIdle();
    virtual bool IsWaitingForIdle() const;
    virtual bool IsPlayingPathingInterruptibleIdle() const;
    virtual void GetAdjustedSpeedForIdle();
    static const BSFixedString &QClassType();
    void PlayIdle(const unsigned int, const BSFixedString &, const MovementCorrection &);
};   // 0x8
