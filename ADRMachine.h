//Name: ADRMachine.h 
//November 30th 2026
//Author: Process Adhikari
//Description: This is the header file for the ADRMachine. It has the declarations needed to begin the ADR loop. We are using FAA salt and making the actual cycle in ADRMachine.cpp. This is a Actor Component so it will attach to a body actor.
#pragma once

#include <cmath>
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Math/Vector.h"
#include "Math/UnrealMathUtility.h"
#include "ADRMachine.generated.h"



namespace ADRPhysics{
		inline constexpr double kB = 1.380649e-23; //Boltzmann constant
		inline constexpr double muB = 9.2740100783e-24; //Bohr magneton
		inline constexpr double R = 8.314462618; //Gas constant
		inline constexpr double pi = 3.1415926535897932384626433832795028841971693993751058209749445923078164062862089986280348253421170679821480865132823066470938446095505822317253594081284811174502841027019385211055596446229489549303819644288109756659334461284756482337867831652712019091456485669234603486104543266482133936072602491412737245870066063155881748815209209628292540917153643678925903600113305305488204665213841469519415116094330572703657595919530921861173819326117931051185480744623799627495673518857527248912279381830119491298336733624406566430860213949463952247371907021798609437027705392171762931767523846748184676694051320005681271452635608277857713427577896091736371787214684409012249534301465495853710507922796892589235420199561121290219608640344181598136297747713099605187072113499999983729780499510597317328160963185950244594553469083026425223082533446850352619311881710100031378387528865875332083814206171776691473035982534904287554687311595628638823537875937519577818577805321712268066130019278766111959092164201989; //pi
		inline constexpr double pi4 = 97.409091034002437236440332688705111249727585672685421691467859389970855456827196190121867234752992550969173251723846817312566441711304081435380316324459728637900513281975332639356986134355774624381196; //pi4

		FORCEINLINE double Coth(const double x) {
			if (std::abs(x) < 1e-7){
				return 1.0 / std::tanh(1e-7);
			}
			return 1.0 / std::tanh(x);
		};

		double MagneticEntropy(const double x, const double J, const double magneticions);

		double EntropyBalanceTotal(const double MagneticEntropy, const double LatticeEntropy);

		double TemperatureDebyeCalculation(const double DebyeTemperature, const double LatticeEntropy, const double magneticions);

		double Xwant(const double g, const double MagnetField, const double Temperature);

		double TemperatureGuess(const double MagnetField, const double g, const double J, const double magneticions, const double DebyeTemperature, const double TotalEntropyTarget, const double T_low, const double T_high);
};

USTRUCT(BlueprintType)
struct FSaltPill{
	GENERATED_BODY()
	
	//Type FAA: Ferric Ammonium Alum FeNH4(SO4)2 * 12H2O)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ADR|Saltpill")
    double Temperature = 1.5; //Kelvin
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ADR|Saltpill")
    double MagneticEntropy = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ADR|Saltpill")
    double magneticions = 1.0; //mols
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ADR|Saltpill")
    double TemperatureFinal = 0.6; //Kelvin
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ADR|Saltpill")
	double EntropyLattice = 0.005; //J/(mol*K)

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ADR|Saltpill")
	double Qabsorbed = 0;


    //Salt pill specific constant (Based on type of salt)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ADR|Saltpill")
    double g = 2; //Spectroscopic Splitting Factor
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ADR|Saltpill")
    double J = 5.0/2.0; //
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ADR|Saltpill")
	double DebyeTemperature = 82.3; //Kelvin
};


USTRUCT(BlueprintType)
struct FMagnet{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ADR|Magnet")
	FVector MagnetField = FVector(0,0,0);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ADR|Magnet")
	double distancefrompill = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ADR|Magnet")
    double Heatcapacity = 0.1; 


	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ADR|Magnet")
    double TickSpeed = 0.001; //Changing Magnet field speed 
};


USTRUCT(BlueprintType)
struct FHeatSwitch {
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HeatSwitch")
	double HeatCapacity = 0.1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HeatSwitch")
	bool bisOpen = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HeatSwitch")
	double thermalconductivity = 0.1; 

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HeatSwitch")
	double Qrejected = 0.0;

};

USTRUCT(BlueprintType)
struct FIntermediateVal {
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "IntermediateValue")
	double MagneticEntropy2 = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "IntermediateValue")
	double TotalEntropy2 = 0; 

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "IntermediateValue")
	double MagneticEntropy4 = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "IntermediateValue")
	double TotalEntropy4 = 0; 

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "IntermediateValue")
	double MagneticEntropyLast = 0;
};

//Finate State Machines allow for the code to remember what stat state it is
UENUM(BlueprintType)
enum class EADRStage : uint8{
	IsothermalMagnetization UMETA(DisplayName = "1-2 Isothermal Magnetization"),
	AdiabaticDemagnetization UMETA(DisplayName = "2-3 Adiabatic Demagnetization"),
	IsothermalDemagnetization UMETA(DisplayName = "3-4 Isothermal Demagnetization"),
	AdiabaticMagnetization UMETA(DisplayName = "4-1 Adiabatic Magnetization"),

};


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class ADRPROJECT_API UADRMachine : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ADR")
	FSaltPill SaltPill;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ADR")
	FMagnet Magnet;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ADR")
	FHeatSwitch HeatSwitch;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ADR")
	FIntermediateVal IntermediateValue;
	// Sets default values for this component's properties

	//Ill not use these properites for now. I want the code to accurate change first.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ADR")
	EADRStage CurrentStage = EADRStage::IsothermalMagnetization;

	UADRMachine();
	

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
