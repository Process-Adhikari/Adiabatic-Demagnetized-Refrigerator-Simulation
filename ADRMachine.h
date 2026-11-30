// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Math/Vector.h"
#include <cmath>
#include "ADRMachine.generated.h"



namespace ADRPhysics{
		inline constexpr double kB = 1.380649e-23; //Boltzmann constant
		inline constexpr double muB = 9.2740100783e-24; //Bohr magneton
		inline constexpr double R = 8.314462618; //Gas constant

		FORCEINLINE double Coth(const double x) {
			return 1.0 / std::tanh(x);
		}
};

USTRUCT(BlueprintType)
struct FSaltPill{
	GENERATED_BODY()
	
	//Type FAA: Ferric Ammonium Alum
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ADR|Saltpill")
    double Temperature = 0.3;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ADR|Saltpill")
    double MagneticEntropy = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ADR|Saltpill")
    double magneticions = 10; //mols
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ADR|Saltpill")
    double TemperatureFinal = 0.6;

    //Salt pill specific constant (Based on type of salt)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ADR|Saltpill")
    double g = 2;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ADR|Saltpill")
    double J = 5.0/2.0;
};


USTRUCT(BlueprintType)
struct FMagnet{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ADR|Magnet")
	FVector MagnetFieldFinal = FVector(0,0,0);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ADR|Magnet")
	FVector MagnetFieldInitial = FVector(0,0,0);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ADR|Magnet")
	double distancefrompill = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ADR|Magnet")
    double Heatcapacity = 0.1; 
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
	// Sets default values for this component's properties
	UADRMachine();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
