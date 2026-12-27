#pragma once
#include<vector>
#include<string>
#include"08_Box.h"
#include"07_Player.h"
#include"01_PictureManager.h"
#include<raylib.h>
#include<utility>
using namespace std;


// Kết quả của một lần di chuyển.
enum class MoveResult
{
    Blocked,  // bị chặn, không đi được
    Move,  // đi được, không đẩy thùng
    Push,  // đi được và có đẩy thùng
    PushOntoTarget  // đẩy thùng vào đúng đích
};

// Loại của mỗi ô trên bản đồ.
enum class TileType
{
    Floor,  // sàn
    Wall,  // tường
    Target  // đích
};

class AStarSolver;  // báo trước có lớp này để dùng ở dòng friend bên dưới

// LỚP Grid: bản đồ đang chơi, chứa toàn bộ luật chơi Sokoban.
class Grid
{
    private:

        friend class AStarSolver;  // cho AStarSolver dùng được phần private của Grid

        // Ảnh chụp một thời điểm: vị trí nhân vật và các thùng. Dùng cho đi lùi và A*.
        struct MoveState
        {
            Player PlayerState;
            vector<Box> BoxStates;
        };

        int CellSize;  // cạnh của một ô (pixel)
        int OffsetX;  // khoảng cách từ mép trái tới bản đồ, để canh giữa
        int OffsetY;  // khoảng cách từ mép trên tới bản đồ, để canh giữa
        int MoveCount;  // số bước đã đi

        vector<vector<TileType>> FloorMap;  // bảng 2 chiều: FloorMap[Y][X] là loại ô
        vector<MoveState> MoveHistory;  // các trạng thái trước đó, dùng để đi lùi
        vector<Box> Boxes;  // danh sách thùng
        Player CurrentPlayer;  // nhân vật

        bool CheckLegitMove(PlayerDirection Direction) const;  // (riêng lẻ - phục vụ MovePlayer) có đi được không
        bool CheckInsideMap(int X, int Y) const;  // (riêng lẻ - phục vụ IsWall, IsTarget) có trong bản đồ không
        void UpdateBoxTargetStatus();  // (riêng lẻ - phục vụ Grid(), MovePlayer, UndoMove, SetState) thùng nào đang trên đích
        MoveState GetState() const;  // (riêng lẻ - phục vụ AStarSolver::Solve) lấy trạng thái
        void SetState(const MoveState& State);  // (riêng lẻ - phục vụ AStarSolver::Solve) đặt trạng thái
        bool IsWall( int X, int Y) const;  // (riêng lẻ - phục vụ CheckLegitMove, IsDeadCorner) có phải tường không
        bool IsTarget( int X, int Y) const;  // (riêng lẻ - phục vụ UpdateBoxTargetStatus, CheckWin, IsDeadCorner) có phải đích không
        vector<pair<int, int> > GetTargets() const;  // (riêng lẻ - phục vụ AStarSolver::Solve) danh sách các đích

    public:
        Grid(const vector<string>& LevelRows, const int& ScreenWidth, const int& ScreenHeight);  // *** constructor: đọc chữ thành bản đồ
        ~Grid() = default;  // destructor mặc định, vector tự dọn bộ nhớ

        MoveResult MovePlayer(PlayerDirection Direction);  // *** di chuyển nhân vật, đẩy thùng
        bool UndoMove();  // *** đi lùi một bước
        bool CheckWin();  // *** kiểm tra thắng
        int GetMove();  // (riêng lẻ - phục vụ Game::Render) số bước đã đi

        void Draw(const PictureManager& Pictures) const;  // *** vẽ bản đồ, thùng và nhân vật

};