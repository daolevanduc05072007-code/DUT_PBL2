#include"05_Grid.h"
#include"09_Colour.h"


const int MoveX[4] = {0, 0, -1, 1};
const int MoveY[4] = {-1, 1, 0, 0};

Grid::Grid(const vector<string>& LevelRows, const int& ScreenWidth, const int& ScreenHeight)
{
    CellSize = 48;
    MoveCount = 0;

    int RowCount = static_cast<int>(LevelRows.size());
    int MaxCol = 0;
    for (const string& Row : LevelRows)
    {
        if (static_cast<int>(Row.length()) > MaxCol)
            MaxCol = static_cast<int>(Row.length());
    }
    OffsetX = (ScreenWidth - MaxCol * CellSize) / 2;
    OffsetY = (ScreenHeight - RowCount * CellSize) / 2;

    vector<TileType> TempRow(MaxCol, TileType::Floor);
    for (int Row = 0; Row < RowCount; ++Row)
    {
        FloorMap.push_back(TempRow);
    }

    for (int Row = 0; Row < RowCount; ++Row)
    {
        for (int Col = 0; Col < static_cast<int>(LevelRows[Row].length()); ++Col)
        {
            if (LevelRows[Row][Col] == '#')
                FloorMap[Row][Col] = TileType::Wall;
            if (LevelRows[Row][Col] == '.')
                FloorMap[Row][Col] = TileType::Target;
            if (LevelRows[Row][Col] == '$')
                Boxes.push_back(Box(Col, Row, CellSize, OffsetX, OffsetY));
            if (LevelRows[Row][Col] == '@')
                CurrentPlayer = Player(Col, Row, CellSize, OffsetX, OffsetY);
        }
    }

    UpdateBoxTargetStatus();
}

MoveResult Grid::MovePlayer( PlayerDirection Direction )
{
    const int DirectionIndex = static_cast<int>(Direction);
    const int DeltaX = MoveX[DirectionIndex];
    const int DeltaY = MoveY[DirectionIndex];


    MoveState PreviousState{CurrentPlayer, Boxes};
    CurrentPlayer.SetDirection(Direction);

    if (!CheckLegitMove(Direction))
        return MoveResult::Blocked;

    const int NewPlayerX = CurrentPlayer.GetX() + DeltaX;
    const int NewPlayerY = CurrentPlayer.GetY() + DeltaY;
    bool Pushed = false;
    bool PushedOntoTarget = false;

    for (auto& BoxItem : Boxes)
    {
        if (BoxItem.GetX() == NewPlayerX && BoxItem.GetY() == NewPlayerY)
        {
            const int BoxNewX = BoxItem.GetX() + DeltaX;
            const int BoxNewY = BoxItem.GetY() + DeltaY;

            BoxItem.SetX(BoxNewX);
            BoxItem.SetY(BoxNewY);
            Pushed = true;
            PushedOntoTarget = FloorMap[BoxNewY][BoxNewX] == TileType::Target;
            break;
        }
    }


    MoveHistory.push_back(PreviousState);
    MoveCount++;

    CurrentPlayer = Player(NewPlayerX, NewPlayerY, CellSize, OffsetX, OffsetY);
    CurrentPlayer.SetDirection(Direction);

    if (Pushed)
        UpdateBoxTargetStatus();

    if (PushedOntoTarget)
        return MoveResult::PushOntoTarget;
    return Pushed ? MoveResult::Push : MoveResult::Move;
}

bool Grid::CheckInsideMap(int X, int Y) const
{

    return (Y >= 0 && Y < static_cast<int>(FloorMap.size()) &&
            X >= 0 && X < static_cast<int>(FloorMap[Y].size()));
}

bool Grid::CheckLegitMove(PlayerDirection Direction) const
{
    const int DirectionIndex = static_cast<int>(Direction);


    int NewX = CurrentPlayer.GetX() + MoveX[DirectionIndex];
    int NewY = CurrentPlayer.GetY() + MoveY[DirectionIndex];


    if ( IsWall(NewX, NewY) )
        return false;


    for (const auto& BoxItem : Boxes)
    {
        if (BoxItem.GetX() == NewX && BoxItem.GetY() == NewY)
        {
            int BoxNewX = BoxItem.GetX() + MoveX[DirectionIndex];
            int BoxNewY = BoxItem.GetY() + MoveY[DirectionIndex];


            if ( IsWall(BoxNewX, BoxNewY) )
                return false;


            for (const auto& OtherBox : Boxes)
            {
                if (OtherBox.GetX() == BoxNewX && OtherBox.GetY() == BoxNewY)
                    return false;
            }


            return true;
        }
    }

    return true;
}

