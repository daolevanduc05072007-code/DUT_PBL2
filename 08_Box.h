#pragma once
#include"06_Entity.h"
#include"01_PictureManager.h"
class Box : public Entity
{
    private:
        bool IsOnTarget = false;
    public:
        Box(int X, int Y, int CellSize, int OffsetX, int OffsetY);

        void SetX(int X);
        void SetY(int Y);
        void SetOnTarget(bool Status);

        void Draw(const PictureManager& Assets) const override;
};