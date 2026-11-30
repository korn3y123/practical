#include "../include/CarLoan.h"

CarLoan::CarLoan(int id, int application_id, int client_id, double interest_rate, int term, const std::string& car_model,
                 double car_price, double down_payment, double commission_rate) : Loan(id, application_id, client_id,
                 car_price - down_payment, interest_rate, term), car_model(car_model), car_price(car_price),
                 down_payment(down_payment), commission_rate(commission_rate) {}

const std::string& CarLoan::get_car_model() const {
    return car_model;
}

double CarLoan::get_car_price() const {
    return car_price;
}

double CarLoan::get_down_payment() const {
    return down_payment;
}

double CarLoan::get_commission_rate() const {
    return commission_rate;
}

LoanType CarLoan::get_loan_type() const {
    return LoanType::CAR;
}

double CarLoan::calculate_commission() const {
    return get_amount() * commission_rate / 100;
}

bool CarLoan::validate() const {
    return Loan::validate() and !car_model.empty() and car_price > 0 and down_payment >= 0
           and down_payment >= car_price * 0.20 and down_payment < car_price and commission_rate >= 0
           and commission_rate <= 100;
}
