#pragma once
#include <raylib.h>

class AudioManager
{
    private:
        Music BackgroundMusic = {};
        Sound MoveSound = {};
        Sound PushSound = {};
        Sound PushTargetSound = {};
        Sound EndLevelSound = {};
        Sound EndGameSound = {};
        bool AudioDeviceInitialized = false;
        bool Muted = false;
        float Volume = 0.5f;
        void ApplyVolume();

    public:
        bool Initialize();
        void Shutdown();
        void Update();
        void StopBackgroundMusic();
        void ToggleMute();
        void AdjustVolume(float Amount);
        float GetVolume() const { return Volume; }
        bool IsMuted() const { return Muted; }
        void PlayMove() const;
        void PlayPush() const;
        void PlayPushTarget() const;
        void PlayEndLevel() const;
        void PlayEndGame() const;
};
