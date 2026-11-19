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
class UInteractableComponent;

class UAnimMontage;

class ARoom;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnRoomPicked, int32, Index);

UCLASS()
class G206_PROJECT_API APlayerCharacter : public ABaseCharacter
{
	GENERATED_BODY()

private:
	
	//===INTERACTABLE===
	float TraceLength = 800.f;
	float TraceSphereRadius = 35.f;
	float InteractRange = 205.f;

	TWeakObjectPtr<AActor> HoveredActor;
	
	UPROPERTY(VisibleAnywhere, Category = Components)
	TObjectPtr<UInteractableComponent> InteractableComponent;
	//======
	
	//===ITEMS===
	UPROPERTY(VisibleAnywhere, ReplicatedUsing = OnRep_MainHandItem, Category = Item)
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
	TObjectPtr<UInputAction> InteractHoldAction;
	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<UInputAction> AttackAction;
	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<UInputAction> DropItemAction;
	//======
	
	//===ACTION MONTAGES===
	UPROPERTY(EditDefaultsOnly, Category = Animations)
	TObjectPtr<UAnimMontage> SwapStowEquipMontage;
	UPROPERTY(EditDefaultsOnly, Category = Animations)
	TObjectPtr<UAnimMontage> GrabMontage;
	UPROPERTY(EditDefaultsOnly, Category = Animations)
	TObjectPtr<UAnimMontage> DropMontage;
	UPROPERTY(EditDefaultsOnly, Category = Animations)
	TObjectPtr<UAnimMontage> InteractHoldMontage;
	//======
	
	//===PRIVATE ITEM FUNCTIONS===
	void PickUpItem(AItem* Item);
	void StowOrEquipItem();
	void DropItem();
	void DropMainHandItem();
	void DropOffHandItem();
	
	void UpdateRotationMode();
	//===

public:
	
	APlayerCharacter();

	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	virtual void HandleLifeStateChanged(ELifeState NewLifeState) override;
	
	//===REPLICATION
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	
	//room choices ui x blueprint
	UFUNCTION(Client, Reliable)
	void Client_ShowRoomChoicesUI(const TArray<TSubclassOf<ARoom>>& Choices, EDoorDir Dir);
	UFUNCTION(BlueprintImplementableEvent)
	void ShowRoomChoicesUI(const TArray<TSubclassOf<ARoom>>& Choices, EDoorDir Dir);
	UFUNCTION(Server, Reliable, BlueprintCallable)
	void Server_PickRoom(int32 Index);

	UPROPERTY(BlueprintAssignable)
	FOnRoomPicked OnRoomPicked;
	
	//retry ui x blueprint
	UFUNCTION(Client, Reliable)
	void Client_ShowRetryUI();
	UFUNCTION(BlueprintImplementableEvent)
	void ShowRetryUI();
	UFUNCTION(Server, Reliable, BlueprintCallable)
	void Server_Retry();
	
	
	UFUNCTION(BlueprintImplementableEvent)
	void UpdateInteractPrompt(const FString& Prompt);

	//===
	
	
protected:
	
	virtual void BeginPlay() override;
	virtual void NotifyControllerChanged() override;

	//===INPUT===
	void Input_Move(const FInputActionValue& val);
	void Input_Look(const FInputActionValue& val);
	void Input_Jump();
	void Input_Interact();
	void Input_InteractHold();
	void Input_UseItem();
	void Input_DropItem();
	//======
	
	//===INTERACTABLE===
	bool InteractWithActorInView();
	void UpdateHover();
	
	UFUNCTION()
	void HandleHoldCompleted(AActor* Interactor);
	//===
	
	//===RPCs ETC===
	UFUNCTION(Server, Reliable)
	void Server_PickUpItem(AItem* Item);
	UFUNCTION(Server, Reliable)
	void Server_StowOrEquipItem();
	UFUNCTION(Server, Reliable)
	void Server_DropItem();
	UFUNCTION(Server, Reliable)
	void Server_UseItem();
	UFUNCTION(Server, Reliable)
	void Server_HoldInteract(AActor* Target);
	UFUNCTION(NetMulticast, Reliable)
	void Multicast_PlayMontage(UAnimMontage* Montage, FName SectionName);
	
	UFUNCTION()
	void OnRep_MainHandItem();
	//===
	
	
public:
	
	//===SETTERS GETTERS
	virtual EHoldType GetHoldType() const override;
	
	FORCEINLINE AItem* GetMainHandItem() const { return MainHandItem; }
	FORCEINLINE AItem* GetOffHandItem() const { return OffHandItem; }
	
};
