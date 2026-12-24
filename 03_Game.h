#pragma once
#include<raylib.h>
#include"05_Grid.h"
#include"04_Level.h"
#include"01_PictureManager.h"
#include"00_AudioManager.h"


enum class GameState
{
    Menu,
    Playing

};

class Game
{
    private:
        Level Levels;
        Grid GridInstance;
        GameState CurrentState = GameState::Menu;
        PictureManager Pictures;
        AudioManager Audios;
        int CurrentLevel = 0;
        bool IsComplete = false;
        bool HasWonAllLevels = false;
        const char* HintMessage = nullptr;

        bool AllLevelsCompleted() const;
        void PlayMoveSound(MoveResult Result);

    public:

        Game();
        ~Game();

        void Run();
        void LoadLevel(int Index);
        void HandleInput();
        void HandleAudioInput();
        void Update();
        bool CheckWinCondition();

        void Render();
        void DrawMenu();
        void DrawAudioInfo();
        void SetWinAllLevel();

};