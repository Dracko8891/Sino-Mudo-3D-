#include "Game/SinoMudoGameMode.h"

#include "Character/SinoMudoCharacter.h"
#include "Game/SinoMudoHUD.h"

ASinoMudoGameMode::ASinoMudoGameMode()
{
    DefaultPawnClass = ASinoMudoCharacter::StaticClass();
    HUDClass = ASinoMudoHUD::StaticClass();
}
