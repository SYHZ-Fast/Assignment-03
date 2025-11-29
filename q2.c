#include <stdio.h>
int calculatesFuel(int fuel, int consumption, int recharge, int solarBonus, int planet, int totalPlanets){    
    if(fuel <= 0){
        printf("Mission Failed! Spacecraft was not able to complete its journey.\n");
        return 0;
    }
    if(planet > totalPlanets){
        return 1;
    }
    if(planet%2 == 0){ //gravitational zones have even planet.
        fuel += recharge;
    }
    if(planet%4 == 0){//every fourth station will have a solar bonus
        fuel += solarBonus;
    }
    fuel -= consumption;
    printf("Planet %d : Fuel Remaining = %d liters\n",planet,fuel);
    planet +=1;
    return calculatesFuel(fuel,consumption,recharge,solarBonus,planet,totalPlanets);

}

int main(){
    int fuel = 1000,planet = 1,totalPlanets = 5;
    int consumption = 500,recharge = 20, solar = 50;
    calculatesFuel(fuel,consumption,recharge,solar,planet,totalPlanets);
}