#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GameFramework/GameModeBase.h"
#include "Breach.generated.h"

UCLASS()
class ABreachPiece : public AActor {
 GENERATED_BODY()
public:
 ABreachPiece();
 UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Body;
 UPROPERTY() TArray<TObjectPtr<ABreachPiece>> Dependents;
 int32 Strength=3;
 void Strike();
 void Release();
};

UCLASS()
class ABreachRunner : public ACharacter {
 GENERATED_BODY()
public:
 ABreachRunner();
 virtual void SetupPlayerInputComponent(UInputComponent* Input) override;
private:
 void Forward(float Axis);
 void Right(float Axis);
 void Aim(float Axis);
 void Turn(float Axis);
 void Leap();
 void Shoot();
 UFUNCTION(Server,Reliable) void ServerShot();
 double NextShot=0;
};

UCLASS()
class ABreachMode : public AGameModeBase {
 GENERATED_BODY()
public:
 ABreachMode();
 virtual void InitGame(const FString& Map,const FString& Options,FString& Error) override;
};
