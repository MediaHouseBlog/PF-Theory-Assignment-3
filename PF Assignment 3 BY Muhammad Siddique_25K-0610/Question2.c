#include <stdio.h>

void calculateFuel(int fuel, int consumption, int recharge, int solarBonus, int planet, int totalPlanets){
    if(planet == (totalPlanets + 1) ){
        printf("The Journey Completed\n");
        return;
    }
    else{
        fuel -= consumption;
        fuel += recharge;
        if(planet%4 == 0){
            fuel += solarBonus;
        }
        if(fuel <= 0){
            printf("The Fuel Exhausted\n");
            return;
        }
        printf("Planet: %d Fuel Remaining: %d\n", planet, fuel);
        planet++;
        calculateFuel(fuel, consumption, recharge, solarBonus, planet, totalPlanets);
    }
}

int main(){
    int fuel, consumption, recharge, solarBonus, planet = 1, totalPlanets;
    printf("Enter The Fuel Amount: ");
    scanf("%d",&fuel);
    printf("Enter The Consumption Amount: ");
    scanf("%d",&consumption);
    printf("Enter The Recharge Amount: ");
    scanf("%d",&recharge);
    printf("Enter The Solar Bonus Amount: ");
    scanf("%d",&solarBonus);
    printf("Enter The Total Planets Amount: ");
    scanf("%d",&totalPlanets);
    
    printf("\nThe Journey Starts\n");
    calculateFuel(fuel, consumption, recharge, solarBonus, planet, totalPlanets);
}
