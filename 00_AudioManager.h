#pragma once
#include <raylib.h>

// LỚP AudioManager: quản lý toàn bộ âm thanh (nhạc nền + tiếng hiệu ứng).
class AudioManager
{
    private:
        Music BackgroundMusic = {};  // nhạc nền (Music: đọc dần từng đoạn từ file)
        Sound MoveSound = {};  // tiếng bước đi (Sound: nạp hết vào RAM)
        Sound PushSound = {};  // tiếng đẩy thùng
        Sound PushTargetSound = {};  // tiếng đẩy thùng vào đúng đích
        Sound EndLevelSound = {};  // tiếng xong một màn
        Sound EndGameSound = {};  // tiếng thắng cả game
        bool AudioDeviceInitialized = false;  // đã mở được thiết bị âm thanh chưa
        bool Muted = false;  // đang tắt tiếng hay không
        float Volume = 0.5f;  // âm lượng, từ 0.0 đến 1.0 (0.5 = 50%)
        void ApplyVolume();  // (riêng lẻ - phục vụ Initialize, AdjustVolume) áp âm lượng cho mọi âm thanh

    public:
        bool Initialize();  // *** mở thiết bị âm thanh và nạp các file
        void Shutdown();  // *** giải phóng âm thanh khi thoát game
        void Update();  // *** giữ nhạc nền chạy tiếp, gọi mỗi khung hình
        void StopBackgroundMusic();  // (riêng lẻ - phục vụ Game::SetWinAllLevel) dừng nhạc nền
        void ToggleMute();  // (riêng lẻ - phục vụ Game::HandleInput) bật/tắt tiếng
        void AdjustVolume(float Amount);  // (riêng lẻ - phục vụ Game::HandleInput) tăng/giảm âm lượng
        float GetVolume() const { return Volume; }  // (riêng lẻ - phục vụ Game::DrawAudioInfo) lấy âm lượng
        bool IsMuted() const { return Muted; }  // (riêng lẻ - phục vụ Game::DrawAudioInfo) hỏi có đang tắt tiếng không
        // 5 hàm Play... dưới đây: (riêng lẻ - phục vụ class Game) mỗi hàm phát một tiếng.
        void PlayMove() const;  // bước đi
        void PlayPush() const;  // đẩy thùng
        void PlayPushTarget() const;  // đẩy thùng vào đích
        void PlayEndLevel() const;  // xong một màn
        void PlayEndGame() const;  // thắng cả game
};
