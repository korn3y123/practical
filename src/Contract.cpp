#include "../include/Contract.h"
#include <cmath>

Contract::Contract(int id, const Loan& loan, const std::string& created_at)
    : id(id),
      application_id(loan.get_application_id()),
      loan_id(loan.get_id()),
      client_id(loan.get_client_id()),
      loan_type(loan.get_loan_type()),
      amount(loan.get_amount()),
      interest_rate(loan.get_interest_rate()),
      term(loan.get_term()),
      commission(loan.calculate_commission()),
      monthly_payment(loan.calculate_monthly_payment()),
      created_at(created_at) {
    PaymentSchedule schedule;

    if (schedule.generate(amount, interest_rate, term, monthly_payment, created_at)) {
        total_payment = std::round((schedule.get_total_payment() + commission) * 100) / 100;
    }
}

int Contract::get_id() const {
    return id;
}

int Contract::get_application_id() const {
    return application_id;
}

int Contract::get_loan_id() const {
    return loan_id;
}

int Contract::get_client_id() const {
    return client_id;
}

LoanType Contract::get_loan_type() const {
    return loan_type;
}

double Contract::get_amount() const {
    return amount;
}

double Contract::get_interest_rate() const {
    return interest_rate;
}

int Contract::get_term() const {
    return term;
}

double Contract::get_commission() const {
    return commission;
}

double Contract::get_monthly_payment() const {
    return monthly_payment;
}

double Contract::get_total_payment() const {
    return total_payment;
}

const std::string& Contract::get_created_at() const {
    return created_at;
}

const std::string& Contract::get_signed_at() const {
    return signed_at;
}

bool Contract::is_signed() const {
    return signed_status;
}

bool Contract::validate() const {
    return id > 0 and application_id > 0 and loan_id > 0 and client_id > 0 and amount > 0 and interest_rate >= 0 and
           term > 0 and commission >= 0 and monthly_payment > 0 and total_payment >= amount and !created_at.empty();
}

double Contract::calculate_overpayment() const {
    return std::round((total_payment - amount) * 100) / 100;
}

bool Contract::sign(const std::string& date) {
    if (!validate() or signed_status or date.empty()) {
        return false;
    }
    signed_at = date;
    signed_status = true;

    return true;
}

