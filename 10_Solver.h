#pragma once
#include <string>
#include <utility>
#include <vector>
#include "05_Grid.h"


enum class SolverStatus
{
    Found,
    NoSolution,
    LimitReached
};

struct SolverResult
{
    SolverStatus status = SolverStatus::NoSolution;
    std::vector<PlayerDirection> Moves;
    int Expanded = 0 ;
};

class ManhattanHeuristic
{
    public:
        int EstimateMove(
                            const std::vector<Box>& Boxes,
                            const std::vector<std::pair<int, int>>& Targets
                        )   const;
};

class AStarSolver
{
    private:

        struct Node
        {
            Grid::MoveState State;
            int G;
            int Parent;
            PlayerDirection Move;
        };


        ManhattanHeuristic Estimator;
        int MaxExpandedNodes;

        static std::string MakeKey( const Grid::MoveState& State );

        static bool IsDeadCorner( const Grid& Map , const Box& Item );

        static std::vector<PlayerDirection> BuildPath   (
                                                            const std::vector<Node>& Nodes,
                                                            int Index
                                                        );

    public:
        explicit AStarSolver(
                                int MaxExpandedNodes = 100000
                            );

        SolverResult Solve( const Grid& Map ) const;



};
