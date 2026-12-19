#include "DRGameMode.h"
#include "DRPlayerController.h"
#include "DRFighterHUD.h"
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/DirectionalLight.h"
#include "Engine/PointLight.h"
#include "UObject/ConstructorHelpers.h"

ADRGameMode::ADRGameMode()
{
    PrimaryActorTick.bCanEverTick = true;
    PlayerControllerClass = ADRPlayerController::StaticClass();
    HUDClass = ADRFighterHUD::StaticClass();
    DefaultPawnClass = nullptr;
}

void ADRGameMode::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    UpdateRound(DeltaSeconds);
}

void ADRGameMode::BeginPlay()
{
    Super::BeginPlay();
    SetupArena();
    FActorSpawnParameters Spawn;
    Spawn.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
    PlayerFighter = GetWorld()->SpawnActor<ADRFighterCharacter>(ADRFighterCharacter::StaticClass(), FVector(-260,0,110), FRotator::ZeroRotator, Spawn);
    EnemyFighter = GetWorld()->SpawnActor<ADRFighterCharacter>(ADRFighterCharacter::StaticClass(), FVector(260,0,110), FRotator(0,180,0), Spawn);
    if (PlayerFighter) PlayerFighter->ConfigureFighter(EDRFighterKind::Tanya, true);
    if (EnemyFighter) EnemyFighter->ConfigureFighter(EDRFighterKind::Sonya, false);
    if (PlayerFighter) PlayerFighter->SetOpponent(EnemyFighter);
    if (EnemyFighter) EnemyFighter->SetOpponent(PlayerFighter);
    if (APlayerController* PC = GetWorld()->GetFirstPlayerController()) {
        if (PlayerFighter) PC->Possess(PlayerFighter);
        ACameraActor* Cam = GetWorld()->SpawnActor<ACameraActor>(ACameraActor::StaticClass(), FVector(0,-1250,430), FRotator(-12,90,0), Spawn);
        if (Cam) PC->SetViewTarget(Cam);
    }
}

ADRFighterCharacter* ADRGameMode::GetOpponentFor(const ADRFighterCharacter* Fighter) const
{
    return Fighter == PlayerFighter ? EnemyFighter : PlayerFighter;
}

void ADRGameMode::SetupArena()
{
    UStaticMesh* Cube = Cast<UStaticMesh>(StaticLoadObject(UStaticMesh::StaticClass(), nullptr, TEXT("/Engine/BasicShapes/Cube.Cube")));
    if (!Cube) return;
    FActorSpawnParameters Params;
    AActor* FloorActor = GetWorld()->SpawnActor<AActor>();
    UStaticMeshComponent* Floor = NewObject<UStaticMeshComponent>(FloorActor, TEXT("ArenaFloor"));
    FloorActor->SetRootComponent(Floor); Floor->SetStaticMesh(Cube);
    Floor->SetWorldScale3D(FVector(15.f,5.f,.25f)); Floor->SetWorldLocation(FVector(0,0,-18)); Floor->RegisterComponent();
    Floor->SetCollisionProfileName(TEXT("BlockAll"));
    for (int32 Side : {-1,1}) {
        AActor* WallActor = GetWorld()->SpawnActor<AActor>();
        UStaticMeshComponent* Wall = NewObject<UStaticMeshComponent>(WallActor, TEXT("ArenaWall"));
        WallActor->SetRootComponent(Wall); Wall->SetStaticMesh(Cube);
        Wall->SetWorldScale3D(FVector(.35f,5.f,4.f)); Wall->SetWorldLocation(FVector(Side*760.f,0,350)); Wall->RegisterComponent();
        Wall->SetCollisionProfileName(TEXT("BlockAll"));
        APointLight* Light = GetWorld()->SpawnActor<APointLight>(FVector(Side*520.f,-180.f,300.f), FRotator::ZeroRotator);
        if (Light) { Light->SetLightColor(Side < 0 ? FLinearColor(1.f,.32f,.08f) : FLinearColor(.12f,.25f,1.f)); Light->SetIntensity(9000.f); Light->SetAttenuationRadius(900.f); }
    }
}

void ADRGameMode::UpdateRound(float DeltaSeconds)
{
    RoundTime = FMath::Max(0.f, RoundTime - DeltaSeconds);
}
