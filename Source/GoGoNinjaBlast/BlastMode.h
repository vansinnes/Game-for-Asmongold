#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/HUD.h"
#include "BlastMode.generated.h"

class UAudioComponent;
class USoundWaveProcedural;
class UTexture2D;
struct FBlastSession;

UCLASS()
class GOGONINJABLAST_API ABlastMode : public AGameModeBase
{
    GENERATED_BODY()
  public:
    ABlastMode();
};

UCLASS()
class GOGONINJABLAST_API ABlastHUD : public AHUD
{
    GENERATED_BODY()
  public:
    virtual void BeginPlay() override;
    virtual void DrawHUD() override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

  private:
    TSharedPtr<FBlastSession> Session;
    UPROPERTY(Transient)
    TArray<TObjectPtr<UTexture2D>> Textures;
    UPROPERTY(Transient)
    TObjectPtr<USoundWaveProcedural> Stream;
    UPROPERTY(Transient)
    TObjectPtr<UAudioComponent> Speaker;
};
