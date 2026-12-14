// Fill out your copyright notice in the Description page of Project Settings.


#include "MySwitch.h"
//#include "MyGimmickInterface.h"

// Sets default values
AMySwitch::AMySwitch()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	DefaultSceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("DefaultSceneRoot"));
	SetRootComponent(DefaultSceneRoot);

	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMesh->SetupAttachment(RootComponent);

	BoxCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxCollision"));
	BoxCollision->SetupAttachment(RootComponent);
	BoxCollision->SetGenerateOverlapEvents(true);
	BoxCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);

	LineBatcher = CreateDefaultSubobject<ULineBatchComponent>(TEXT("LineBatcher"));
}

// Called when the game starts or when spawned
void AMySwitch::BeginPlay()
{
	Super::BeginPlay();
	
	BoxCollision->OnComponentBeginOverlap.AddDynamic(
		this,
		&AMySwitch::OnBeginOverlap
	);
}

// Called every frame
void AMySwitch::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	IMyIntaractableInterface* Interactable = Cast<IMyIntaractableInterface>(TargetActor);

	if (Interactable)
	{
		if (Interactable->GetIsMoving())
		{
			LineBatcher->Flush();

			LineBatcher->DrawLine(
				GetActorLocation(),
				TargetActor->GetActorLocation(),
				FLinearColor::Green,
				SDPG_World,
				3.0f,
				-1.0f
			);

			bIsDrawing = true;
		}
		else
		{

			if (bIsDrawing)
			{
				LineBatcher->Flush();
				bIsDrawing = false;
			}
		}
	}

}

// BoxCollisionにOverlapしたらTargetActorのInterfaceから処理を呼び出す

void AMySwitch::OnBeginOverlap(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult
)
{

	if (!OtherActor)
	{
		return;
	}

	IMyIntaractableInterface* Interactable = Cast<IMyIntaractableInterface>(TargetActor);

	if (Interactable)
	{
		Interactable->Interact();
	}
}

void AMySwitch::DrawConnectingLine()
{

}

