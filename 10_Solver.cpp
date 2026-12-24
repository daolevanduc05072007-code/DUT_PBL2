#include "10_Solver.h"

#include <algorithm>
#include <cstdlib>
#include <limits>
#include <string>
#include <utility>
#include <vector>
#include <queue>
#include <unordered_map>

struct QueueItem
{
    int F;
    int NodeIndex;
};

struct CompareQueueItems
{
    bool operator()(const QueueItem& First, const QueueItem& Second) const
    {
        return First.F > Second.F;
    }
};

void FindBestAssignments(
                            const std::vector<Box>& Boxes,
                            const std::vector<std::pair<int, int>>& Targets,
                            std::vector<bool>& UsedTargets,
                            int BoxIndex,
                            int TotalDistance,
                            int& BestDistance
                        )
{
    if ( BoxIndex == static_cast<int>(Boxes.size()) )
    {
        BestDistance = std::min(BestDistance, TotalDistance);
        return;
    }

    if ( TotalDistance >= BestDistance )
        return;

    for (  int TargetIndex = 0; TargetIndex < static_cast<int>(Targets.size()); ++TargetIndex )
    {
        if ( UsedTargets[TargetIndex] )
            continue;

        const int Distance =
                             std::abs( Boxes[BoxIndex].GetX() - Targets[TargetIndex].first )
                             +
                             std::abs( Boxes[BoxIndex].GetY() - Targets[TargetIndex].second );

        UsedTargets[TargetIndex] = true;
        FindBestAssignments(
                                Boxes,
                                Targets,
                                UsedTargets,
                                BoxIndex + 1,
                                TotalDistance + Distance,
                                BestDistance
                            );
        UsedTargets[TargetIndex] = false;
    }
}

int ManhattanHeuristic::EstimateMove(
                                        const std::vector<Box>& Boxes,
                                        const std::vector<std::pair<int, int>>& Targets
                                    )   const
{
   int BestDistance = std::numeric_limits<int>::max();


   std::vector<bool> UsedTargets(Targets.size(), false);


   FindBestAssignments(Boxes, Targets, UsedTargets, 0, 0, BestDistance);

   return BestDistance;
}


AStarSolver::AStarSolver(
                            int MaxExpandedNodes
                        )
                        : Estimator(), MaxExpandedNodes(MaxExpandedNodes)
{}

std::string AStarSolver::MakeKey( const Grid::MoveState& State )
{
    std::vector<std::pair<int, int>> BoxPositions;

    for ( const Box& Item : State.BoxStates)
        BoxPositions.push_back( {Item.GetX(), Item.GetY()} );

    std::sort(BoxPositions.begin(), BoxPositions.end());

    std::string Key;


    Key += std::to_string(State.PlayerState.GetX()) + "," + std::to_string(State.PlayerState.GetY()) + ";";


    for ( const std::pair<int, int >& Position : BoxPositions )
    {
        Key += ";" + std::to_string(Position.first) + "," + std::to_string(Position.second);
    }


    return Key;

}

bool AStarSolver::IsDeadCorner( const Grid& Map , const Box& Item )
{
    const int X = Item.GetX();
    const int Y = Item.GetY();

    if ( Map.IsTarget(X, Y) )
        return false;


    if ( Map.IsWall(X - 1, Y) && Map.IsWall(X, Y - 1) && !Map.IsTarget(X, Y) )
        return true;
    if ( Map.IsWall(X + 1, Y) && Map.IsWall(X, Y - 1) && !Map.IsTarget(X, Y) )
        return true;
    if ( Map.IsWall(X - 1, Y) && Map.IsWall(X, Y + 1) && !Map.IsTarget(X, Y) )
        return true;
    if ( Map.IsWall(X + 1, Y) && Map.IsWall(X, Y + 1) && !Map.IsTarget(X, Y) )
        return true;

    return false;
}


std::vector<PlayerDirection> AStarSolver::BuildPath(
                                                        const std::vector<Node>& Nodes,
                                                        int Index
                                                    )
{
    std::vector<PlayerDirection> Path;

    while ( Nodes[Index].Parent >= 0 )
    {
        Path.push_back(Nodes[Index].Move);
        Index = Nodes[Index].Parent;
    }

    std::reverse(Path.begin(), Path.end());

    return Path;
}

SolverResult AStarSolver::Solve( const Grid& Map ) const
{
    SolverResult Result;


    Grid Simulator = Map;

    const std::vector<std::pair<int, int>> Targets = Simulator.GetTargets();

    const Grid::MoveState InitialState = Simulator.GetState();

    std::priority_queue<QueueItem, std::vector<QueueItem>, CompareQueueItems> Open;

    std::vector<Node> Nodes;

    std::unordered_map<std::string, int> BestG;

    const int InitialH = Estimator.EstimateMove(InitialState.BoxStates, Targets);

    Nodes.push_back({InitialState, 0, -1, PlayerDirection::Down});

    const std::string InitialKey = MakeKey(InitialState);
    BestG[InitialKey] = 0;
    Open.push({InitialH, 0});

    const PlayerDirection Directions[4] =
    {
        PlayerDirection::Up,
        PlayerDirection::Down,
        PlayerDirection::Left,
        PlayerDirection::Right
    };

    while ( !Open.empty() )
    {

        const QueueItem QueueTop = Open.top();
        Open.pop();

        const int NodeIndex = QueueTop.NodeIndex;
        const Node Current = Nodes[NodeIndex];
        const std::string CurrentKey = MakeKey(Current.State);


        if ( Current.G != BestG[CurrentKey] )
            continue;


        if ( Result.Expanded >= MaxExpandedNodes )
        {
            Result.status = SolverStatus::LimitReached;
            return Result;
        }


        Result.Expanded++;


        Simulator.SetState( Current.State);

        if ( Simulator.CheckWin() )
        {
            Result.status = SolverStatus::Found;
            Result.Moves = BuildPath( Nodes, NodeIndex);
            return Result;
        }

        for ( const PlayerDirection Direction : Directions )
        {

            Simulator.SetState( Current.State);


            const MoveResult Outcome = Simulator.MovePlayer(Direction);

            if ( Outcome == MoveResult::Blocked )
                continue;

            const Grid::MoveState NextState = Simulator.GetState();


            if ( Outcome == MoveResult::Push || Outcome == MoveResult::PushOntoTarget )
            {
                bool HasDeadCornerBox = false;

                for ( const Box& Item : NextState.BoxStates )
                {
                    if ( IsDeadCorner( Simulator , Item ) )
                    {
                        HasDeadCornerBox = true;
                        break;
                    }
                }

                if ( HasDeadCornerBox == true )
                    continue;
            }

            const int NewG = Current.G + 1;
            const std::string NextKey = MakeKey(NextState);

            const std::unordered_map<std::string, int>::const_iterator
                KnownState = BestG.find(NextKey);


            if (KnownState != BestG.end() && KnownState->second <= NewG)
                continue;

            const int H = Estimator.EstimateMove(NextState.BoxStates, Targets);
            const int F = NewG + H;

            BestG[NextKey] = NewG;
            Nodes.push_back({NextState, NewG, NodeIndex, Direction});

            const int NextNodeIndex = static_cast<int>(Nodes.size()) - 1;

            Open.push({F, NextNodeIndex});
        }
    }


    Result.status = SolverStatus::NoSolution;
    return Result;

}