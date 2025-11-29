#include <stdio.h>
int count = 1;
int calculateRepayment(float loan, float interestRate, float years) {
  float fixedInstallment = 40000;
  float remainingLoan, newloan;
  loan = loan + loan * (interestRate / 100);
  while (loan == 0.00 || years == 0) {
    return 0;
  }
  if (loan < fixedInstallment) {
    fixedInstallment = loan;
  }
  remainingLoan = loan - fixedInstallment;
  newloan = remainingLoan + remainingLoan * (interestRate / 100);
  printf("Year %d: Remaining loan = %.2f\n", count, newloan);
  count++;
  years--;
  return calculateRepayment(newloan, interestRate, years);
}
int main() {
  float loan = 100000.00, rate = 5, years = 5;
  float repay;
  calculateRepayment(loan, rate, years);
}