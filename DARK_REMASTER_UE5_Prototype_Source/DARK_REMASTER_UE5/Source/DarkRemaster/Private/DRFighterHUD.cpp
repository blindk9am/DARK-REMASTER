#include "DRFighterHUD.h"
#include "DRGameMode.h"
#include "DRFighterCharacter.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "CanvasItem.h"
#include "Engine/Font.h"

void ADRFighterHUD::DrawHUD()
{
    Super::DrawHUD();
    if (!Canvas) return;
    ADRGameMode* GM = GetWorld()->GetAuthGameMode<ADRGameMode>();
    if (!GM) return;
    const float W = Canvas->SizeX, H = Canvas->SizeY;
    UFont* Font = GEngine->GetLargeFont();
    auto DrawBar = [this](float X, float Y, float Width, float Percent, FLinearColor Color) {
        FCanvasTileItem Back(FVector2D(X,Y), FVector2D(Width,22), FLinearColor(.025f,.02f,.025f,1)); Back.BlendMode = SE_BLEND_Translucent; Canvas->DrawItem(Back);
        FCanvasTileItem Fill(FVector2D(X+3,Y+3), FVector2D((Width-6)*FMath::Clamp(Percent,0.f,1.f),16), Color); Fill.BlendMode = SE_BLEND_Translucent; Canvas->DrawItem(Fill);
    };
    ADRFighterCharacter* P = GM->GetPlayerFighter(); ADRFighterCharacter* E = GM->GetEnemyFighter();
    DrawBar(48,38,W*.38f,P?P->GetHealthPercent():1.f,FLinearColor(.15f,.78f,.24f));
    DrawBar(W*.54f,38,W*.38f,E?E->GetHealthPercent():1.f,FLinearColor(.15f,.78f,.24f));
    Canvas->SetDrawColor(FColor(245,225,190));
    Canvas->DrawText(Font,TEXT("TANYA"),55,66,1.15f,1.15f);
    Canvas->DrawText(Font,TEXT("SONYA"),W-150,66,1.15f,1.15f);
    const FString Timer = FString::Printf(TEXT("%02d"),GM->GetTimeRemaining());
    float TW=0,TH=0; Canvas->StrLen(Font,Timer,TW,TH); Canvas->DrawText(Font,Timer,(W-TW)/2,25,1.7f,1.7f);
    Canvas->DrawText(Font,FString::Printf(TEXT("ROUND %d"),GM->GetRoundNumber()),48,H-58,1.f,1.f);
    Canvas->DrawText(Font,TEXT("DARK REMASTER  |  PROTOTYPE"),W-310,H-58,.8f,.8f);
}
