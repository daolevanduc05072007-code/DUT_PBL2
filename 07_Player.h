#pragma once
#include"06_Entity.h"


// 4 hướng đi. Thứ tự này khớp với bảng MoveX, MoveY trong 05_Grid.cpp.
enum PlayerDirection
{
    Up,  // số 0
    Down,  // số 1
    Left,  // số 2
    Right  // số 3
};

// LỚP Player: nhân vật, kế thừa từ Entity.
class Player : public Entity
{
    private:
        PlayerDirection Direction = PlayerDirection::Down;  // hướng đang nhìn, ban đầu nhìn xuống
    public:
        Player();  // (riêng lẻ - phục vụ Grid) tạo nhân vật tạm, chưa có vị trí
        Player(int X, int Y, int CellSize, int OffsetX, int OffsetY);  // (riêng lẻ - phục vụ Grid) tạo nhân vật tại một ô
        
        
        void SetDirection(PlayerDirection NewDirection );  // (riêng lẻ - phục vụ Grid::MovePlayer) đổi hướng nhìn
        PlayerDirection GetDirection()  const;  // lấy hướng nhìn, hiện chưa nơi nào gọi
        
        void Draw(const PictureManager& Assets) const override;  // (riêng lẻ - phục vụ Grid::Draw) vẽ nhân vật
};