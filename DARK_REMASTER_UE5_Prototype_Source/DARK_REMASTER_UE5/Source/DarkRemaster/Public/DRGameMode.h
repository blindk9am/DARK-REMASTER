#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "DRFighterCharacter.h"
#include "DRGameMode.generated.h"

UCLASS()
class DARKREMASTER_API ADRGameMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    ADRGameMode();
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    ADRFighterCharacter* GetOpponentFor(const ADRFighterCharacter* Fighter) const;
    ADRFighterCharacter* GetPlayerFighter() const { return PlayerFighter; }
    ADRFighterCharacter* GetEnemyFighter() const { return EnemyFighter; }
    int32 GetTimeRemaining() const { return FMath::Max(0, FMath::CeilToInt(RoundTime)); }
    int32 GetRoundNumber() const { return RoundNumber; }
private:
    UPROPERTY() TObjectPtr<ADRFighterCharacter> PlayerFighter;
    UPROPERTY() TObjectPtr<ADRFighterCharacter> EnemyFighter;
    float RoundTime = 99.f;
    int32 RoundNumber = 1;
    void SetupArena();
    void UpdateRound(float DeltaSeconds);
};
