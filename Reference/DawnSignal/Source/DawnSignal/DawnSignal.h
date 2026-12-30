#pragma once
#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "GameFramework/GameModeBase.h"
#include "Game.h"
#include "DawnSignal.generated.h"
UCLASS()
class DAWNSIGNAL_API ADawnSignalHUD : public AHUD {
    GENERATED_BODY()
public:
    ADawnSignalHUD();
    virtual void Tick(float Seconds) override;
    virtual void DrawHUD() override;
private:
    Studio::Pad Control;
    Studio::Game Session;
    double Debt=0;
};
UCLASS()
class DAWNSIGNAL_API ADawnSignalGameMode : public AGameModeBase {
    GENERATED_BODY()
public:
    ADawnSignalGameMode();
};
