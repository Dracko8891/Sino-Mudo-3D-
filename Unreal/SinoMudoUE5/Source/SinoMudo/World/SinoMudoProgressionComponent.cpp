#include "World/SinoMudoProgressionComponent.h"

USinoMudoProgressionComponent::USinoMudoProgressionComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

bool USinoMudoProgressionComponent::AddUniqueId(TArray<FName>& Collection, FName Id)
{
    if (Id.IsNone() || Collection.Contains(Id))
    {
        return false;
    }

    Collection.Add(Id);
    return true;
}

bool USinoMudoProgressionComponent::ContainsId(const TArray<FName>& Collection, FName Id)
{
    return !Id.IsNone() && Collection.Contains(Id);
}

bool USinoMudoProgressionComponent::HasAbility(FName AbilityId) const
{
    return ContainsId(UnlockedAbilities, AbilityId);
}

bool USinoMudoProgressionComponent::GrantAbility(FName AbilityId)
{
    return AddUniqueId(UnlockedAbilities, AbilityId);
}

bool USinoMudoProgressionComponent::IsMechanismActivated(FName MechanismId) const
{
    return ContainsId(ActivatedMechanisms, MechanismId);
}

bool USinoMudoProgressionComponent::MarkMechanismActivated(FName MechanismId)
{
    return AddUniqueId(ActivatedMechanisms, MechanismId);
}

bool USinoMudoProgressionComponent::IsShortcutOpened(FName ShortcutId) const
{
    return ContainsId(OpenedShortcuts, ShortcutId);
}

bool USinoMudoProgressionComponent::MarkShortcutOpened(FName ShortcutId)
{
    return AddUniqueId(OpenedShortcuts, ShortcutId);
}

bool USinoMudoProgressionComponent::IsAreaDiscovered(FName AreaId) const
{
    return ContainsId(DiscoveredAreas, AreaId);
}

bool USinoMudoProgressionComponent::MarkAreaDiscovered(FName AreaId)
{
    return AddUniqueId(DiscoveredAreas, AreaId);
}

bool USinoMudoProgressionComponent::IsSensoryEnemyDefeated(FName EnemyId) const
{
    return ContainsId(DefeatedSensoryEnemies, EnemyId);
}

bool USinoMudoProgressionComponent::MarkSensoryEnemyDefeated(FName EnemyId)
{
    return AddUniqueId(DefeatedSensoryEnemies, EnemyId);
}
