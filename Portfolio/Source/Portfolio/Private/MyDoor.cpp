// Fill out your copyright notice in the Description page of Project Settings.


#include "MyDoor.h"

// Sets default values
AMyDoor::AMyDoor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	DefaultSceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("DefaultSceneRoot"));
	SetRootComponent(DefaultSceneRoot);

	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMesh->SetupAttachment(RootComponent);

}

// Called when the game starts or when spawned
void AMyDoor::BeginPlay()
{
	Super::BeginPlay();

	TargetPositionZ = GetActorLocation().Z + 300.0f;

}

// Called every frame
void AMyDoor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bIsMoving)
	{
		return;
	}

	// 移動処理

	if (GetActorLocation().Z < TargetPositionZ)
	{
		AddActorWorldOffset(FVector(0, 0, 1.0f));
	}

	if (GetActorLocation().Z >= TargetPositionZ)
	{
		FVector Location = GetActorLocation();
		Location.Z = TargetPositionZ;
		SetActorLocation(Location);
		bIsMoving = false;
	}

}

void AMyDoor::Interact()
{
	bIsMoving = true;
}

bool AMyDoor::GetIsMoving()
{
	return bIsMoving;
}
