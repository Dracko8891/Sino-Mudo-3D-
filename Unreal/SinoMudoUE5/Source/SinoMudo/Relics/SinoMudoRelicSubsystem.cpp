#include "Relics/SinoMudoRelicSubsystem.h"
bool USinoMudoRelicSubsystem::UnlockRelic(FName Id)
{
    return !Id.IsNone() && !UnlockedRelicIds.Contains(Id) && (UnlockedRelicIds.Add(Id), true);
}
bool USinoMudoRelicSubsystem::HasRelic(FName Id) const { return !Id.IsNone() && UnlockedRelicIds.Contains(Id); }
bool USinoMudoRelicSubsystem::DiscoverRoom(FName Id, bool bInverted)
{
    if (Id.IsNone() || (bInverted && !CanEnterInvertedCastle())) return false;
    TSet<FName>& Set = bInverted ? InvertedRooms : NormalRooms;
    const int32 Before = Set.Num(); Set.Add(Id); return Set.Num() != Before;
}
float USinoMudoRelicSubsystem::GetMapCompletionPercent() const
{
    const float Normal = FMath::Min(100.0f, NormalRooms.Num() * 12.5f);
    const float Inverted = FMath::Min(100.6f, InvertedRooms.Num() * (100.6f / 6.0f));
    return FMath::Min(200.6f, Normal + Inverted);
}
bool USinoMudoRelicSubsystem::CanEnterInvertedCastle() const
{
    return (HasRelic(TEXT("truth_lenses")) || HasRelic(TEXT("REL_TRUTH_LENSES"))) &&\n        (HasRelic(TEXT("control_orb")) || HasRelic(TEXT("REL_CONTROL_ORB")));
}
int32 USinoMudoRelicSubsystem::GetDiscoveredRoomCount(bool bInverted) const
{
    return bInverted ? InvertedRooms.Num() : NormalRooms.Num();
}
