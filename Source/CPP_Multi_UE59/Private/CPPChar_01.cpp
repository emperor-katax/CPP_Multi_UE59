#include "CPPChar_01.h"
#include "Net/UnrealNetwork.h" // Required for DOREPLIFETIME

ACPPChar_01::ACPPChar_01(){
	PrimaryActorTick.bCanEverTick = true;

	
	bReplicates = true; 
	// in case of make an instance from an Actor class, this line is required in constructor
}

void ACPPChar_01::BeginPlay(){
	Super::BeginPlay();
	
}

void ACPPChar_01::Tick(float DeltaTime){
	Super::Tick(DeltaTime);

}

void ACPPChar_01::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent){
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void ACPPChar_01::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	// add Rep_Message property for getting replicated by the engine
	DOREPLIFETIME(ACPPChar_01, Message_Rep);
	DOREPLIFETIME(ACPPChar_01, ID_Rep);
}


///////////////////////////////////////////////////////	///////////// /////////////
///////////////////////////////////////////////////////	///////////// /////////////

// first step of replication of an "Action" in network. Call server to run replication functions 
void ACPPChar_01::DetectItem_01(int ID) {
	UE_LOG(LogTemp, Log, TEXT(" ktx || Char_01-->> I ----   DetectItem_01 called from BP"));
	Server_Detect_01(ID); // run server event
}

////////////////////////////////////////////////////////
//// SERVER  /// SERVER  //// SERVER  ///////////////////
//
bool ACPPChar_01::Server_Detect_01_Validate(int ID) {
	return true;
}

void ACPPChar_01::Server_Detect_01_Implementation(int ID) {
	UE_LOG(LogTemp, Log, TEXT(" ktx || Char_01-->> II ----   Server_Detect_01_Implementation called from SERVER"));
	
	// assign data to C++ replicated property 
	Message_Rep =TEXT("C++ var/prop replication.\n ID: ");
	Message_Rep = Message_Rep + FString::FromInt(ID);
	ID_Rep = ID;
	
	Multi_Detect_01(ID); // run multicast event
}

////////////////////////////////////////////////////////
// MULTICAST //// MULTICAST //// MULTICAST //////////////

bool ACPPChar_01::Multi_Detect_01_Validate(int ID) {
	return true;
}

void ACPPChar_01::Multi_Detect_01_Implementation(int ID) {
	UE_LOG(LogTemp, Log, TEXT(" ktx || Char_01-->> III ----   Char_01-->> Multi_Detect_01_Implementation ---  Multicast"));
	
	ActivateDetection(ID); // blueprint event call on each member in network -> server + client(s)
	MonitorNetworkData(); // C++ function call on each member in network -> server + client(s)	
}

////////////////////////////////////////////////////////
// This function will run on each client and also server
void ACPPChar_01::MonitorNetworkData() {
	ENetRole NetRoleState = GetLocalRole();
	UE_LOG(LogTemp, Error, TEXT(" ktx   ----------------------------------- "));
	UE_LOG(
		LogTemp, Warning, TEXT(" ktx   -- HasAuthority:          %s"),
		(HasAuthority() ? TEXT("true") : TEXT("false"))
	);
	UE_LOG(LogTemp, Warning, TEXT(" ktx   -- GetLocalRole()      %s"), *UEnum::GetValueAsString(NetRoleState));
	UE_LOG(LogTemp, Log, TEXT(" ktx       -- Actor name:         %s  "), *(this->GetName()));

	UE_LOG(LogTemp, Warning, TEXT(" ktx   -- Player ID :         %d"), this->GetPlayerState()->GetPlayerId());
	//UE_LOG(LogTemp, Warning, TEXT(" ktx   -- Player ID : %s"), *(this->GetPlayerState()->GetUniqueId()->ToString())); // <-- useful


	UE_LOG(LogTemp, Error, TEXT(" ktx   ----------------------------------- "));
	UE_LOG(LogTemp, Log, TEXT(" ktx		     "));
	UE_LOG(LogTemp, Log, TEXT(" ktx		     "));
	UE_LOG(LogTemp, Log, TEXT(" ktx		     "));

}

//void ACPP_Char_01::ActivateDetection_Implementation(const int& ID) {
//	UE_LOG(LogTemp, Log, TEXT("ktx    ---- Char_01-->> ActivateDetection "));
//}




