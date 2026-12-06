/*
* Abstract weapon superclass that defines attributes inherited by all weapons
 */

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TimerManager.h"
#include "WeaponBase.generated.h"

class USkeletalMeshComponent;
class USceneComponent;
class USoundBase;
class ACharacter;

UCLASS(Abstract, Blueprintable)
class ZOMBIESURVIVALFYP_API AWeaponBase : public AActor
{
    GENERATED_BODY()

public:

    AWeaponBase();
    
    // Attaches the weapon to the character's skeletal mesh.
    bool EquipWeapon(ACharacter* NewOwner,
                     USkeletalMeshComponent* AttachMesh,
                     FName SocketName);

    // Returns whether the weapon is currently equipped.
    UFUNCTION(BlueprintPure, Category = "Weapon")
    bool IsEquipped() const;

protected:

    // Components

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon|Components")
    USkeletalMeshComponent* WeaponMesh;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon|Components")
    USceneComponent* MuzzlePoint;


    // Identification

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Identification")
    FText WeaponName;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Identification")
    FText WeaponDescription;


    // Damage

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Damage")
    float BaseDamage = 25.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Damage")
    float HeadshotMultiplier = 2.0f;


    // Ammo

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Ammunition")
    int32 MagazineCapacity = 12;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Ammunition")
    int32 MaxReserveAmmo = 48;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon|Ammunition")
    int32 CurrentAmmo = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon|Ammunition")
    int32 CurrentReserveAmmo = 0;


    // Performance

    // Maximum firing rate in rounds per minute.
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Performance")
    float FireRate = 300.0f;

    // Reload duration in seconds.
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Performance")
    float ReloadDuration = 1.5f;

    // Maximum firing distance in centimetres.
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Performance")
    float WeaponRange = 10000.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Performance")
    bool bIsAutomatic = false;


    // Accuracy

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Accuracy")
    float HipFireSpread = 2.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Accuracy")
    float AimSpread = 0.5f;


    // Recoil

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Recoil")
    float VerticalRecoil = 1.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Recoil")
    float HorizontalRecoil = 0.5f;

    // Mobility 

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Mobility")
    float MovementSpeedMultiplier = 1.0f;

    // Weapon States

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon|State")
    bool bIsReloading = false;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon|State")
    bool bIsEquipped = false;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon|State")
    bool bIsFiring = false;
    
    // Firing

    // Time at which the weapon last successfully fired.
    float LastFireTime = -1.0f;

    // Checks whether the weapon is currently able to fire.
    bool CanFire() const;
    
    //Reloading
    
    // Timer used to manage the duration of a reload.
    FTimerHandle ReloadTimerHandle;

    // Checks whether the weapon can currently be reloaded.
    bool CanReload() const;

    // Transfers reserve ammunition into the magazine
    // once the reload timer has completed.
    virtual void FinishReload();

    // Init

    virtual void BeginPlay() override;


public:

    // Weapon info

    UFUNCTION(BlueprintPure, Category = "Weapon")
    int32 GetCurrentAmmo() const;

    UFUNCTION(BlueprintPure, Category = "Weapon")
    int32 GetCurrentReserveAmmo() const;

    UFUNCTION(BlueprintPure, Category = "Weapon")
    int32 GetMagazineCapacity() const;

    UFUNCTION(BlueprintPure, Category = "Weapon")
    FText GetWeaponName() const;

    UFUNCTION(BlueprintPure, Category = "Weapon")
    float GetFireInterval() const;
    
    // Attempts to fire the weapon using the player's viewing direction.
    // Returns true if a shot was successfully fired.
    virtual bool Fire(const FVector& TraceStart, const FVector& TraceDirection);
    
    // Attempts to begin reloading the weapon.
    // Returns true if reloading successfully starts.
    virtual bool Reload();

    // Returns whether the weapon is currently reloading.
    UFUNCTION(BlueprintPure, Category = "Weapon")
    bool IsReloading() const;
};