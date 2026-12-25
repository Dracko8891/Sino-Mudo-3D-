#include "Game/SinoMudoGameMode.h"

#include "Character/SinoMudoCharacter.h"

ASinoMudoGameMode::ASinoMudoGameMode()
{
    DefaultPawnClass = ASinoMudoCharacter::StaticClass();
}
