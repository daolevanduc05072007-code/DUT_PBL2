#include"Game.h"

const int ScreenWidth = 1440;
const int ScreenHeight = 1080;

Game::Game()
{
    InitWindow(ScreenWidth, ScreenHeight, "PBL2-SOKOBAN");
    InitAudioDevice();
    SetExitKey(KEY_ESCAPE);
    if (!Assets.LoadTextures())
    {
        TraceLog( LOG_ERROR , "Some game textures could not be loaded ");
    }
    if (Assets.LoadAudio())
    {
        PlayMusicStream(Assets.GetMusic());
    }
    SetTargetFPS(120);
    GridInstance = nullptr;
    LoadLevel(0);   

}

Game::~Game()
{
    delete GridInstance;
    Assets.Unload();
    CloseAudioDevice();
    CloseWindow();
}

void Game::Run()
{
    while (!WindowShouldClose())
    {
        UpdateMusicStream(Assets.GetMusic());
        HandleInput();
        Update();
        BeginDrawing();
        ClearBackground(BackgroundColor);
        Render();
        EndDrawing();
    }
}

void Game::LoadLevel(int Index)
{
    vector<string> LevelData = Levels.GetLevel(Index);
    if (GridInstance != nullptr)
    {
        delete GridInstance;
        GridInstance = nullptr;
    }
    GridInstance = new Grid(LevelData, ScreenWidth, ScreenHeight);
}

void Game::HandleAudioInput()
{
    // M: tat/bat toan bo am thanh (ca nhac nen lan hieu ung)
    if (IsKeyPressed(KEY_M))
    {
        IsMuted = !IsMuted;
        SetMasterVolume(IsMuted ? 0.0f : 1.0f);
    }

    // - / = : giam/tang am luong nhac nen theo buoc 10%
    bool Changed = false;
    if (IsKeyPressed(KEY_MINUS) || IsKeyPressed(KEY_KP_SUBTRACT))
    {
        MusicVolume -= 0.1f;
        Changed = true;
    }
    if (IsKeyPressed(KEY_EQUAL) || IsKeyPressed(KEY_KP_ADD))
    {
        MusicVolume += 0.1f;
        Changed = true;
    }

    if (Changed)
    {
        if (MusicVolume < 0.0f) MusicVolume = 0.0f;
        if (MusicVolume > 1.0f) MusicVolume = 1.0f;
        SetMusicVolume(Assets.GetMusic(), MusicVolume);
    }
}

void Game::HandleInput()
{
    HandleAudioInput();

    if (CurrentState == GameState::Menu)
    {
        if (IsKeyPressed(KEY_ENTER))
        {
            CurrentState = GameState::Playing;
            LoadLevel(CurrentLevel);
        }
        return;
    }

    if (IsKeyPressed(KEY_V) || IsKeyPressed(KEY_Z))
    {
        if (GridInstance != nullptr && GridInstance->UndoMove())
        {
            IsComplete = false;
            HasWonAllLevels = false;
        }
        return;

    }
    if (IsKeyPressed(KEY_R))
    {
        LoadLevel(CurrentLevel);
        IsComplete = false;
        HasWonAllLevels = false;
        return;
    }

    if (IsComplete)
    {
        if (IsKeyPressed(KEY_ENTER))
        {
            if (CurrentLevel + 1 < Levels.GetSizeLevel())
            {
                CurrentLevel++;
                LoadLevel(CurrentLevel);
                IsComplete = false;
            }
            else
                SetWinAllLevel();
        }
        return;
    }

    if (GridInstance != nullptr)
    {
        int Result = 0; // 0: khong di duoc, 1: di thuong, 2: day hop

        if (IsKeyPressed(KEY_UP))
            Result = GridInstance->MovePlayer(0);
        else if (IsKeyPressed(KEY_DOWN))
            Result = GridInstance->MovePlayer(1);
        else if (IsKeyPressed(KEY_LEFT))
            Result = GridInstance->MovePlayer(2);
        else if (IsKeyPressed(KEY_RIGHT))
            Result = GridInstance->MovePlayer(3);

        if (Result == 1)
            Assets.PlayMove();
        else if (Result == 2)
            Assets.PlayPush();
    }
}

void Game::Update()
{
    if (CurrentState != GameState::Playing)
        return;

    if (!IsComplete && CheckWinCondition())
    {
        IsComplete = true;
        Assets.PlayWin();
    }
}

bool Game::CheckWinCondition()
{
    return GridInstance != nullptr && GridInstance->CheckWin();
}

