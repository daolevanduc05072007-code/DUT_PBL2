#include "01_PictureManager.h"

bool PictureManager::LoadTextures()
{
    BoxTexture = LoadTexture("Assets/PicturesPBL/Box_0.png");
    BoxOnTargetTexture = LoadTexture("Assets/PicturesPBL/Box_1.png");
    WallTexture = LoadTexture("Assets/PicturesPBL/Wall.png");
    FloorTexture = LoadTexture("Assets/PicturesPBL/Floor.png");
    CharacterDownTexture = LoadTexture("Assets/PicturesPBL/character_down.png");
    CharacterUpTexture = LoadTexture("Assets/PicturesPBL/character_up.png");
    CharacterLeftTexture = LoadTexture("Assets/PicturesPBL/character_left.png");
    CharacterRightTexture = LoadTexture("Assets/PicturesPBL/character_right.png");
    MenuBackgroundTexture = LoadTexture("Assets/PicturesPBL/MenuBackground.png");
    EndGameTexture = LoadTexture("Assets/PicturesPBL/EndGame.png");

    if
    (
        BoxTexture.id == 0 ||
        BoxOnTargetTexture.id == 0 ||
        WallTexture.id == 0 ||
        FloorTexture.id == 0 ||
        CharacterDownTexture.id == 0 ||
        CharacterUpTexture.id == 0 ||
        CharacterLeftTexture.id == 0 ||
        CharacterRightTexture.id == 0 ||
        MenuBackgroundTexture.id == 0 ||
        EndGameTexture.id == 0
    )
    {
        TraceLog(LOG_ERROR, "Failed to load textures");
        Unload();
        return false;
    }

    return true;
}

void PictureManager::Unload()
{
    if (BoxTexture.id != 0)
        UnloadTexture(BoxTexture);

    if (BoxOnTargetTexture.id != 0)
        UnloadTexture(BoxOnTargetTexture);

    if (WallTexture.id != 0)
        UnloadTexture(WallTexture);

    if (FloorTexture.id != 0)
        UnloadTexture(FloorTexture);

    if (CharacterDownTexture.id != 0)
        UnloadTexture(CharacterDownTexture);

    if (CharacterUpTexture.id != 0)
        UnloadTexture(CharacterUpTexture);

    if (CharacterLeftTexture.id != 0)
        UnloadTexture(CharacterLeftTexture);

    if (CharacterRightTexture.id != 0)
        UnloadTexture(CharacterRightTexture);

    if (MenuBackgroundTexture.id != 0)
        UnloadTexture(MenuBackgroundTexture);

    if (EndGameTexture.id != 0)
        UnloadTexture(EndGameTexture);

    BoxTexture = {};
    BoxOnTargetTexture = {};
    WallTexture = {};
    FloorTexture = {};
    CharacterDownTexture = {};
    CharacterUpTexture = {};
    CharacterLeftTexture = {};
    CharacterRightTexture = {};
    MenuBackgroundTexture = {};
    EndGameTexture = {};

}

Texture2D PictureManager::GetTexture(TextureAsset Asset) const
{
    switch (Asset)
    {
        case TextureAsset::Box:
            return BoxTexture;

        case TextureAsset::BoxOnTarget:
            return BoxOnTargetTexture;

        case TextureAsset::Wall:
            return WallTexture;

        case TextureAsset::Floor:
            return FloorTexture;

        case TextureAsset::CharacterDown:
            return CharacterDownTexture;

        case TextureAsset::CharacterUp:
            return CharacterUpTexture;

        case TextureAsset::CharacterLeft:
            return CharacterLeftTexture;

        case TextureAsset::CharacterRight:
            return CharacterRightTexture;

        case TextureAsset::MenuBackground:
            return MenuBackgroundTexture;

        case TextureAsset::EndGame:
            return EndGameTexture;

        default:
            TraceLog( LOG_ERROR , "Unknown texture asset" );
            return {};

    }
}