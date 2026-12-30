// BGSMoviePlayer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/MoviePlayer.h"

class BGSMoviePlayer : public MoviePlayer
{
public:
    virtual ~BGSMoviePlayer();
    static void Create();
    static void Destroy();
};   // 0x58
