// Fill out your copyright notice in the Description page of Project Settings.


#include "GA_LeapSlam.h"
#include "GameFramework/Character.h"
#include "LeapSlamAbilityProj/Abilities/PlayerAttributes.h"
#include "Abilities/Tasks/AbilityTask_ApplyRootMotionJumpForce.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "Engine/OverlapResult.h"
#include "Kismet/GameplayStatics.h"

void UGA_LeapSlam::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	if (auto PlayerCharacter = Cast<ACharacter>(ActorInfo->AvatarActor.Get()))
	{
        FRotator Rotation = PlayerCharacter->GetActorRotation();

        float Distance = 250.f;
        float Height = 60.f;
        float AttackSpeed = 1.f;

        if (UAbilitySystemComponent* PlayerASC = ActorInfo->AbilitySystemComponent.Get())
        {
            AttackSpeed = PlayerASC->GetNumericAttribute(
                UPlayerAttributes::GetAttackSpeedAttribute());
        }

        float AttackModifier = (1 + AttackSpeed) * (1 /( (1 / AttackSpeed) + 0.55f));  //using formula from Leap WIki
        UE_LOG(LogTemp, Error, TEXT("get attack modifer %f"), AttackModifier);              // (1 + G) * 1/(1/w) + 0.55
        float Duration = InitialSpeed / AttackModifier;
        Duration = FMath::Clamp(Duration, 1.f, 5.f);
        UE_LOG(LogTemp, Error, TEXT("duration %f"), Duration);                             

        UAbilityTask_ApplyRootMotionJumpForce* LeapArcJumpTask =
            UAbilityTask_ApplyRootMotionJumpForce::ApplyRootMotionJumpForce(
                this,
                FName(TEXT("LeapSlam")),
                Rotation,           
                Distance,           
                Height,             
                Duration,          
                0.1f,               
                true,               
                ERootMotionFinishVelocityMode::SetVelocity,
                FVector::ZeroVector,
                0.f,
                nullptr,            
                nullptr             
            );

        LeapArcJumpTask->OnFinish.AddDynamic(this, &UGA_LeapSlam::OnLandedToFloor);
        LeapArcJumpTask->ReadyForActivation();
	}
	
}
void UGA_LeapSlam::OnLandedToFloor()
{
    UE_LOG(LogTemp, Error, TEXT("Landed on Floor now AREA of Damage applying"));

    ACharacter* Character = Cast<ACharacter>(GetAvatarActorFromActorInfo());
    if (!Character->IsValidLowLevel()) return;
 
    FVector Location = Character->GetActorLocation();
    float Radius = 300.f;

    TArray<FOverlapResult> Overlaps;

    FCollisionShape Shape = FCollisionShape::MakeSphere(Radius);
    FCollisionQueryParams Params;
    Params.AddIgnoredActor(Character);

    GetWorld()->OverlapMultiByChannel(
        Overlaps,
        Location,
        FQuat::Identity,
        ECC_Pawn,
        Shape,
        Params
    );

    for (auto& Result : Overlaps)
    {
        AActor* TargetActor = Result.GetActor();
        
        if (!TargetActor)
            continue;

        UAbilitySystemComponent* SourceAbComp = GetAbilitySystemComponentFromActorInfo();
        UAbilitySystemComponent* TargetAbComp =
            UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(TargetActor);

        if (SourceAbComp && TargetAbComp)
        {
            FGameplayEffectContextHandle Context = SourceAbComp->MakeEffectContext();
            Context.AddSourceObject(this);

            FGameplayEffectSpecHandle SpecHandle =
                SourceAbComp->MakeOutgoingSpec(DamageEffectClass, 1.f, Context);
           
            if (SpecHandle.IsValid())
            {
                UE_LOG(LogTemp, Error, TEXT("Applying Damage"));
                SourceAbComp->ApplyGameplayEffectSpecToTarget(
                    *SpecHandle.Data.Get(),
                    TargetAbComp
                );
            }
        }
    }

    EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}
// Launch Character is not optimal here, Root motion jump force is better suited
/*
void UGA_LeapSlam::PerformLeapAttack()
{
	// provide an arc force to character -> up and forward
	FVector LaunchVelocity = FVector(GetActorForwardVector() * 500.f);

	LaunchCharacter(LaunchVelocity, true, true);
}
*/