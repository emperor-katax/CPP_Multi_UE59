#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"

#include "GameFramework/PlayerState.h" // must be inculded for PlayerState->GetPlayerId();  

#include "CPPChar_01.generated.h"

UCLASS()
class CPP_MULTI_UE59_API ACPPChar_01 : public ACharacter
{
	GENERATED_BODY()

public:
	ACPPChar_01();

	//////// event replication //////////////////////////////
	// CPP_Char_01 event 
	UFUNCTION(BlueprintImplementableEvent, Category = "Char_01 Event")
	void ActivateDetection(const int& ID);

	// CPP_Char_01 function 
	UFUNCTION(BlueprintCallable, Category = "Char_01 Function")
	void DetectItem_01(int ID);

	//////// property replication ///////////////////////////
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Char_01 var/prop")
	FString Message_Rep = "--";

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Char_01 var/prop")
	int ID_Rep = 0;

	//// must be implemented to support base/parent class replication functionality 
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;



protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	// 3 functions on Server
	UFUNCTION(Server, Reliable, WithValidation)
	void Server_Detect_01(int ID);
	bool Server_Detect_01_Validate(int ID);
	void Server_Detect_01_Implementation(int ID);

	// 3 functions on multicast
	UFUNCTION(NetMulticast, Reliable, WithValidation)
	void Multi_Detect_01(int ID);
	bool Multi_Detect_01_Validate(int ID);
	void Multi_Detect_01_Implementation(int ID);

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

private:
	void MonitorNetworkData();

};

// https://www.youtube.com/watch?v=JOJP0CvpB8w // <-- useful 
// https://www.youtube.com/watch?v=yuBcDji2b3Q
// C++ RPC - Remote Procedure Call
// https://dev.epicgames.com/documentation/en-us/unreal-engine/remote-procedure-calls-in-unreal-engine
// https://cedric-neukirchen.net/docs/multiplayer-compendium/remote-procedure-calls/
// C++ Networked Physics
// https://dev.epicgames.com/documentation/en-us/unreal-engine/remote-procedure-calls-in-unreal-engine
// UFUNCTION 
// https://unreal.gg-labs.com/quick-reference/the-ufunction-macro

