#pragma once
#include <string>
using namespace std;

struct Borrower {
    int borrowerID;
    string name;
    string phone;
    double monthlyIncome;
    int activeLoansCount;
};

struct LoanApplication {
    int loanNo;
    int borrowerID;
    double amount;
    int durationMonths;
    string purpose;
    string status;
};
struct Decision {
    int loanNo;
    int borrowerID;
    string status;     
};
