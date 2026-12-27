#pragma once
#include <raylib.h>

// Danh sách tên các hình, dùng để gọi hình bằng tên thay vì bằng số.
enum class TextureAsset
{
    Box,  // thùng thường
    BoxOnTarget,  // thùng đã nằm trên đích
    Wall,  // tường
    Floor,  // sàn
    CharacterDown,  // nhân vật nhìn xuống
    CharacterUp,  // nhân vật nhìn lên
    CharacterLeft,  // nhân vật nhìn trái
    CharacterRight,  // nhân vật nhìn phải
    MenuBackground,  // hình nền Menu
    EndGame  // hình màn hình thắng game
};

// LỚP PictureManager: nạp, giữ và cung cấp mọi hình ảnh của game.
class PictureManager
{
    private:
        // Mỗi biến giữ một hình đã nạp. id == 0 nghĩa là chưa nạp hoặc nạp lỗi.
        Texture2D BoxTexture = {};
        Texture2D BoxOnTargetTexture = {};
        Texture2D WallTexture = {};
        Texture2D FloorTexture = {};
        Texture2D CharacterDownTexture = {};
        Texture2D CharacterUpTexture = {};
        Texture2D CharacterLeftTexture = {};
        Texture2D CharacterRightTexture = {};
        Texture2D MenuBackgroundTexture = {};
        Texture2D EndGameTexture = {};

    public:
        bool LoadTextures();  // *** nạp tất cả hình từ file
        void Unload();  // *** giải phóng tất cả hình
        Texture2D GetTexture(TextureAsset Asset) const;  // (riêng lẻ - phục vụ các hàm vẽ) đưa tên, trả về hình
};