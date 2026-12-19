#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "DRFighterCharacter.generated.h"

class UMaterialInstanceDynamic;

UENUM(BlueprintType)
enum class EDRFighterKind : uint8 { Tanya, Sonya };

UCLASS()
class DARKREMASTER_API ADRFighterCharacter : public ACharacter
{
    GENERATED_BODY()
public:
    ADRFighterCharacter();
    virtual void Tick(float DeltaSeconds) override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    void ConfigureFighter(EDRFighterKind InKind, bool bInPlayerControlled);
    void SetOpponent(ADRFighterCharacter* InOpponent) { Opponent = InOpponent; }
    void ReceiveHit(float Damage, ADRFighterCharacter* Attacker);
    float GetHealthPercent() const { return Health / MaxHealth; }
    FText GetFighterName() const;
protected:
    virtual void BeginPlay() override;
private:
    UPROPERTY(VisibleAnywhere) TObjectPtr<USceneComponent> VisualRoot;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Torso;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Head;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> LeftArm;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> RightArm;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> LeftLeg;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> RightLeg;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Waist;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Scarf;
    UPROPERTY(EditAnywhere) EDRFighterKind FighterKind = EDRFighterKind::Tanya;
    UPROPERTY(EditAnywhere) bool bPlayerControlled = false;
    UPROPERTY(EditAnywhere) float MoveSpeed = 520.f;
    UPROPERTY(EditAnywhere) float MaxHealth = 100.f;
    float Health = 100.f;
    float AttackCooldown = 0.f;
    float HitFlashTime = 0.f;
    bool bBlocking = false;
    bool bAttacking = false;
    bool bAI = false;
    float AIThinkTime = 0.f;
    ADRFighterCharacter* Opponent = nullptr;
    UPROPERTY() TObjectPtr<UMaterialInstanceDynamic> BodyMaterial;
    void MoveForward(float Value);
    void BlockPressed();
    void BlockReleased();
    void LightAttack();
    void HeavyAttack();
    void BuildPlaceholderVisual();
    void ApplyFighterColors();
    void PerformAttack(float Damage, float Range, float Radius);
    void UpdateAI(float DeltaSeconds);
};