void Grid::UpdateBoxTargetStatus()
{
    for (auto& BoxItem : Boxes)
    {
        const bool IsOnTarget = IsTarget(BoxItem.GetX(), BoxItem.GetY());
        BoxItem.SetOnTarget(IsOnTarget);
    }
}

bool Grid::CheckWin()
{
    int BoxCountOnTargets = 0;

    for (const auto& BoxItem : Boxes)
    {
        if (IsTarget(BoxItem.GetX(), BoxItem.GetY()))
            BoxCountOnTargets++;
    }


    return BoxCountOnTargets == static_cast<int>(Boxes.size());
}

int Grid::GetMove()
{

    return MoveCount;
}

void Grid::Draw(const PictureManager& Pictures) const
{

    Texture2D FloorTexture = Pictures.GetTexture(TextureAsset::Floor);
    Texture2D WallTexture = Pictures.GetTexture(TextureAsset::Wall);

    for (int Row = 0; Row < static_cast<int>(FloorMap.size()); ++Row)
        for (int Col = 0; Col < static_cast<int>(FloorMap[Row].size()); ++Col)
        {

            int TileX = OffsetX + Col * CellSize;
            int TileY = OffsetY + Row * CellSize;
            bool IsWall = FloorMap[Row][Col] == TileType::Wall;
            Texture2D Texture = IsWall ? WallTexture : FloorTexture;

            if (Texture.id != 0)
            {

                Rectangle Source =
                {
                    0.0f,
                    0.0f,
                    static_cast<float>(Texture.width),
                    static_cast<float>(Texture.height)
                };
                Rectangle Destination =
                {
                    static_cast<float>(TileX),
                    static_cast<float>(TileY),
                    static_cast<float>(CellSize),
                    static_cast<float>(CellSize)
                };
                DrawTexturePro(Texture, Source, Destination, {0.0f, 0.0f}, 0.0f, WHITE);
            }
            if (FloorMap[Row][Col] == TileType::Target)
            {

                int CenterX = TileX + CellSize / 2;
                int CenterY = TileY + CellSize / 2;
                float Radius = CellSize / 4.0f;
                DrawCircle(CenterX, CenterY, Radius, TargetColor);
            }
        }

    for (const auto& BoxItem : Boxes)
    {

        BoxItem.Draw(Pictures);
    }


    CurrentPlayer.Draw(Pictures);
}

Grid::MoveState Grid::GetState() const
{

    return MoveState{CurrentPlayer, Boxes};
}

void Grid::SetState(const MoveState& State)
{

    CurrentPlayer = State.PlayerState;
    Boxes = State.BoxStates;
    MoveHistory.clear();
    MoveCount = 0;
    UpdateBoxTargetStatus();
}

bool Grid::IsWall(int X, int Y) const
{

    if ( CheckInsideMap(X, Y ) == 0 || FloorMap[Y][X] == TileType::Wall )
        return true;
    return false;
}

bool Grid::IsTarget(int X, int Y) const
{

    if ( CheckInsideMap(X, Y) == 1 && FloorMap[Y][X] == TileType::Target )
        return true;
    return false;
}

vector<pair<int, int>> Grid::GetTargets() const
{
    vector<pair<int, int>> Targets;

    for (int Row = 0; Row < static_cast<int>(FloorMap.size()); ++Row)
    {
        for (int Col = 0; Col < static_cast<int>(FloorMap[Row].size()); ++Col)
        {
            if (FloorMap[Row][Col] == TileType::Target)
            {
                Targets.push_back({Col, Row});
            }
        }
    }
    return Targets;
}

bool Grid::UndoMove()
{

    if (MoveHistory.empty())
    {
        return false;
    }

    MoveState PreviousState = MoveHistory.back();
    MoveHistory.pop_back();


    CurrentPlayer = PreviousState.PlayerState;
    Boxes = PreviousState.BoxStates;
    UpdateBoxTargetStatus();
    MoveCount--;


    return true;
}
