#include "Breach.h"
#include "Camera/CameraComponent.h"
#include "Components/InputComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/DirectionalLight.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "GameFramework/PlayerStart.h"
#include "UObject/ConstructorHelpers.h"
#include "Modules/ModuleManager.h"

IMPLEMENT_PRIMARY_GAME_MODULE(FDefaultGameModuleImpl, FractureArena, "FractureArena");

ABreachPiece::ABreachPiece(){
 bReplicates=true;
 SetReplicateMovement(true);
 Body=CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Block"));
 SetRootComponent(Body);
 static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
 Body->SetStaticMesh(Cube.Object);
 Body->SetCollisionProfileName(TEXT("BlockAllDynamic"));
 Body->SetIsReplicated(true);
}
void ABreachPiece::Strike(){
 if(!HasAuthority() || Strength<=0 || --Strength>0)return;
 for(auto Child:Dependents)if(IsValid(Child.Get()))Child->Release();
 Destroy();
}
void ABreachPiece::Release(){
 if(!HasAuthority() || Strength<=0)return;
 Strength=0;
 for(auto Child:Dependents)if(IsValid(Child.Get()))Child->Release();
 Body->SetSimulatePhysics(true);
 Body->WakeAllRigidBodies();
 SetLifeSpan(6.f);
 ForceNetUpdate();
}
ABreachRunner::ABreachRunner(){
 auto Camera=CreateDefaultSubobject<UCameraComponent>(TEXT("Eyes"));
 Camera->SetupAttachment(GetRootComponent());
 Camera->SetRelativeLocation(FVector(0,0,64));
 Camera->bUsePawnControlRotation=true;
 auto Torso=CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Suit"));
 static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
 Torso->SetupAttachment(GetRootComponent());
 Torso->SetStaticMesh(Cube.Object);
 Torso->SetRelativeScale3D(FVector(.55,.55,1.72));
 Torso->SetCollisionEnabled(ECollisionEnabled::NoCollision);
 Torso->SetOwnerNoSee(true);
}
void ABreachRunner::SetupPlayerInputComponent(UInputComponent* Input){
 Super::SetupPlayerInputComponent(Input);
 Input->BindAxis("Forward",this,&ABreachRunner::Forward);
 Input->BindAxis("Right",this,&ABreachRunner::Right);
 Input->BindAxis("Aim",this,&ABreachRunner::Aim);
 Input->BindAxis("Turn",this,&ABreachRunner::Turn);
 Input->BindAction("Leap",IE_Pressed,this,&ABreachRunner::Leap);
 Input->BindAction("Shoot",IE_Pressed,this,&ABreachRunner::Shoot);
}
void ABreachRunner::Forward(float Axis){AddMovementInput(GetActorForwardVector(),Axis);}
void ABreachRunner::Right(float Axis){AddMovementInput(GetActorRightVector(),Axis);}
void ABreachRunner::Aim(float Axis){AddControllerPitchInput(Axis);}
void ABreachRunner::Turn(float Axis){AddControllerYawInput(Axis);}
void ABreachRunner::Leap(){Jump();}
void ABreachRunner::Shoot(){ServerShot();}
void ABreachRunner::ServerShot_Implementation(){
 const double Now=GetWorld()->GetTimeSeconds();
 if(Now<NextShot)return;
 NextShot=Now+.12;
 FHitResult Hit;
 FVector Eye=GetPawnViewLocation();
 FCollisionQueryParams Params;
 Params.AddIgnoredActor(this);
 if(GetWorld()->LineTraceSingleByChannel(Hit,Eye,Eye+GetBaseAimRotation().Vector()*6000,ECC_Visibility,Params)){
  if(auto Piece=Cast<ABreachPiece>(Hit.GetActor()))Piece->Strike();
 }
}
ABreachMode::ABreachMode(){DefaultPawnClass=ABreachRunner::StaticClass();}
void ABreachMode::InitGame(const FString& Map,const FString& Options,FString& Error){
 Super::InitGame(Map,Options,Error);
 auto World=GetWorld();
 auto Block=[World](FVector Pos,FVector Size,int32 HP,ABreachPiece* Parent=nullptr){
  FActorSpawnParameters Params;
  Params.SpawnCollisionHandlingOverride=ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
  auto Piece=World->SpawnActor<ABreachPiece>(Pos,FRotator::ZeroRotator,Params);
  Piece->SetActorScale3D(Size/100.);
  Piece->Strength=HP;
  if(Parent)Parent->Dependents.Add(Piece);
  return Piece;
 };
 Block(FVector(0,0,-25),FVector(4000,4000,50),-1);
 World->SpawnActor<ADirectionalLight>(FVector(0,0,900),FRotator(-55,25,0));
 for(int S:{-1,1}){
  World->SpawnActor<APlayerStart>(FVector(S*1100,60,105),FRotator(0,S>0?180:0,0));
  auto Root=Block(FVector(0,S*300,150),FVector(84,84,300),9);
  auto Deck=Block(FVector(0,S*300,315),FVector(598,598,30),12,Root);
  Block(FVector(0,S*300,645),FVector(598,598,30),12,Deck);
  for(int Face:{-1,1})for(int J=-2;J<=2;J++){
   Block(FVector(Face*285,S*300+120*J,150),FVector(28,118,300),3);
   if(J%2==0)Block(FVector(Face*285,S*300+120*J,480),FVector(28,118,300),3,Deck);
  }
  for(int J=1;J<=11;J++)Block(FVector(550-J*55,S*680,15*J),FVector(55,160,30*J),6);
 }
}
