#include "DRFighterCharacter.h"
#include "DRGameMode.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"
#include "DrawDebugHelpers.h"

ADRFighterCharacter::ADRFighterCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    GetCapsuleComponent()->InitCapsuleSize(42.f, 92.f);
    GetCharacterMovement()->GravityScale = 2.2f;
    GetCharacterMovement()->MaxWalkSpeed = MoveSpeed;
    GetCharacterMovement()->bOrientRotationToMovement = false;
    bUseControllerRotationYaw = false;
    BuildPlaceholderVisual();
}

void ADRFighterCharacter::BuildPlaceholderVisual()
{
    static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (!SphereMesh.Succeeded() || !CubeMesh.Succeeded()) return;
    VisualRoot = CreateDefaultSubobject<USceneComponent>(TEXT("VisualRoot"));
    VisualRoot->SetupAttachment(GetRootComponent());
    auto MakePart = [this](const TCHAR* Name, UStaticMesh* Mesh, FVector Location, FVector Scale) {
        UStaticMeshComponent* Part = CreateDefaultSubobject<UStaticMeshComponent>(Name);
        Part->SetupAttachment(VisualRoot);
        Part->SetStaticMesh(Mesh);
        Part->SetRelativeLocation(Location);
        Part->SetRelativeScale3D(Scale);
        Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        return Part;
    };
    Torso = MakePart(TEXT("Torso"), CubeMesh.Object, FVector(0,0,0), FVector(.48f,.30f,.78f));
    Head = MakePart(TEXT("Head"), SphereMesh.Object, FVector(0,0,83), FVector(.34f,.34f,.34f));
    LeftArm = MakePart(TEXT("LeftArm"), CubeMesh.Object, FVector(0,-29,22), FVector(.19f,.18f,.66f));
    RightArm = MakePart(TEXT("RightArm"), CubeMesh.Object, FVector(0,29,22), FVector(.19f,.18f,.66f));
    LeftLeg = MakePart(TEXT("LeftLeg"), CubeMesh.Object, FVector(0,-15,-63), FVector(.22f,.22f,.72f));
    RightLeg = MakePart(TEXT("RightLeg"), CubeMesh.Object, FVector(0,15,-63), FVector(.22f,.22f,.72f));
    Waist = MakePart(TEXT("Waist"), CubeMesh.Object, FVector(0,0,-34), FVector(.51f,.34f,.23f));
    Scarf = MakePart(TEXT("Scarf"), CubeMesh.Object, FVector(-23,0,-28), FVector(.10f,.40f,.60f));
    ApplyFighterColors();
}

void ADRFighterCharacter::ApplyFighterColors()
{
    const FLinearColor Main = FighterKind == EDRFighterKind::Tanya ? FLinearColor(0.035f,0.025f,0.018f) : FLinearColor(0.035f,0.12f,0.055f);
    const FLinearColor Accent = FighterKind == EDRFighterKind::Tanya ? FLinearColor(0.72f,0.42f,0.08f) : FLinearColor(0.08f,0.24f,0.12f);
    auto Tint = [](UStaticMeshComponent* Part, FLinearColor Color) {
        if (!Part) return;
        UMaterialInstanceDynamic* Mat = Part->CreateAndSetMaterialInstanceDynamic(0);
        if (Mat) Mat->SetVectorParameterValue(TEXT("Color"), Color);
    };
    Tint(Torso, Main); Tint(Head, FLinearColor(0.32f,0.19f,0.13f));
    Tint(LeftArm, Accent); Tint(RightArm, Accent); Tint(LeftLeg, Main); Tint(RightLeg, Main);
    Tint(Waist, Accent); Tint(Scarf, FighterKind == EDRFighterKind::Tanya ? FLinearColor(0.42f,0.015f,0.025f) : Accent);
}

void ADRFighterCharacter::ConfigureFighter(EDRFighterKind InKind, bool bInPlayerControlled)
{
    FighterKind = InKind; bPlayerControlled = bInPlayerControlled; bAI = !bInPlayerControlled;
    ApplyFighterColors();
}

void ADRFighterCharacter::BeginPlay()
{
    Super::BeginPlay();
    if (ADRGameMode* GM = GetWorld()->GetAuthGameMode<ADRGameMode>()) Opponent = GM->GetOpponentFor(this);
}

FText ADRFighterCharacter::GetFighterName() const
{
    return FighterKind == EDRFighterKind::Tanya ? FText::FromString(TEXT("TANYA")) : FText::FromString(TEXT("SONYA"));
}

void ADRFighterCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    AttackCooldown = FMath::Max(0.f, AttackCooldown - DeltaSeconds);
    HitFlashTime = FMath::Max(0.f, HitFlashTime - DeltaSeconds);
    if (Opponent && IsValid(Opponent)) {
        const float Direction = Opponent->GetActorLocation().X - GetActorLocation().X;
        SetActorRotation(FRotator(0.f, Direction >= 0.f ? 0.f : 180.f, 0.f));
    }
    if (bAI) UpdateAI(DeltaSeconds);
}

void ADRFighterCharacter::SetupPlayerInputComponent(UInputComponent* Input)
{
    Super::SetupPlayerInputComponent(Input);
    Input->BindAxis(TEXT("FighterMove"), this, &ADRFighterCharacter::MoveForward);
    Input->BindAction(TEXT("LightAttack"), IE_Pressed, this, &ADRFighterCharacter::LightAttack);
    Input->BindAction(TEXT("HeavyAttack"), IE_Pressed, this, &ADRFighterCharacter::HeavyAttack);
    Input->BindAction(TEXT("Block"), IE_Pressed, this, &ADRFighterCharacter::BlockPressed);
    Input->BindAction(TEXT("Block"), IE_Released, this, &ADRFighterCharacter::BlockReleased);
}

void ADRFighterCharacter::MoveForward(float Value)
{
    if (FMath::Abs(Value) > KINDA_SMALL_NUMBER && !bAttacking) AddActorWorldOffset(FVector(Value * MoveSpeed * GetWorld()->GetDeltaSeconds(),0,0), true);
}
void ADRFighterCharacter::BlockPressed() { bBlocking = true; }
void ADRFighterCharacter::BlockReleased() { bBlocking = false; }
void ADRFighterCharacter::LightAttack() { if (AttackCooldown <= 0.f) PerformAttack(8.f, 145.f, 72.f); }
void ADRFighterCharacter::HeavyAttack() { if (AttackCooldown <= 0.f) PerformAttack(16.f, 175.f, 90.f); }

void ADRFighterCharacter::PerformAttack(float Damage, float Range, float Radius)
{
    AttackCooldown = Damage > 10.f ? .72f : .38f;
    bAttacking = true;
    const FVector Start = GetActorLocation() + FVector(0,0,45);
    const FVector End = Start + GetActorForwardVector() * Range;
    FCollisionShape Shape = FCollisionShape::MakeSphere(Radius);
    FCollisionQueryParams Params(SCENE_QUERY_STAT(FighterAttack), false, this);
    TArray<FOverlapResult> Hits;
    GetWorld()->OverlapMultiByChannel(Hits, End, FQuat::Identity, ECC_Pawn, Shape, Params);
    for (const FOverlapResult& Hit : Hits) {
        if (ADRFighterCharacter* Victim = Cast<ADRFighterCharacter>(Hit.GetActor())) Victim->ReceiveHit(Damage, this);
    }
    GetWorldTimerManager().SetTimerForNextTick([this]() { bAttacking = false; });
}

void ADRFighterCharacter::ReceiveHit(float Damage, ADRFighterCharacter* Attacker)
{
    if (bBlocking && Attacker) {
        const FVector ToAttacker = (Attacker->GetActorLocation() - GetActorLocation()).GetSafeNormal();
        if (FVector::DotProduct(GetActorForwardVector(), ToAttacker) > .25f) Damage *= .25f;
    }
    Health = FMath::Max(0.f, Health - Damage);
    HitFlashTime = .12f;
    if (Health <= 0.f) DisableInput(nullptr);
}

void ADRFighterCharacter::UpdateAI(float DeltaSeconds)
{
    if (!Opponent || Opponent->GetHealthPercent() <= 0.f || Health <= 0.f) return;
    AIThinkTime -= DeltaSeconds;
    const float Distance = FMath::Abs(Opponent->GetActorLocation().X - GetActorLocation().X);
    if (Distance > 150.f) AddActorWorldOffset(FVector(FMath::Sign(Opponent->GetActorLocation().X - GetActorLocation().X) * MoveSpeed * .48f * DeltaSeconds,0,0), true);
    else if (AIThinkTime <= 0.f) {
        AIThinkTime = FMath::FRandRange(.35f,.85f);
        if (FMath::FRand() < .28f) { bBlocking = true; GetWorldTimerManager().SetTimerForNextTick([this]() { bBlocking = false; }); }
        else PerformAttack(FMath::FRand() < .65f ? 7.f : 13.f, 150.f, 75.f);
    }
}
