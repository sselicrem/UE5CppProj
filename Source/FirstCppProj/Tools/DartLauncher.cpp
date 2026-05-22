// Fill out your copyright notice in the Description page of Project Settings.


#include "DartLauncher.h"
#include "Kismet/KismetMathLibrary.h"
#include "EnhancedInputComponent.h"
#include "FirstCppProj/AdventureCharacter.h"
#include "FirstCppProj/FirstPersonProjectile.h"

void ADartLauncher::Use()
{
	GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow, TEXT("Using the dart launcher!"));
	if (const auto World = GetWorld(); World && ProjectileClass)
	{
		const auto TargetPosition = OwningCharacter->GetCameraTargetLocation();
		const auto SocketLocation = ToolMeshComponent->GetSocketLocation("Muzzle");
		const auto SpawnRotation = UKismetMathLibrary::FindLookAtRotation(SocketLocation, TargetPosition);
		const auto SpawnLocation = SocketLocation + UKismetMathLibrary::GetForwardVector(SpawnRotation) * 10.f;
		
		FActorSpawnParameters ActorSpawnParams;
		ActorSpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButDontSpawnIfColliding;
		
		World->SpawnActor<AFirstPersonProjectile>(ProjectileClass, SpawnLocation, SpawnRotation, ActorSpawnParams);
	}
}

void ADartLauncher::BindInputAction(const UInputAction* ActionToBind)
{
	if (auto PlayerController = Cast<APlayerController>(OwningCharacter->GetController()))
	{
		if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerController->InputComponent))
		{
			EnhancedInputComponent->BindAction(ActionToBind, ETriggerEvent::Triggered, this, &ADartLauncher::Use);
		}
	}
}