void Game::Render()
{
    if (CurrentState == GameState::Menu)
    {
        DrawMenu();
        DrawAudioInfo();
        return;
    }

    if (GridInstance != nullptr)
    {
        GridInstance->Draw(Assets);
        DrawAudioInfo();

        const char* LevelText = TextFormat("LEVEL %d / %d", CurrentLevel + 1, Levels.GetSizeLevel());
        int LevelFontSize = 32;
        int LevelTextWidth = MeasureText(LevelText, LevelFontSize);
        DrawText(LevelText, (ScreenWidth - LevelTextWidth) / 2, 20, LevelFontSize, YELLOW);

        const int GuideX = 20;
        const int GuideY = 18;
        const int GuideFontSize = 22;
        const int GuideLineHeight = 30;
        DrawText("ESC : Exit", GuideX, GuideY, GuideFontSize, YELLOW);
        DrawText("R : Reload", GuideX, GuideY + GuideLineHeight, GuideFontSize, YELLOW);
        DrawText("V : Back", GuideX, GuideY + GuideLineHeight * 2, GuideFontSize, YELLOW);

        int CurrentMoves = GridInstance->GetMove();

        const char* MoveText = TextFormat("MOVES: %d", CurrentMoves);
        int FontSize = 30;
        int TextWidth = MeasureText(MoveText, FontSize);

        int XPos = ScreenWidth - TextWidth - 30;
        int YPos = 20;

        DrawText(MoveText, XPos, YPos, FontSize, YELLOW);
    }

    if (HasWonAllLevels)
    {
        const char* Text = "Congratulations!";
        int FontSize = 60;
        int X = (ScreenWidth - MeasureText(Text, FontSize)) / 2;
        int Y = ScreenHeight / 2;

        DrawRectangle(0, 0, ScreenWidth, ScreenHeight, Fade(BLACK, 0.7f));
        DrawText(Text, X, Y, FontSize, YELLOW);
        return;
    }
    if (IsComplete)
    {
        DrawRectangle(0, 0, ScreenWidth, ScreenHeight, Fade(BLACK, 0.6f));

        const char* WinText = "LEVEL CLEARED!";
        int FontSize = 60;

        int TextWidth = MeasureText(WinText, FontSize);
        int XPos = (ScreenWidth - TextWidth) / 2;
        int YPos = (ScreenHeight / 2) - 50;

        DrawText(WinText, XPos, YPos, FontSize, YELLOW);

        const char* SubText = "Press ENTER to next level";
        int SubFontSize = 25;
        int SubTextWidth = MeasureText(SubText, SubFontSize);
        int SubXPos = (ScreenWidth - SubTextWidth) / 2;
        int SubYPos = YPos + FontSize + 20;

        DrawText(SubText, SubXPos, SubYPos, SubFontSize, WHITE);
    }
}

void Game::DrawAudioInfo()
{
    const int FontSize = 20;
    int Percent = static_cast<int>(MusicVolume * 100.0f + 0.5f);

    const char* Text = IsMuted
        ? "M : Sound OFF   |   - / = : Volume"
        : TextFormat("M : Sound ON   |   - / = : Volume %d%%", Percent);

    DrawText(Text, 20, ScreenHeight - 40, FontSize, YELLOW);
}

void Game::DrawMenu()
{
    Texture2D Background = Assets.GetTexture(TextureAsset::MenuBackground);
    if (Background.id != 0)
    {
        Rectangle Source =
        {
            0.0f,
            0.0f,
            static_cast<float>(Background.width),
            static_cast<float>(Background.height)
        };
        Rectangle Destination =
        {
            0.0f,
            0.0f,
            static_cast<float>(ScreenWidth),
            static_cast<float>(ScreenHeight)
        };

        DrawTexturePro(Background, Source, Destination, {0.0f, 0.0f}, 0.0f, WHITE);
    }

    DrawRectangle(0, 0, ScreenWidth, ScreenHeight, Fade(BLACK, 0.2f));

    const char* Title = "PBL2: SOKOBAN GAME";
    const char* StudentName = "DAO LE VAN DUC - LE TUC TRI";
    const char* ClassName = "25T_DT1";
    const char* Prompt = "PRESS [ENTER] TO START";

    int TitleSize = 50;
    int StudentNameSize = 24;
    int ClassSize = 22;
    int PromptSize = 30;

    int TitleX = (ScreenWidth - MeasureText(Title, TitleSize)) / 2;
    int StudentNameX = (ScreenWidth - MeasureText(StudentName, StudentNameSize)) / 2;
    int ClassX = (ScreenWidth - MeasureText(ClassName, ClassSize)) / 2;
    int PromptX = (ScreenWidth - MeasureText(Prompt, PromptSize)) / 2;

    DrawText(Title, TitleX, 200, TitleSize, RED);
    DrawText(StudentName, StudentNameX, 320, StudentNameSize, WHITE);
    DrawText(ClassName, ClassX, 360, ClassSize, WHITE);
    DrawText(Prompt, PromptX, 480, PromptSize, GREEN);
}

void Game::SetWinAllLevel()
{
    HasWonAllLevels = true;
}