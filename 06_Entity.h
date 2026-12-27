
#pragma once
#include<raylib.h>
#include"09_Colour.h"
class PictureManager;  // báo trước có lớp này, chỉ cần tên nên không phải include
// LỚP Entity: lớp cha của Player và Box, chứa những gì cả hai đều có.
class Entity
{
    protected:  // protected: lớp con dùng được, bên ngoài thì không
        int X;  // cột trên bản đồ
        int Y;  // dòng trên bản đồ
        int CellSize;  // cạnh một ô (pixel)
        int OffsetX;  // khoảng canh giữa theo chiều ngang
        int OffsetY;  // khoảng canh giữa theo chiều dọc
    public:
        Entity() : X(0), Y(0), CellSize(0), OffsetX(0), OffsetY(0) {}  // constructor mặc định, hiện chưa nơi nào dùng tới
        Entity(int X, int Y, int CellSize, int OffsetX, int OffsetY);  // (riêng lẻ - phục vụ constructor của Player và Box) gán vị trí, kích thước
        int GetX() const;  // (riêng lẻ - phục vụ Grid và AStarSolver) lấy cột
        int GetY() const;  // (riêng lẻ - phục vụ Grid và AStarSolver) lấy dòng
        virtual void Draw(const PictureManager& Assets) const = 0;  // hàm thuần ảo (= 0): mỗi lớp con phải tự viết cách vẽ
        // Destructor ảo: hủy qua con trỏ lớp cha vẫn dọn đúng lớp con.
        virtual ~Entity() {}    

};