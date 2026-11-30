#ifndef CARLOAN_H
#define CARLOAN_H
#include "Loan.h"

class CarLoan : public Loan {
private:
    std::string car_model;
    double car_price;
    double down_payment;
    double commission_rate;

public:
    CarLoan(int id, int application_id, int client_id, double interest_rate, int term, const std::string& car_model,
            double car_price, double down_payment, double commission_rate);

    const std::string& get_car_model() const;
    double get_car_price() const;
    double get_down_payment() const;
    double get_commission_rate() const;
    LoanType get_loan_type() const override;

    double calculate_commission() const override;
    bool validate() const override;
};

#endif