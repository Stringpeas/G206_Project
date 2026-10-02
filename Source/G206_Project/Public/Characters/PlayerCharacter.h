// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues

#pragma once

#include "CoreMinimal.h"
#include "InputActionValue.h"
#include "Characters/BaseCharacter.h"
#include "PlayerCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;

class UInputMappingContext;
class UInputAction;

UCLASS()
class G206_PROJECT_API APlayerCharacter : public ABaseCharacter
{
	GENERATED_BODY()

private:
	
	//===Weapon...? TODO i think players only need this but we'll see
	UPROPERTY(EditAnywhere, Category = Combat)
	EWeaponType WeaponType = EWeaponType::Unarmed;
	
	//===CAMERA===
	UPROPERTY(VisibleAnywhere, Category = Camera)
	TObjectPtr<USpringArmComponent> SpringArm;
	UPROPERTY(VisibleAnywhere, Category = Camera)
	TObjectPtr<UCameraComponent> Camera;
	//======
	
	//===INPUT===
	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<UInputMappingContext> MappingContext;
	
	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<UInputAction> MovementAction;
	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<UInputAction> LookAction;
	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<UInputAction> JumpAction;
	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<UInputAction> InteractAction;
	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<UInputAction> AttackAction;
	//======
	
public:
	
	APlayerCharacter();

	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
protected:
	
	virtual void BeginPlay() override;
	virtual void NotifyControllerChanged() override;

	//===INPUT===
	void Input_Move(const FInputActionValue& val);
	void Input_Look(const FInputActionValue& val);
	void Input_Jump();
	void Input_Interact();
	void Input_Attack();
	
	//======
	
public:
	
	//===SETTERS GETTERS
	virtual EWeaponType GetWeaponType() const override{return WeaponType;}

	UFUNCTION(BlueprintCallable, Exec, Category = Combat)
	void SetWeaponType(EWeaponType NewWeaponType) {WeaponType = NewWeaponType;}
	
	
	
};
