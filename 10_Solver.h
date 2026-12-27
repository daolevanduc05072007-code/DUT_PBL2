#pragma once
#include <string>
#include <utility>
#include <vector>
#include "05_Grid.h"


// Kết quả tìm lời giải.
enum class SolverStatus
{
    Found,  // tìm được lời giải
    NoSolution,  // không có lời giải
    LimitReached  // duyệt quá giới hạn nên dừng
};

// Gói kết quả mà Solve() trả về.
struct SolverResult
{
    SolverStatus status = SolverStatus::NoSolution;
    std::vector<PlayerDirection> Moves;  // các bước đi để thắng
    int Expanded = 0 ;  // số trạng thái đã duyệt
};

// LỚP ManhattanHeuristic: ước lượng còn ít nhất bao nhiêu bước nữa thì thắng (giá trị H).
class ManhattanHeuristic
{
    public:
        // (riêng lẻ - phục vụ AStarSolver::Solve) tính H.
        int EstimateMove(
                            const std::vector<Box>& Boxes,
                            const std::vector<std::pair<int, int>>& Targets
                        )   const;
};

// LỚP AStarSolver: giải màn chơi bằng thuật toán A*, dùng cho phím H.
class AStarSolver
{
    private:

        // Một trạng thái đã tìm thấy trong lúc tìm kiếm.
        struct Node
        {
            Grid::MoveState State;  // vị trí nhân vật và các thùng
            int G;  // số bước từ đầu tới trạng thái này
            int Parent;  // chỉ số trạng thái liền trước, -1 là trạng thái đầu
            PlayerDirection Move;  // bước đi từ trạng thái trước tới đây
        };


        ManhattanHeuristic Estimator;  // dùng để tính H
        int MaxExpandedNodes;  // số trạng thái tối đa được duyệt

        static std::string MakeKey( const Grid::MoveState& State );  // (riêng lẻ - phục vụ Solve) đổi trạng thái thành chuỗi

        static bool IsDeadCorner( const Grid& Map , const Box& Item );  // (riêng lẻ - phục vụ Solve) thùng có bị kẹt góc không

        // (riêng lẻ - phục vụ Solve) lần ngược để lấy danh sách bước đi.
        static std::vector<PlayerDirection> BuildPath   (
                                                            const std::vector<Node>& Nodes,
                                                            int Index
                                                        );

    public:
        // Constructor: đặt giới hạn, không truyền gì thì là 100000.
        AStarSolver(   int MaxExpandedNodes = 100000 );

        SolverResult Solve( const Grid& Map ) const;  // *** chạy thuật toán A*



};
