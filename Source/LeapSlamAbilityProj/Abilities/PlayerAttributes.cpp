// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerAttributes.h"
#include "Net/UnrealNetwork.h"
#include "GameplayEffectExtension.h"

void UPlayerAttributes::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UPlayerAttributes, Health);
	DOREPLIFETIME(UPlayerAttributes, Mana);
}

void UPlayerAttributes::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
    Super::PostGameplayEffectExecute(Data);
    
    if (Data.EvaluatedData.Attribute == GetDamageAttribute())
    {
        float LocalDamage = GetDamage();
        UE_LOG(LogTemp, Error, TEXT("local damage %f"), LocalDamage);

        SetDamage(0.f);

        if (LocalDamage > 0.f)
        {
            float NewHealth = GetHealth() - LocalDamage;
            SetHealth(FMath::Clamp(NewHealth, 0.f, GetMaxHealth()));
        }
        UE_LOG(LogTemp, Error, TEXT("get health %f"), GetHealth());
        if (GetHealth() <= 0.f)
        {
            AActor* Owner = GetOwningActor();
            if (Owner)
            {
                Owner->Destroy();
            }
        }
    }
}
