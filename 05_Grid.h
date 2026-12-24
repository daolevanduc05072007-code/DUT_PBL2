#pragma once
#include<vector>
#include<string>
#include"08_Box.h"
#include"07_Player.h"
#include"01_PictureManager.h"
#include<raylib.h>
#include<utility>
using namespace std;


enum class MoveResult
{
    Blocked,
    Move,
    Push,
    PushOntoTarget
};

enum class TileType
{
    Floor,
    Wall,
    Target
};

class AStarSolver;

class Grid
{
    private:

        friend class AStarSolver;

        struct MoveState
        {
            Player PlayerState;
            vector<Box> BoxStates;
        };

        int CellSize;
        int OffsetX;
        int OffsetY;
        int MoveCount;

        vector<vector<TileType>> FloorMap;
        vector<MoveState> MoveHistory;
        vector<Box> Boxes;
        Player CurrentPlayer;

        bool CheckLegitMove(PlayerDirection Direction) const;
        bool CheckInsideMap(int X, int Y) const;
        void UpdateBoxTargetStatus();
        MoveState GetState() const;
        void SetState(const MoveState& State);
        bool IsWall( int X, int Y) const;
        bool IsTarget( int X, int Y) const;
        vector<pair<int, int> > GetTargets() const;

    public:
        Grid(const vector<string>& LevelRows, const int& ScreenWidth, const int& ScreenHeight);
        ~Grid() = default;

        MoveResult MovePlayer(PlayerDirection Direction);
        bool UndoMove();
        bool CheckWin();
        int GetMove();

        void Draw(const PictureManager& Pictures) const;

};