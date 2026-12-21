//Name: ADRMachine.cpp
//November 30th 2026
//Description: This is the cpp file for the ADRMachine. We will use this to actually simulate the ADR loop. We are using FAA salt and we will be processing the 4 cycles here.
//Author: Process Adhikari
//Source: https://ntrs.nasa.gov/api/citations/20150011103/downloads/20150011103.pdf - Salt Pill 
//Source: https://www.ucl.ac.uk/mathematical-physical-sciences/sites/mathematical_physical_sciences/files/adr_presentation_compatibility_mode_.pdf - Logic of the ADR itself.

#include "ADRMachine.h"


double ADRPhysics::MagneticEntropy(const double x, const double J, const double magneticions) {

	if(std::abs(x) <= 1e-7){
		return magneticions*ADRPhysics::R*std::log((2.0*J)+1.0); //Base Boltzmann formula
	}


	//S(B,T) = ((x*coth(x)) - ((2*J + 1) * x * coth((2*J + 1) * x) + (log((sinh((2*J + 1)*x)/sinh(x))))));  Fix 2: turn sinh to not exceeded the 64 bit limit of the double. (2Jx)+ln(1-exp(-2(2J+1)x)) - ln(1-exp(-2x))
	return ((x*ADRPhysics::Coth(x)) - ((2*J + 1) * x * ADRPhysics::Coth((2*J + 1)*x)) + ((2*J*x)+std::log((1-std::exp(-2*(2*J + 1)*x)))-std::log((1-std::exp(-2*x)))))*(ADRPhysics::R*magneticions);
};

double ADRPhysics::EntropyBalanceTotal(const double EntropyMagnetic, const double EntropyLattice){
	//EntropyTotal = EntropyMagnetic + EntropyLattice
	return EntropyMagnetic + EntropyLattice;
};

double ADRPhysics::TemperatureDebyeCalculation(const double DebyeTemperature, const double EntropyLattice, const double magneticions){
	return std::cbrt((5.0*(DebyeTemperature*DebyeTemperature*DebyeTemperature)*EntropyLattice)/((4.0)*(ADRPhysics::pi4)*(magneticions)*(ADRPhysics::R)));
};

double ADRPhysics::Xwant(const double g, double MagnetField, const double Temperature){
	return (g*muB*MagnetField)/(kB*Temperature*2);
};

double ADRPhysics::TemperatureGuess(const double MagnetField, const double g, const double J, const double magneticions, const double DebyeTemperature, const double  TotalEntropyTarget, double T_low, double T_high){
	//Make a for loop to find the temperature that can satisfy the entropy balance equation.
	for (int i = 0; i< 50; i++){
		//The one things thats true is EntropyTotal in a Adiabati step is constant. Keep bisecting until we find the temperature that satisfies this 100% true conclusion.
		const double T_mid = (T_low + T_high)/2.0;
		const double x = ADRPhysics::Xwant(g, MagnetField, T_mid);
		const double EntropyMagnetic = ADRPhysics::MagneticEntropy(x, J, magneticions);
		const double EntropyLattice = (4*ADRPhysics::pi4*magneticions*ADRPhysics::R*(T_mid*T_mid*T_mid))/(5*(DebyeTemperature*DebyeTemperature*DebyeTemperature));
		const double TotalEntropy = ADRPhysics::EntropyBalanceTotal(EntropyMagnetic, EntropyLattice);
		if (TotalEntropy > TotalEntropyTarget){
			T_high = T_mid;
		}
		else if (TotalEntropy < TotalEntropyTarget){
			T_low = T_mid;
		}
		else {
			return T_mid;
		}
	}
	return (T_low + T_high)/2.0;

};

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
	
	//States constants of Qin and Qout of the system
	HeatSwitch.Qrejected = 0;
	SaltPill.Qabsorbed = 0;

	//Find Slattice using Slattice = 4pi^4nR(T^3) / 5(Debyes^3)
	SaltPill.EntropyLattice = (4*ADRPhysics::pi4*SaltPill.magneticions*ADRPhysics::R*(SaltPill.Temperature*SaltPill.Temperature*SaltPill.Temperature))/(5*(SaltPill.DebyeTemperature*SaltPill.DebyeTemperature*SaltPill.DebyeTemperature));
	SaltPill.MagneticEntropy = SaltPill.magneticions*ADRPhysics::R*std::log((2*SaltPill.J)+1); //Boltz Man formula Smag(0) = nRln(2J+1) 
	CurrentStage = EADRStage::IsothermalMagnetization;
}

