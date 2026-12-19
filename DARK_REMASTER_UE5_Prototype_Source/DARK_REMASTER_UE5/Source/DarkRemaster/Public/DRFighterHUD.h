#pragma once
#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "DRFighterHUD.generated.h"
UCLASS()
class DARKREMASTER_API ADRFighterHUD : public AHUD
{
    GENERATED_BODY()
public:
    virtual void DrawHUD() override;
};
