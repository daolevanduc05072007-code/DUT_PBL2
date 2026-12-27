#pragma once
#include<raylib.h>
#include"05_Grid.h"
#include"04_Level.h"
#include"01_PictureManager.h"
#include"00_AudioManager.h"


// Trạng thái của game: đang ở Menu hay đang chơi.
enum class GameState
{
    Menu,
    Playing

};

// LỚP Game: lớp trung tâm, nối bàn phím, bản đồ, hình ảnh và âm thanh với nhau.
class Game
{
    private:
        Level Levels;  // danh sách tất cả các màn
        Grid GridInstance;  // bản đồ của màn đang chơi
        GameState CurrentState = GameState::Menu;  // mới mở game thì ở Menu
        PictureManager Pictures;  // quản lý hình ảnh
        AudioManager Audios;  // quản lý âm thanh
        int CurrentLevel = 0;  // số thứ tự màn, đếm từ 0 (màn 1 là số 0)
        bool IsComplete = false;  // đã xong MÀN HIỆN TẠI chưa
        bool HasWonAllLevels = false;  // đã thắng CẢ GAME chưa
        const char* HintMessage = nullptr;  // dòng thông báo của phím H, nullptr là không hiện gì

        bool AllLevelsCompleted() const;  // (riêng lẻ - phục vụ HandleInput) đã xong màn cuối chưa
        void PlayMoveSound(MoveResult Result);  // (riêng lẻ - phục vụ HandleInput) phát tiếng theo kết quả đi

    public:

        Game();  // *** constructor: mở cửa sổ, nạp hình và âm thanh
        ~Game();  // *** destructor: dọn dẹp và đóng cửa sổ

        void Run();  // *** vòng lặp chính của game
        void LoadLevel(int Index);  // (riêng lẻ - phục vụ Game() và HandleInput) nạp một màn
        void HandleInput();  // *** xử lý mọi phím bấm (cả phím âm thanh M, -, =)
        void Update();  // *** kiểm tra thắng màn, gọi mỗi khung hình
        bool CheckWinCondition();  // (riêng lẻ - phục vụ Update) hỏi Grid đã thắng chưa

        void Render();  // *** vẽ mọi thứ ra màn hình
        void DrawMenu();  // (riêng lẻ - phục vụ Render) vẽ Menu
        void DrawAudioInfo();  // (riêng lẻ - phục vụ Render) vẽ thông tin âm thanh
        void SetWinAllLevel();  // (riêng lẻ - phục vụ HandleInput) chuyển sang thắng cả game

};