#pragma once
#include <string>
using namespace std;

struct Borrower {
    int borrowerID = 0;
    string name;
    string phone;
    double monthlyIncome = 0;
    int activeLoansCount = 0;
};

struct LoanApplication {
    int loanNo = 0;
    int borrowerID = 0;
    double amount = 0;
    int durationMonths = 0;
    string purpose;
    string status;
};
struct Decision {
    int loanNo = 0;
    int borrowerID = 0;
    string status;
};
