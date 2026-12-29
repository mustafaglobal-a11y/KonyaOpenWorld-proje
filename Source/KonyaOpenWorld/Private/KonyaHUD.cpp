#include "KonyaHUD.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "GameFramework/PlayerController.h"

void AKonyaHUD::DrawHUD()
{
    Super::DrawHUD();
    if (!Canvas) return;
    UFont* Font = GEngine ? GEngine->GetLargeFont() : nullptr;
    if (!Font) return;
    const float W = Canvas->SizeX;
    DrawText(TEXT("KONYA  |  ACIK DUNYA"), FLinearColor(0.95f, 0.88f, 0.68f), 36.0f, 28.0f, Font, 0.75f);
    DrawText(TEXT("W A S D: Hareket / Surus     Mouse: Kamera     SPACE: Ziplama     E: Etkilesim / Arac"), FLinearColor::White, 36.0f, 62.0f, Font, 0.48f);
    DrawText(TEXT("KONYA MERKEZ  -  KESIF MODU"), FLinearColor(0.70f, 0.86f, 0.75f), W - 360.0f, 28.0f, Font, 0.5f);
}