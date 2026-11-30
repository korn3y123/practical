#ifndef CONSUMERLOAN_H
#define CONSUMERLOAN_H
#include "Loan.h"


class ConsumerLoan : public Loan {
private:
    std::string purpose;
    double commission_rate;

public:
    ConsumerLoan(int id, int application_id, int client_id, double amount, double interest_rate, int term,
                 const std::string& purpose, double commission_rate);

    const std::string& get_purpose() const;
    double get_commission_rate() const;
    LoanType get_loan_type() const override;
    double calculate_commission() const override;
    bool validate() const override;
};


#endif //CONSUMERLOAN_H
