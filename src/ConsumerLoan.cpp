#include "../include/ConsumerLoan.h"

ConsumerLoan::ConsumerLoan(int id, int application_id, int client_id, double amount, double interest_rate, int term,
                           const std::string& purpose, double commission_rate) :
                           Loan(id, application_id, client_id, amount, interest_rate, term), purpose(purpose),
                           commission_rate(commission_rate) {}

const std::string& ConsumerLoan::get_purpose() const {
    return purpose;
}

double ConsumerLoan::get_commission_rate() const {
    return commission_rate;
}

LoanType ConsumerLoan::get_loan_type() const {
    return LoanType::CONSUMER;
}

double ConsumerLoan::calculate_commission() const {
    return this->get_amount() * commission_rate / 100;
}

bool ConsumerLoan::validate() const {
    return !purpose.empty() and Loan::validate() and commission_rate >= 0 and commission_rate <= 100;
}