#include "00_AudioManager.h"

bool AudioManager::Initialize()
{
    if (!IsAudioDeviceReady())
        InitAudioDevice();

    if (!IsAudioDeviceReady())
    {
        TraceLog(LOG_ERROR, "Failed to initialize audio device");
        return false;
    }

    AudioDeviceInitialized = true;
    BackgroundMusic = LoadMusicStream("Assets/SoundsPBL/bgm.mp3");
    MoveSound = LoadSound("Assets/SoundsPBL/move.wav");
    PushSound = LoadSound("Assets/SoundsPBL/push.wav");
    PushTargetSound = LoadSound("Assets/SoundsPBL/target.wav");
    EndLevelSound = LoadSound("Assets/SoundsPBL/endlevel.mp3");
    EndGameSound = LoadSound("Assets/SoundsPBL/endgame.mp3");
    ApplyVolume();

    bool LoadedAllAudio = true;
    if (IsMusicValid(BackgroundMusic))
    {
        BackgroundMusic.looping = true;
        PlayMusicStream(BackgroundMusic);
    }
    else
    {
        TraceLog(LOG_ERROR, "Failed to load background music");
        LoadedAllAudio = false;
    }

    if (!IsSoundValid(MoveSound))
    {
        TraceLog(LOG_ERROR, "Failed to load move sound");
        LoadedAllAudio = false;
    }
    if (!IsSoundValid(PushSound))
    {
        TraceLog(LOG_ERROR, "Failed to load push sound");
        LoadedAllAudio = false;
    }
    if (!IsSoundValid(PushTargetSound))
    {
        TraceLog(LOG_ERROR, "Failed to load push-to-target sound");
        LoadedAllAudio = false;
    }
    if (!IsSoundValid(EndLevelSound))
    {
        TraceLog(LOG_ERROR, "Failed to load end-level sound");
        LoadedAllAudio = false;
    }
    if (!IsSoundValid(EndGameSound))
    {
        TraceLog(LOG_ERROR, "Failed to load end-game sound");
        LoadedAllAudio = false;
    }

    return LoadedAllAudio;
}

void AudioManager::Shutdown()
{
    if (!AudioDeviceInitialized)
        return;

    if (IsMusicValid(BackgroundMusic))
        UnloadMusicStream(BackgroundMusic);
    if (IsSoundValid(MoveSound))
        UnloadSound(MoveSound);
    if (IsSoundValid(PushSound))
        UnloadSound(PushSound);
    if (IsSoundValid(PushTargetSound))
        UnloadSound(PushTargetSound);
    if (IsSoundValid(EndLevelSound))
        UnloadSound(EndLevelSound);
    if (IsSoundValid(EndGameSound))
        UnloadSound(EndGameSound);

    BackgroundMusic = {};
    MoveSound = {};
    PushSound = {};
    PushTargetSound = {};
    EndLevelSound = {};
    EndGameSound = {};

    CloseAudioDevice();
    AudioDeviceInitialized = false;
}

void AudioManager::Update()
{
    if (IsMusicValid(BackgroundMusic))
        UpdateMusicStream(BackgroundMusic);
}

void AudioManager::StopBackgroundMusic()
{
    if (IsMusicValid(BackgroundMusic))
        StopMusicStream(BackgroundMusic);
}

void AudioManager::ToggleMute()
{
    Muted = !Muted;
    SetMasterVolume(Muted ? 0.0f : 1.0f);
}

void AudioManager::AdjustVolume(float Amount)
{
    Volume += Amount;
    if (Volume < 0.0f)
        Volume = 0.0f;
    if (Volume > 1.0f)
        Volume = 1.0f;

    ApplyVolume();
}

void AudioManager::ApplyVolume()
{
    if (IsMusicValid(BackgroundMusic))
        SetMusicVolume(BackgroundMusic, Volume);
    if (IsSoundValid(MoveSound))
        SetSoundVolume(MoveSound, Volume);
    if (IsSoundValid(PushSound))
        SetSoundVolume(PushSound, Volume);
    if (IsSoundValid(PushTargetSound))
        SetSoundVolume(PushTargetSound, Volume);
    if (IsSoundValid(EndLevelSound))
        SetSoundVolume(EndLevelSound, Volume);
    if (IsSoundValid(EndGameSound))
        SetSoundVolume(EndGameSound, Volume);
}

void AudioManager::PlayMove() const
{
    if (IsSoundValid(MoveSound))
        PlaySound(MoveSound);
}

void AudioManager::PlayPush() const
{
    if (IsSoundValid(PushSound))
        PlaySound(PushSound);
}

void AudioManager::PlayPushTarget() const
{
    if (IsSoundValid(PushTargetSound))
        PlaySound(PushTargetSound);
}

void AudioManager::PlayEndLevel() const
{
    if (IsSoundValid(EndLevelSound))
        PlaySound(EndLevelSound);
}

void AudioManager::PlayEndGame() const
{
    if (IsSoundValid(EndGameSound))
        PlaySound(EndGameSound);
}
