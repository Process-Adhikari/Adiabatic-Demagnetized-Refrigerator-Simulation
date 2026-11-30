//Author: Process Adhikari
//Name: ADRMachine.cpp
//November 30th 2026
//Description: This is the cpp file for the ADRMachine. We will use this to actually simulate the ADR loop. We are using FAA salt and we will be processing the 4 cycles here.

//Source: https://ntrs.nasa.gov/api/citations/20150011103/downloads/20150011103.pdf - Salt Pill 
//Source: https://www.ucl.ac.uk/mathematical-physical-sciences/sites/mathematical_physical_sciences/files/adr_presentation_compatibility_mode_.pdf - Logic of the ADR itself.

#include "ADRMachine.h"


double ADRPhysics::MagneticEntropy(const double x, const double J) {
	return x;
}

// Sets default values for this component's properties
UADRMachine::UADRMachine()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UADRMachine::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UADRMachine::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	//This code will Simulate a adiabatic demagnetization refridgerator

	//Stage 1-2 Isothermal magnetization Expect Salt: entropy decreases, temperature constant, magneticfield increases | Expect Body: Disconnected | HeatSwitch On | Action: Expell the salts heat by turning on the heatswitch
	
	//Stage 2-3  Adiabatic demagnetization Expect Salt: entropy constant, temperature decreases, magneticfield decreases | Expect Body: Disconnected | HeatSwitch Off | Action:
	
	//Stage 3-4 Isothermal dsgnetization Expect Salt: entropy increases, temperature constant, magneticfield decreases | Expect Body: Connected | HeatSwitch Off | Action: Cool the body down

	//Stage 4-1 Adiabatic magnetization Expect Salt: entropy constant, temperature increases, magnetic field increases | Expect Body: Disconnected | HeatSwitch Off | Action: Make the magnetic entropy decrease inside the salt pill. This preps it for 4-1

	
	


	
}

