
#include <iostream>
#include <Eigen/Dense>
#include <vector>
#include <fstream>
#include <chrono>
#include <cmath>

//Source: https://ntrs.nasa.gov/api/citations/20150011103/downloads/20150011103.pdf - Salt Pill | 
//Source: https://www.ucl.ac.uk/mathematical-physical-sciences/sites/mathematical_physical_sciences/files/adr_presentation_compatibility_mode_.pdf - Logic of the ADR itself.

//Some salt pill types: (MAS) Manganese Ammonium Tutton salt, (FAA) Ferric Ammonium Alum, (CPA) potassium chrome alum, (CMN) Cerium magesium nitrate
//Chosen Salt: FAA - Ferric Ammonium Alum | Constants: J = 5/2, g = 2, Tn(K) = ~0.03

//C++ seems to have no coth(x) we'll just make one.
double coth(double x) {
    return 1/tanh(x);
};

struct Saltpill{
    Eigen::Vector3d magnet;
    double Temperature;
    double MagneticEntropy;
    double magneticions; //mols
    double TemperatureFinal;

    //Salt pill specific constant (Based on type of salt)
    double g = 2;
    double J = 5.0/2.0;

};

struct Magnet{
    
    Eigen::Vector3d magnetfield;
    Eigen::Vector3d magnetfieldfinal;
    double distancefrompill;
    double Heatcapacity;

};

struct HeatSwitch{
    bool isopen;
    double thermalconductivity = 0.1;
};

struct Body{
    double Temperature;
    double Heatcapacity; 
};
int main() {
//This code will Simulate a adiabatic demagnetization refridgerator 
    double Timestep = 100;
    //Fetch the structs
    Saltpill pill;
    Magnet magnet;
    HeatSwitch heatswitch;
    Body body;
    double b = 0.1;
    
    magnet.magnetfield = Eigen::Vector3d(0,0,b); //T
    heatswitch.isopen = false;

    //Constants needed for the simulation
    pill.Temperature = 2.7; //Kelvin
    body.Temperature = 10; 
    double boltzmannconstant = 1.380649e-23; 
    double bohrmagneton = 9.2740100783e-24;
    double R = 8.314462618;

    //1-2 Isothermal magnetization Expect Salt: entropy decreases, temperature constant, magneticfield increases | Expect Body: Disconnected | HeatSwitch On | Action: Expell the salts heat by turning on the heatswitch
        
    //2-3 Adiabatic demagnetization Expect Salt: entropy constant, temperature decreases, magneticfield decreases | Expect Body: Disconnected | HeatSwitch Off | Action: 

    double EntropyBT = 0.0;

    while (magnet.magnetfield.z() > b / 2) {

        //Slowly lowering the field and using a relationship formula to guess the pill temperature final at the end until process is good.
        magnet.magnetfieldfinal = Eigen::Vector3d(0,0,b-0.01);
        pill.TemperatureFinal = pill.Temperature * (magnet.magnetfieldfinal.norm()/magnet.magnetfield.norm());
        pill.Temperature= pill.TemperatureFinal;

        //Formula of the cooling of the paramagnetic salt pill is given by the equation: S(B,T)/R = ln((sinh(2J+1)x/2)/sinh(x/2))+ xcoth(x/2)/2 - (2J+1).x.coth((2J+1)x/2)/2 | x = g(beta)B/kT | S = entropy | R = gas constant | B = magnetic field | T = temperature | g = Spectroscopic splitting factor | beta = Bohr Magneton | k = Boltzmann constant | J = total angular momentum (quantum #) 
    double x = (pill.g * bohrmagneton * magnet.magnetfield.norm() / (boltzmannconstant * pill.Temperature*2));

        //Magnetic Entropy Formula
    EntropyBT = ((x*coth(x)) - ((2*pill.J+1)*x*coth((2*pill.J+1)*x))+ (log((sinh((2*pill.J+1)*x)/sinh(x)))))*R;
    magnet.magnetfield = magnet.magnetfieldfinal;
    std::cout << EntropyBT << "Kj/mol*K" << std::endl;  

    }

    //3-4 Isothermal dsgnetization Expect Salt: entropy increases, temperature constant, magneticfield decreases | Expect Body: Connected | HeatSwitch Off | Action: Cool the body down

    double TotalEntropy = 0.01;
    double EntropyLattice = TotalEntropy - EntropyBT;
    
    
    while (body.Temperature > 0.03)
    {
    magnet.magnetfieldfinal = Eigen::Vector3d(0,0,b-0.01);
    pill.TemperatureFinal = pill.Temperature * (magnet.magnetfieldfinal.norm()/magnet.magnetfield.norm());

        
    //Formula of the cooling of the paramagnetic salt pill is given by the equation: S(B,T)/R = ln((sinh(2J+1)x/2)/sinh(x/2))+ xcoth(x/2)/2 - (2J+1).x.coth((2J+1)x/2)/2 | x = g(beta)B/kT | S = entropy | R = gas constant | B = magnetic field | T = temperature | g = Spectroscopic splitting factor | beta = Bohr Magneton | k = Boltzmann constant | J = total angular momentum (quantum #) 
    double x = (pill.g * bohrmagneton * magnet.magnetfield.norm() / (boltzmannconstant * pill.Temperature*2));

        //Magnetic Entropy Formula
    EntropyBT = ((x*coth(x)) - ((2*pill.J+1)*x*coth((2*pill.J+1)*x))+ (log((sinh((2*pill.J+1)*x)/sinh(x)))))*R;
    std::cout << EntropyBT << "Kj/mol*K" << std::endl;     
    //For Adiabatic systems this is important since EntropyBT + EntropyThermal = EntropyBT + EntropyThermal must stay consistently true.

    double EntropyLatticeFinal = TotalEntropy - EntropyBT;

    magnet.magnetfield = magnet.magnetfieldfinal;

    pill.Temperature= pill.TemperatureFinal;
    
    double Q = pill.magneticions*pill.Temperature*(EntropyLatticeFinal-EntropyLattice);
    
    double bodyTemperaturechange  = Q/body.Heatcapacity;

    body.Temperature -= bodyTemperaturechange;

    };

    //4-1 Adiabatic magnetization Expect Salt: entropy constant, temperature increases, magnetic field increases | Expect Body: Disconnected | HeatSwitch Off | Action: Make the magnetic entropy decrease inside the salt pill. This preps it for 4-1


    }
