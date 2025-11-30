#include <stdio.h>
#include <math.h>

void calculateRepayment(float loan, float interestRate, float years, float installment, int yearCount){
    if(loan <= 0.1){ 
        printf("Loan Fully Repaid\n");
    }
    else if(years == 0){
        printf("Time Finished To Return The Loan\n");
    }
    else{
        loan = loan + (loan * (interestRate/100));
        loan -= installment;
        if(loan < 0) loan = 0;
        printf("Year %d: Remaining Loan = %.2f\n", yearCount, loan);
        calculateRepayment(loan, interestRate, years-1, installment, yearCount + 1);
    }
}

int main(){
    float loan = 100000;
    float rate = 5;
    float years = 3;
//    printf("Enter The Loan Amount: ");
//    scanf("%f",&loan);						//If needed to take the values as input then uncomment these 6 lines.
//	  printf("Enter The Interest Rate: ");
//    scanf("%f",&rate);
//    printf("Enter The Amount Of Time To Repay Loan (In Years): ");
//    scanf("%f",&years);
	
    float r = rate / 100;
    float numerator = r * pow(1 + r, years);
    float denominator = pow(1 + r, years) - 1;
    
    float fixedInstallment = loan * (numerator / denominator);

    printf("Fixed Annual Payment calculated: %.2f\n\n", fixedInstallment);

    calculateRepayment(loan, rate, years, fixedInstallment, 1);
}