// Called every frame
void UADRMachine::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{Super::TickComponent(DeltaTime, TickType, ThisTickFunction);


//------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	//Stage 1-2 Isothermal magnetization Expect Salt: entropy decreases, temperature constant, magneticfield increases | Expect Body: Disconnected | HeatSwitch On | Action: Expell the salts heat by turning on the heatswitch

	if (CurrentStage == EADRStage::IsothermalMagnetization){
	Magnet.MagnetField += FVector(0,0,Magnet.TickSpeed);
	
	
	HeatSwitch.bisOpen = true; //Turn on the heat switch to expell heat from the salt pill to the body
	IntermediateValue.MagneticEntropyLast = SaltPill.MagneticEntropy;
	//Use Brilloun formula to find entropy of the magnetic field
	const double Xval = ADRPhysics::Xwant(SaltPill.g, Magnet.MagnetField.Size(), SaltPill.Temperature);
	SaltPill.MagneticEntropy = ADRPhysics::MagneticEntropy(Xval, SaltPill.J, SaltPill.magneticions);
	
	//Use Q = TdeltaSmag to find the total heat transfer of the system
	double Qloss = SaltPill.Temperature*(SaltPill.MagneticEntropy-IntermediateValue.MagneticEntropyLast);
	HeatSwitch.Qrejected -= Qloss; //Exit energy when heat switch to open

	

	if (Magnet.MagnetField.Size() >= 3.0){
		Magnet.MagnetField = FVector(0,0,3.0); //Floating Point prescision check

	//Set up constant to showcase a refrence point of the entropy prior to going to a adiabatic cycle.
		HeatSwitch.bisOpen = false; //Turn off the heat switch to expell heat from the salt pill to the body
		SaltPill.EntropyLattice = (4*ADRPhysics::pi4*SaltPill.magneticions*ADRPhysics::R*(SaltPill.Temperature*SaltPill.Temperature*SaltPill.Temperature))/(5*(SaltPill.DebyeTemperature*SaltPill.DebyeTemperature*SaltPill.DebyeTemperature));
		IntermediateValue.MagneticEntropy2 = SaltPill.MagneticEntropy;
		IntermediateValue.TotalEntropy2 = ADRPhysics::EntropyBalanceTotal(SaltPill.MagneticEntropy, SaltPill.EntropyLattice);
		CurrentStage = EADRStage::AdiabaticDemagnetization;
	}
}

	
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	//Stage 2-3  Adiabatic demagnetization Expect Salt: entropy constant, temperature decreases, magneticfield decreases | Expect Body: Disconnected | HeatSwitch Off | Action:
	
	else if (CurrentStage == EADRStage::AdiabaticDemagnetization){
	
	Magnet.MagnetField -= FVector(0,0,Magnet.TickSpeed);
	
	//Fix 3: LatticeEntropy goes negative since Magnetic Entropy is greater than the total entropy. We must do Bisecting method to find the temperature of the salt pill as a guess and check method.
	double TemperatureGuess = ADRPhysics::TemperatureGuess(Magnet.MagnetField.Size(), SaltPill.g, SaltPill.J, SaltPill.magneticions, SaltPill.DebyeTemperature, IntermediateValue.TotalEntropy2, 1e-9, 10);
	SaltPill.Temperature = TemperatureGuess;

	//Use Brilloun formula to find entropy of the magnetic field
	const double Xval = ADRPhysics::Xwant(SaltPill.g, Magnet.MagnetField.Size(), SaltPill.Temperature);
	SaltPill.MagneticEntropy = ADRPhysics::MagneticEntropy(Xval, SaltPill.J,SaltPill.magneticions);
	
	//Use the entropy balance formula to find the lattice entropy of the third state based on the final magnetic entropy [Sl2 + Sb2 = Sl3 + Sb3 -> Sl3 = Sl2 + Sb2 - Sb3]
	double LatticeEntropy3 = IntermediateValue.TotalEntropy2 - SaltPill.MagneticEntropy;
	
	SaltPill.EntropyLattice = LatticeEntropy3;

	
	
	if (Magnet.MagnetField.Size() <= 0.120){
		Magnet.MagnetField = FVector(0,0,0.120); //Floating Point prescision check
		IntermediateValue.MagneticEntropyLast = SaltPill.MagneticEntropy; //Debug 2 fix make sure this is here so we get a correct entropy going into stage 3-4
		CurrentStage = EADRStage::IsothermalDemagnetization;
	}
}
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	//Stage 3-4 Isothermal demagnetization Expect Salt: entropy increases, temperature constant, magneticfield decreases | Expect Body: Connected | HeatSwitch Off | Action: Cool the body down

	else if(CurrentStage == EADRStage::IsothermalDemagnetization){

	Magnet.MagnetField -= FVector(0,0,Magnet.TickSpeed);
	
	IntermediateValue.MagneticEntropyLast = SaltPill.MagneticEntropy;
	//Use Brilloun formula to find entropy of the magnetic field
	const double Xval = ADRPhysics::Xwant(SaltPill.g, Magnet.MagnetField.Size(), SaltPill.Temperature);
	SaltPill.MagneticEntropy = ADRPhysics::MagneticEntropy(Xval, SaltPill.J, SaltPill.magneticions);

	//Use Q = TdeltaSmag to find the total heat transfer of the system
	double Qgain = SaltPill.Temperature*(SaltPill.MagneticEntropy-IntermediateValue.MagneticEntropyLast);

	SaltPill.Qabsorbed += Qgain;

	

	if (Magnet.MagnetField.Z <= 0.000){
		//Set up constant to showcase a refrence point of the entropy prior to going to a adiabatic cycle.
		Magnet.MagnetField = FVector(0,0,0.000); //Floating Point prescision check
		IntermediateValue.MagneticEntropy4 = SaltPill.MagneticEntropy;
		SaltPill.EntropyLattice = (4*ADRPhysics::pi4*SaltPill.magneticions*ADRPhysics::R*(SaltPill.Temperature*SaltPill.Temperature*SaltPill.Temperature))/(5*(SaltPill.DebyeTemperature*SaltPill.DebyeTemperature*SaltPill.DebyeTemperature));
		IntermediateValue.TotalEntropy4 = ADRPhysics::EntropyBalanceTotal(SaltPill.MagneticEntropy, SaltPill.EntropyLattice);
		CurrentStage = EADRStage::AdiabaticMagnetization;
	
	}
	}

//------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	//Stage 4-1 Adiabatic magnetization Expect Salt: entropy constant, temperature increases, magnetic field increases | Expect Body: Disconnected | HeatSwitch Off | Action: Make the magnetic entropy decrease inside the salt pill. This preps it for 4-1
	else if (CurrentStage == EADRStage::AdiabaticMagnetization){

	Magnet.MagnetField += FVector(0,0,Magnet.TickSpeed);
	
	//Fix 3: LatticeEntropy goes negative since Magnetic Entropy is greater than the total entropy. We must do Bisecting method to find the temperature of the salt pill as a guess and check method.
	double TemperatureGuess = ADRPhysics::TemperatureGuess(Magnet.MagnetField.Size(), SaltPill.g, SaltPill.J, SaltPill.magneticions, SaltPill.DebyeTemperature, IntermediateValue.TotalEntropy4, 1e-9, 10);
	SaltPill.Temperature = TemperatureGuess;

	//Use Brilloun formula to find entropy of the magnetic field
	const double Xval = ADRPhysics::Xwant(SaltPill.g, Magnet.MagnetField.Size(), SaltPill.Temperature);
	SaltPill.MagneticEntropy = ADRPhysics::MagneticEntropy(Xval, SaltPill.J,SaltPill.magneticions);
	
	//Use the entropy balance formula to find the lattice entropy of the third state based on the final magnetic entropy [Sl2 + Sb2 = Sl3 + Sb3 -> Sl3 = Sl2 + Sb2 - Sb3]
	double LatticeEntropy1 = IntermediateValue.TotalEntropy4 - SaltPill.MagneticEntropy;
	
	SaltPill.EntropyLattice = LatticeEntropy1;
	if (SaltPill.Temperature >= 1.5){
		SaltPill.Temperature = 1.5; //Floating Point prescision check
		CurrentStage = EADRStage::IsothermalMagnetization;
	}
}



	//Hold time can be added here?
	
}

