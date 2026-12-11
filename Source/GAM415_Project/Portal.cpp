// Fill out your copyright notice in the Description page of Project Settings.


#include "Portal.h"
#include "GAM415_ProjectCharacter.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
APortal::APortal()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	boxComp = CreateDefaultSubobject<UBoxComponent>(TEXT("Box Component"));
	sceneCapture = CreateDefaultSubobject<USceneCaptureComponent2D>(TEXT("Scene Capture"));
	arrowComp = CreateDefaultSubobject<UArrowComponent>(TEXT("Arrow Component"));

	RootComponent = boxComp;
	mesh->SetupAttachment(boxComp);
	sceneCapture->SetupAttachment(RootComponent);
	arrowComp->SetupAttachment(RootComponent);

	mesh->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);

}

// Called when the game starts or when spawned
void APortal::BeginPlay()
{
	Super::BeginPlay();
	boxComp->OnComponentBeginOverlap.AddDynamic(this, &APortal::OnOverlapBegin);
	mesh->SetHiddenInSceneCapture(true);
	mesh->CastShadow = false;

	if (mat)
	{
		mesh->SetMaterial(0, mat);
	}
	
}

// Called every frame
void APortal::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (OtherPortal)
	{
		UpdatePortals();
	}

}

void APortal::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AGAM415_ProjectCharacter* playerChar = Cast<AGAM415_ProjectCharacter>(OtherActor);

	if (playerChar)
	{
		if (OtherPortal)
		{
			if (!playerChar->isTeleporting)
			{
				//sets the isTeleporting bool to true
				playerChar->isTeleporting = true;
				//teleports the player to the other portal's location and rotation
				FVector newLocation = OtherPortal->arrowComp->GetComponentLocation() + OtherPortal->GetActorForwardVector() * 100.0f;
				FRotator newRotation = OtherPortal->GetActorRotation();
				playerChar->SetActorLocationAndRotation(newLocation, newRotation);


				//sets the isTeleporting bool to false after a short delay
				FTimerHandle TimerHandle;
				FTimerDelegate TimerDelegate;
				TimerDelegate.BindUFunction(this, "SetBool", playerChar);
				GetWorld()->GetTimerManager().SetTimer(TimerHandle, TimerDelegate, 1.0f, false);
			}
		}
	}

}

// Sets the isTeleporting bool to false
void APortal::SetBool(AGAM415_ProjectCharacter* player)
{
	if (player) 
	{
		player->isTeleporting = false;
	}
}

void APortal::UpdatePortals()
{
	FVector Location = this->GetActorLocation() - OtherPortal->GetActorLocation();
	FVector camLocation = UGameplayStatics::GetPlayerCameraManager(GetWorld(), 0)->GetTransformComponent()->GetComponentLocation();
	FRotator camRotation = UGameplayStatics::GetPlayerCameraManager(GetWorld(), 0)->GetTransformComponent()->GetComponentRotation();
	FVector combinedLocation = camLocation + Location;

	sceneCapture->SetWorldLocationAndRotation(combinedLocation, camRotation);


}

