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

class AItem;

UCLASS()
class G206_PROJECT_API APlayerCharacter : public ABaseCharacter
{
	GENERATED_BODY()

private:
	
	//===Weapon...? TODO i think players only need this but we'll see
	UPROPERTY(EditAnywhere, Category = Combat)
	EWeaponType WeaponType = EWeaponType::Unarmed;
	
	//===INTERACTABLE===
	float TraceLength = 800.f;
	float TraceSphereRadius = 35.f;
	float InteractRange = 300.f;
	
	TWeakObjectPtr<AActor> HoveredActor;
	//======
	
	//===ITEMS===
	UPROPERTY(VisibleAnywhere, Replicated, Category = Item)
	TObjectPtr<AItem> MainHandItem = nullptr;
	UPROPERTY(VisibleAnywhere, Replicated, Category = Item)
	TObjectPtr<AItem> OffHandItem = nullptr;
	//======
	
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
	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<UInputAction> DropItemAction;
	//======
	
public:
	
	APlayerCharacter();

	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	//===REPLICATION
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	//===
	
protected:
	
	virtual void BeginPlay() override;
	virtual void NotifyControllerChanged() override;

	//===INPUT===
	void Input_Move(const FInputActionValue& val);
	void Input_Look(const FInputActionValue& val);
	void Input_Jump();
	void Input_Interact();
	void Input_Attack();
	void Input_DropItem();
	//======
	
	//===INTERACTABLE===
	bool InteractWithActorInView();
	void UpdateHover();
	//===
	
	//===ITEMS===
	void PickUpItem(AItem* Item);
	void StowOrEquipItem();
	void DropItem();
	void DropMainHandItem();
	void DropOffHandItem();
	//===
	
	//===SERVER RPC===
	UFUNCTION(Server, Reliable)
	void Server_PickUpItem(AItem* Item);
	
	UFUNCTION(Server, Reliable)
	void Server_StowOrEquipItem();
	
	UFUNCTION(Server, Reliable)
	void Server_DropItem();
public:
	
	//===SETTERS GETTERS
	virtual EWeaponType GetWeaponType() const override{return WeaponType;}

	UFUNCTION(BlueprintCallable, Exec, Category = Combat)
	void SetWeaponType(EWeaponType NewWeaponType) {WeaponType = NewWeaponType;}
	
	FORCEINLINE AItem* GetMainHandItem() const { return MainHandItem; }
	FORCEINLINE AItem* GetOffHandItem() const { return OffHandItem; }

};
