#ifndef CONTRACT_H
#define CONTRACT_H

#include <string>
#include "Loan.h"

class Contract {
private:
    int id;
    int application_id;
    int loan_id;
    int client_id;
    LoanType loan_type;
    double amount;
    double interest_rate;
    int term;

    double commission;
    double monthly_payment;
    double total_payment;

    std::string created_at;
    std::string signed_at;
    bool signed_status = false;

public:
    Contract(int id, const Loan& loan, const std::string& created_at);

    int get_id() const;
    int get_application_id() const;
    int get_loan_id() const;
    int get_client_id() const;
    LoanType get_loan_type() const;
    double get_amount() const;
    double get_interest_rate() const;
    int get_term() const;

    double get_commission() const;
    double get_monthly_payment() const;
    double get_total_payment() const;

    const std::string& get_created_at() const;
    const std::string& get_signed_at() const;

    bool is_signed() const;
    bool validate() const;

    double calculate_overpayment() const;
    bool sign(const std::string& date);
};

#endif // CONTRACT_H