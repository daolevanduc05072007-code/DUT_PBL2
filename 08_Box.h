#pragma once
#include"06_Entity.h"
#include"01_PictureManager.h"
// LỚP Box: thùng, kế thừa từ Entity.
class Box : public Entity
{
    private:
        bool IsOnTarget = false;  // đang nằm trên đích hay không, để chọn hình
    public:
        Box(int X, int Y, int CellSize, int OffsetX, int OffsetY);  // (riêng lẻ - phục vụ Grid::Grid) tạo thùng tại một ô

        void SetX(int X);  // (riêng lẻ - phục vụ Grid::MovePlayer) đổi cột
        void SetY(int Y);  // (riêng lẻ - phục vụ Grid::MovePlayer) đổi dòng
        void SetOnTarget(bool Status);  // (riêng lẻ - phục vụ Grid::UpdateBoxTargetStatus) đánh dấu trên đích

        void Draw(const PictureManager& Assets) const override;  // (riêng lẻ - phục vụ Grid::Draw) vẽ thùng
};