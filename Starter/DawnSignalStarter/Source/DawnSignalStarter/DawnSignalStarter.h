#pragma once
#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "GameFramework/GameModeBase.h"
#include "Game.h"
#include "DawnSignalStarter.generated.h"
UCLASS()
class DAWNSIGNALSTARTER_API ADawnSignalStarterHUD : public AHUD {
    GENERATED_BODY()
public:
    ADawnSignalStarterHUD();
    virtual void Tick(float Seconds) override;
    virtual void DrawHUD() override;
private:
    Studio::Pad Control;
    Studio::Game Session;
    double Debt=0;
};
UCLASS()
class DAWNSIGNALSTARTER_API ADawnSignalStarterGameMode : public AGameModeBase {
    GENERATED_BODY()
public:
    ADawnSignalStarterGameMode();
};
