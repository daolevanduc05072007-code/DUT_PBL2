#include"03_Game.h"
#include"10_Solver.h"

const int ScreenWidth = 1440;
const int ScreenHeight = 1080;

Game::Game() : Levels(), GridInstance( Levels.GetLevel(0), ScreenWidth, ScreenHeight )
{
    InitWindow(ScreenWidth, ScreenHeight, "PBL2-SOKOBAN");
    SetExitKey(KEY_ESCAPE);
    if (!Pictures.LoadTextures())
    {
        TraceLog( LOG_ERROR , "Some game textures could not be loaded ");
    }
    if (!Audios.Initialize())
    {
        TraceLog(LOG_ERROR, "Some game audio could not be loaded");
    }
    SetTargetFPS(120);
    LoadLevel(0);

}

Game::~Game()
{
    Pictures.Unload();
    Audios.Shutdown();
    CloseWindow();
}

void Game::Run()
{
    while (!WindowShouldClose())
    {
        Audios.Update();
        HandleInput();
        Update();
        BeginDrawing();
        ClearBackground(BackgroundColor);
        Render();
        EndDrawing();
    }
}

void Game::LoadLevel( int Index )
{
    HintMessage = nullptr;
    GridInstance = Grid
                    (
                        Levels.GetLevel(Index),
                        ScreenWidth,
                        ScreenHeight
                    );
}

void Game::PlayMoveSound(MoveResult Result)
{
    switch (Result)
    {
        case MoveResult::Move:
            Audios.PlayMove();
            break;
        case MoveResult::Push:
            Audios.PlayPush();
            break;
        case MoveResult::PushOntoTarget:
            Audios.PlayPushTarget();
            break;
        case MoveResult::Blocked:
            break;
    }
}

void Game::HandleAudioInput()
{

    if (IsKeyPressed(KEY_M))
    {
        Audios.ToggleMute();
    }


    if (IsKeyPressed(KEY_MINUS) || IsKeyPressed(KEY_KP_SUBTRACT))
        Audios.AdjustVolume(-0.1f);
    if (IsKeyPressed(KEY_EQUAL) || IsKeyPressed(KEY_KP_ADD))
        Audios.AdjustVolume(0.1f);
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

    if ( HasWonAllLevels == 1 )
        return;
    if (IsKeyPressed(KEY_V) || IsKeyPressed(KEY_Z))
    {
        HintMessage = nullptr;
        if (GridInstance.UndoMove())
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
            if (AllLevelsCompleted())
            {
                SetWinAllLevel();
            }
            else
            {
                CurrentLevel++;
                LoadLevel(CurrentLevel);
                IsComplete = false;
            }
        }
        return;
    }

    if (IsKeyPressed(KEY_H))
    {
        AStarSolver Solver;
        SolverResult Hint = Solver.Solve(GridInstance);

        if (Hint.status == SolverStatus::Found)
        {
            if (Hint.Moves.empty())
            {
                HintMessage = "This level is already solved.";
            }
            else
            {
                const MoveResult HintMove =
                    GridInstance.MovePlayer(Hint.Moves.front());

                if (HintMove == MoveResult::Blocked)
                    HintMessage = "Hint could not be applied.";
                else
                {
                    HintMessage = "Hint applied";
                    PlayMoveSound(HintMove);
                }
            }
        }
        else if (Hint.status == SolverStatus::NoSolution)
        {
            HintMessage = "No solutions";
        }
        else if (Hint.status == SolverStatus::LimitReached)
        {
            HintMessage = "Hint search limit reached. Try again.";
        }

        return;
    }

    MoveResult Result = MoveResult::Blocked;

    if (IsKeyPressed(KEY_UP))
        Result = GridInstance.MovePlayer(PlayerDirection::Up);
    else if (IsKeyPressed(KEY_DOWN))
        Result = GridInstance.MovePlayer(PlayerDirection::Down);
    else if (IsKeyPressed(KEY_LEFT))
        Result = GridInstance.MovePlayer(PlayerDirection::Left);
    else if (IsKeyPressed(KEY_RIGHT))
        Result = GridInstance.MovePlayer(PlayerDirection::Right);

    if (Result != MoveResult::Blocked)
        HintMessage = nullptr;

    PlayMoveSound(Result);

}

void Game::Update()
{
    if (CurrentState != GameState::Playing)
        return;

    if (!IsComplete && CheckWinCondition())
    {
        IsComplete = true;
        Audios.PlayEndLevel();
    }
}

bool Game::CheckWinCondition()
{
    return GridInstance.CheckWin();
}

bool Game::AllLevelsCompleted() const
{
    const int LevelCount = Levels.GetSizeLevel();
    return IsComplete && LevelCount > 0 && CurrentLevel >= LevelCount - 1;
}

void Game::Render()
{
    if (CurrentState == GameState::Menu)
    {
        DrawMenu();
        return;
    }


    GridInstance.Draw(Pictures);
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
    DrawText("H : Hint", GuideX, GuideY + GuideLineHeight * 3, GuideFontSize, YELLOW);

    if (HintMessage != nullptr)
    {
        const int MessageFontSize = 26;
        const int MessageWidth = MeasureText(HintMessage, MessageFontSize);
        const int MessageX = (ScreenWidth - MessageWidth) / 2;
        const int MessageY = ScreenHeight - 80;

        DrawRectangle(
            MessageX - 20,
            MessageY - 12,
            MessageWidth + 40,
            MessageFontSize + 24,
            Fade(BLACK, 0.75f)
        );
        DrawText(HintMessage, MessageX, MessageY, MessageFontSize, WHITE);
    }

    int CurrentMoves = GridInstance.GetMove();

    const char* MoveText = TextFormat("MOVES: %d", CurrentMoves);
    int FontSize = 30;
    int TextWidth = MeasureText(MoveText, FontSize);

    int XPos = ScreenWidth - TextWidth - 30;
    int YPos = 20;

    DrawText(MoveText, XPos, YPos, FontSize, YELLOW);

    if (HasWonAllLevels)
    {
        DrawRectangle(0, 0, ScreenWidth, ScreenHeight, Fade(BLACK, 0.7f));

        const Texture2D EndGameTexture =
            Pictures.GetTexture(TextureAsset::EndGame);
        if (EndGameTexture.id != 0)
        {
            const Rectangle Source =
            {
                0.0f,
                0.0f,
                static_cast<float>(EndGameTexture.width),
                static_cast<float>(EndGameTexture.height)
            };
            const Rectangle Destination =
            {
                0.0f,
                0.0f,
                static_cast<float>(ScreenWidth),
                static_cast<float>(ScreenHeight)
            };
            DrawTexturePro(
                EndGameTexture,
                Source,
                Destination,
                {0.0f, 0.0f},
                0.0f,
                WHITE
            );
        }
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
    int Percent = static_cast<int>(Audios.GetVolume() * 100.0f + 0.5f);

    const char* SoundText = Audios.IsMuted() ? "M : Sound OFF" : "M : Sound ON";
    const char* VolumeText = TextFormat("- / + : Volume %d%%", Percent);

    DrawText(SoundText, 20, 138, FontSize, YELLOW);
    DrawText(VolumeText, 20, 162, FontSize, YELLOW);
}

void Game::DrawMenu()
{
    Texture2D Background = Pictures.GetTexture(TextureAsset::MenuBackground);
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
    const char* StudentName = "DAO LE VAN DUC - DUONG TUC TRI";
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
    if (!HasWonAllLevels)
    {
        HasWonAllLevels = true;
        Audios.StopBackgroundMusic();
        Audios.PlayEndGame();
    }
}