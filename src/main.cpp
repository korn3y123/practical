#include <iostream>
#include <iomanip>
#include "../include/PaymentSchedule.h"
#include "../include/Client.h"
#include "../include/LoanApplication.h"
#include "../include/Loan.h"
#include "../include/ConsumerLoan.h"
#include "../include/CarLoan.h"
#include "../include/Scoring.h"
#include "../include/Contract.h"
#include "../include/Bank.h"

void test_client() {
    std::cout << "===== CLIENT TEST =====" << std::endl;

    Client client(1, "Ivan Ivanov", 25, "+380991234567", 30000, 10000);

    // Test getters
    std::cout << "ID: " << client.get_id() << std::endl;
    std::cout << "Name: " << client.get_name() << std::endl;
    std::cout << "Age: " << client.get_age() << std::endl;
    std::cout << "Phone: " << client.get_phone() << std::endl;
    std::cout << "Income: " << client.get_monthly_income() << std::endl;
    std::cout << "Expenses: " << client.get_monthly_expenses() << std::endl;

    std::cout << std::boolalpha;
    std::cout << "Available income: " << client.get_available_income() << std::endl;
    std::cout << "Validate: " << client.validate() << std::endl;

    // Test setters
    client.set_name("Alex Ivanov");
    client.set_age(30);
    client.set_phone("+380501234567");
    client.set_monthly_income(40000);
    client.set_monthly_expenses(15000);

    std::cout << std::endl << "===== UPDATED CLIENT =====" << std::endl;

    std::cout << "ID: " << client.get_id() << std::endl;
    std::cout << "Name: " << client.get_name() << std::endl;
    std::cout << "Age: " << client.get_age() << std::endl;
    std::cout << "Phone: " << client.get_phone() << std::endl;
    std::cout << "Income: " << client.get_monthly_income() << std::endl;
    std::cout << "Expenses: " << client.get_monthly_expenses() << std::endl;
    std::cout << "Available income: " << client.get_available_income() << std::endl;
    std::cout << "Validate: " << client.validate() << std::endl;
}

void test_loan_application() {
    std::cout << std::endl << "===== LOAN APPLICATION TEST =====" << std::endl;
    LoanApplication application(1, 1, 50000, 12, LoanType::CONSUMER, "26.11.2026");
    std::cout << std::boolalpha;

    std::cout << "Validate: " << application.validate() << std::endl;
    std::cout << "Early approve: " << application.approve() << std::endl;
    std::cout << "Verify: " << application.mark_verified() << std::endl;
    std::cout << "Scoring: " << application.mark_scored(85) << std::endl;
    std::cout << "Approve: " << application.approve() << std::endl;
    std::cout << "Prepare contract: " << application.mark_contract_prepared() << std::endl;
    std::cout << "Sign contract: " << application.mark_contract_signed() << std::endl;
    std::cout << "Issue funds: " << application.mark_funds_issued() << std::endl;
    std::cout << "Complete: " << application.complete() << std::endl;
    std::cout << "Cancel: " << application.cancel() << std::endl;
    std::cout << "History size: " << application.get_status_history().size() << std::endl;
}

void test_payment_schedule() {
    std::cout << std::endl << "===== PAYMENT SCHEDULE TEST =====" << std::endl;
    PaymentSchedule schedule;
    std::cout << std::boolalpha;
    std::cout << "Initially generated: " << schedule.is_generated() << std::endl;

    bool result = schedule.generate(50000, 24, 12, 4727.98, "26.11.2026");

    std::cout << "Generate: " << result << std::endl;
    if (!result) {
        return;
    }

    std::cout << "Payment count: " << schedule.get_payment_count() << std::endl;
    std::cout << "Is generated: " << schedule.is_generated() << std::endl;
    std::cout << std::fixed << std::setprecision(2) << std::endl;

    for (const Payment& payment : schedule.get_payments()) {
        std::cout << payment.number << " | "
                  << payment.date << " | "
                  << payment.amount << " | "
                  << payment.principal << " | "
                  << payment.interest << " | "
                  << payment.remaining_debt << std::endl;
    }

    std::cout << std::endl;
    std::cout << "Total payment: " << schedule.get_total_payment() << std::endl;
    std::cout << "Total interest: " << schedule.get_total_interest() << std::endl;

    const Payment& first_payment = schedule.get_payment(1);
    std::cout << "First payment: " << first_payment.amount << std::endl;

    schedule.clear();

    std::cout << "Generated after clear: " << schedule.is_generated() << std::endl;
    std::cout << "Payment count after clear: " << schedule.get_payment_count() << std::endl;
}

class TestLoan : public Loan {
public:
    using Loan::Loan;

    LoanType get_loan_type() const override {
        return LoanType::CONSUMER;
    }

    double calculate_commission() const override {
        return get_amount() * 0.02;
    }
};

void test_loan() {
    std::cout << "===== LOAN TEST =====" << std::endl;

    TestLoan loan(1, 1, 1, 50000, 24, 12);

    std::cout << std::boolalpha;
    std::cout << std::fixed << std::setprecision(2);

    // Test getters
    std::cout << "ID: " << loan.get_id() << std::endl;
    std::cout << "Application ID: " << loan.get_application_id() << std::endl;
    std::cout << "Client ID: " << loan.get_client_id() << std::endl;
    std::cout << "Amount: " << loan.get_amount() << std::endl;
    std::cout << "Interest rate: " << loan.get_interest_rate() << std::endl;
    std::cout << "Term: " << loan.get_term() << std::endl;
    std::cout << "Remaining debt: " << loan.get_remaining_debt() << std::endl;

    // Test validation
    std::cout << "Validate: " << loan.validate() << std::endl;

    // Test initial status
    std::cout << "Pending: " << (loan.get_status() == LoanStatus::PENDING) << std::endl;

    // Test calculations
    std::cout << std::endl << "===== LOAN CALCULATIONS =====" << std::endl;
    std::cout << "Monthly payment: " << loan.calculate_monthly_payment() << std::endl;
    std::cout << "Commission: " << loan.calculate_commission() << std::endl;
    std::cout << "Total payment: " << loan.calculate_total_payment() << std::endl;
    std::cout << "Overpayment: " << loan.calculate_overpayment() << std::endl;

    // Test loan issuing
    std::cout << std::endl << "===== LOAN ISSUING =====" << std::endl;
    std::cout << "Generate before issuing: " << loan.generate_payment_schedule() << std::endl;
    std::cout << "Issue without date: " << loan.issue("") << std::endl;
    std::cout << "Issue: " << loan.issue("28.11.2026") << std::endl;
    std::cout << "Active: " << (loan.get_status() == LoanStatus::ACTIVE) << std::endl;
    std::cout << "Issued at: " << loan.get_issued_at() << std::endl;
    std::cout << "Issue again: " << loan.issue("28.11.2026") << std::endl;

    // Test payment schedule
    std::cout << std::endl << "===== PAYMENT SCHEDULE =====" << std::endl;

    bool generated = loan.generate_payment_schedule();
    std::cout << "Generate: " << generated << std::endl;
    std::cout << "Generate again: " << loan.generate_payment_schedule() << std::endl;
    const PaymentSchedule& schedule = loan.get_payment_schedule();
    std::cout << "Payment count: " << schedule.get_payment_count() << std::endl;

    for (const Payment& payment : schedule.get_payments()) {
        std::cout << payment.number << " | "
                  << payment.date << " | "
                  << payment.amount << " | "
                  << payment.principal << " | "
                  << payment.interest << " | "
                  << payment.remaining_debt << std::endl;
    }

    std::cout << "Total interest: " << schedule.get_total_interest() << std::endl;
    std::cout << "Total payment with commission: " << loan.calculate_total_payment() << std::endl;
    std::cout << "Overpayment: " << loan.calculate_overpayment() << std::endl;
    std::cout << "Actual remaining debt: " << loan.get_remaining_debt() << std::endl;

    // Test invalid loan
    std::cout << std::endl << "===== INVALID LOAN TEST =====" << std::endl;
    TestLoan invalid_loan(2, 2, 1, -50000, 24, 12);
    std::cout << "Validate: " << invalid_loan.validate() << std::endl;
    std::cout << "Issue: " << invalid_loan.issue("28.11.2026") << std::endl;

    // Test zero interest rate
    std::cout << std::endl << "===== ZERO INTEREST TEST =====" << std::endl;
    TestLoan zero_interest_loan(3, 3, 1, 12000, 0, 12);
    std::cout << "Validate: " << zero_interest_loan.validate() << std::endl;
    std::cout << "Monthly payment: " << zero_interest_loan.calculate_monthly_payment() << std::endl;
}

void test_consumer_loan() {
    std::cout << "===== CONSUMER LOAN TEST =====" << std::endl;
    ConsumerLoan loan(1, 1, 1, 50000, 24, 12,"Buying electronics", 2);
    std::cout << std::boolalpha;
    std::cout << std::fixed << std::setprecision(2);

    // Test getters
    std::cout << "ID: " << loan.get_id() << std::endl;
    std::cout << "Amount: " << loan.get_amount() << std::endl;
    std::cout << "Purpose: " << loan.get_purpose() << std::endl;
    std::cout << "Commission rate: " << loan.get_commission_rate() << std::endl;

    // Test loan type
    std::cout << "Consumer type: " << (loan.get_loan_type() == LoanType::CONSUMER) << std::endl;

    // Test validation
    std::cout << "Validate: " << loan.validate() << std::endl;

    // Test calculations
    std::cout << "Commission: " << loan.calculate_commission() << std::endl;
    std::cout << "Monthly payment: " << loan.calculate_monthly_payment() << std::endl;

    // Test issuing
    std::cout << "Issue: " << loan.issue("28.11.2026") << std::endl;
    std::cout << "Generate schedule: " << loan.generate_payment_schedule() << std::endl;
    std::cout << "Payment count: " << loan.get_payment_schedule().get_payment_count() << std::endl;
    std::cout << "Total payment: " << loan.calculate_total_payment() << std::endl;
    std::cout << "Overpayment: " << loan.calculate_overpayment() << std::endl;

    // Test invalid consumer loans
    std::cout << std::endl << "===== INVALID CONSUMER LOANS =====" << std::endl;
    ConsumerLoan empty_purpose(2, 2, 1, 50000, 24, 12, "", 2);
    ConsumerLoan negative_commission(3, 3, 1, 50000, 24, 12,
                                     "Electronics", -2);
    ConsumerLoan excessive_commission(4, 4, 1, 50000, 24, 12,
                                      "Electronics", 101);
    ConsumerLoan zero_commission(5, 5, 1, 50000, 24, 12,
                                 "Electronics", 0);

    std::cout << "Empty purpose: " << empty_purpose.validate() << std::endl;
    std::cout << "Negative commission: " << negative_commission.validate() << std::endl;
    std::cout << "Excessive commission: " << excessive_commission.validate() << std::endl;
    std::cout << "Zero commission: " << zero_commission.validate() << std::endl;
    std::cout << "Issue invalid loan: " << empty_purpose.issue("28.11.2026") << std::endl;
}

void test_car_loan() {
    std::cout << std::endl << "===== CAR LOAN TEST =====" << std::endl;

    CarLoan loan(1, 1, 1, 24, 12,
                 "Toyota Camry", 500000, 100000, 2);

    std::cout << std::boolalpha;
    std::cout << std::fixed << std::setprecision(2);

    // Test getters
    std::cout << "ID: " << loan.get_id() << std::endl;
    std::cout << "Car model: " << loan.get_car_model() << std::endl;
    std::cout << "Car price: " << loan.get_car_price() << std::endl;
    std::cout << "Down payment: " << loan.get_down_payment() << std::endl;
    std::cout << "Loan amount: " << loan.get_amount() << std::endl;
    std::cout << "Commission rate: " << loan.get_commission_rate() << std::endl;

    // Test loan type
    std::cout << "Car type: " << (loan.get_loan_type() == LoanType::CAR) << std::endl;

    // Test validation
    std::cout << "Validate: " << loan.validate() << std::endl;

    // Test calculations
    std::cout << "Commission: " << loan.calculate_commission() << std::endl;

    std::cout << "Monthly payment: " << loan.calculate_monthly_payment() << std::endl;

    // Test issuing
    std::cout << "Issue: " << loan.issue("28.11.2026") << std::endl;
    std::cout << "Generate schedule: " << loan.generate_payment_schedule() << std::endl;
    std::cout << "Payment count: " << loan.get_payment_schedule().get_payment_count() << std::endl;
    std::cout << "Total payment: " << loan.calculate_total_payment() << std::endl;
    std::cout << "Overpayment: " << loan.calculate_overpayment() << std::endl;
    std::cout << "Remaining debt: " << loan.get_remaining_debt() << std::endl;

    // Test validation
    std::cout << std::endl << "===== CAR LOAN VALIDATION =====" << std::endl;

    CarLoan low_payment(2, 2, 1, 24, 12,
                        "Toyota Camry", 500000, 50000, 2);
    CarLoan minimum_payment(3, 3, 1, 24, 12,
                            "Toyota Camry", 500000, 100000, 2);
    CarLoan high_payment(4, 4, 1, 24, 12,
                         "Toyota Camry", 500000, 150000, 2);
    CarLoan full_payment(5, 5, 1, 24, 12,
                         "Toyota Camry", 500000, 500000, 2);
    CarLoan empty_model(6, 6, 1, 24, 12,
                        "", 500000, 100000, 2);
    CarLoan invalid_price(7, 7, 1, 24, 12,
                          "Toyota Camry", -500000, 100000, 2);
    CarLoan negative_commission(8, 8, 1, 24, 12,
                                 "Toyota Camry", 500000, 100000, -2);
    CarLoan excessive_commission(9, 9, 1, 24, 12,
                                  "Toyota Camry", 500000, 100000, 101);
    CarLoan zero_commission(10, 10, 1, 24, 12,
                             "Toyota Camry", 500000, 100000, 0);

    std::cout << "Down payment 10%: " << low_payment.validate() << std::endl;
    std::cout << "Down payment 20%: " << minimum_payment.validate() << std::endl;
    std::cout << "Down payment 30%: " << high_payment.validate() << std::endl;
    std::cout << "Down payment 100%: " << full_payment.validate() << std::endl;
    std::cout << "Empty car model: " << empty_model.validate() << std::endl;
    std::cout << "Invalid car price: " << invalid_price.validate() << std::endl;
    std::cout << "Negative commission: " << negative_commission.validate() << std::endl;
    std::cout << "Excessive commission: " << excessive_commission.validate() << std::endl;
    std::cout << "Zero commission: " << zero_commission.validate() << std::endl;
    std::cout << "Issue invalid loan: " << low_payment.issue("28.11.2026") << std::endl;
}

void test_scoring() {
    std::cout << std::endl << "===== SCORING TEST =====" << std::endl;
    std::cout << std::boolalpha;
    std::cout << std::fixed << std::setprecision(2);

    Scoring scoring;
    Client client(1, "John Smith", 30, "0991234567", 30000, 10000);
    LoanApplication application(1, 1, 50000, 12, LoanType::CONSUMER, "30.11.2026");
    ConsumerLoan loan(1, 1, 1, 50000, 24, 12, "Electronics", 2);
    double monthly_payment = loan.calculate_monthly_payment();

    std::cout << "Available income: " << client.get_available_income() << std::endl;
    std::cout << "Monthly payment: " << monthly_payment << std::endl;
    std::cout << "Debt ratio: " << scoring.calculate_debt_ratio(client, monthly_payment) * 100 << "%" << std::endl;
    std::cout << "Score: " << scoring.calculate_score(client, monthly_payment) << std::endl;
    std::cout << "Can approve: " << scoring.can_approve(client, monthly_payment) << std::endl;

    // Test application evaluation

    std::cout << "Evaluate before verification: " << scoring.evaluate(client, application, monthly_payment)
              << std::endl;
    std::cout << "Verify application: " << application.mark_verified() << std::endl;
    std::cout << "Evaluate: " << scoring.evaluate(client, application, monthly_payment) << std::endl;
    std::cout << "Application score: " << application.get_scoring_score() << std::endl;
    std::cout << "Scored status: " << (application.get_status() == ApplicationStatus::SCORED) << std::endl;

    // Test invalid clients

    std::cout << std::endl << "===== SCORING VALIDATION =====" << std::endl;
    Client low_income(2, "Low income", 30, "0991234567", 10000, 7000);
    Client no_income(3, "No available income", 30,"0991234567", 20000, 20000);
    Client underage(4, "Underage", 17,"0991234567", 30000, 10000);

    std::cout << "Low income approved: " << scoring.can_approve(low_income, monthly_payment) << std::endl;
    std::cout << "No available income approved: " << scoring.can_approve(no_income, monthly_payment) << std::endl;
    std::cout << "Underage approved: " << scoring.can_approve(underage, monthly_payment) << std::endl;
    std::cout << "Zero payment approved: " << scoring.can_approve(client, 0) << std::endl;
    std::cout << "Negative payment approved: " << scoring.can_approve(client, -1000) << std::endl;
}

void test_contract() {
    std::cout << std::endl << "===== CONTRACT TEST =====" << std::endl;
    std::cout << std::boolalpha;
    std::cout << std::fixed << std::setprecision(2);

    ConsumerLoan loan(1, 1, 1, 50000, 24, 12,"Buying electronics", 2);
    Contract contract(1, loan, "30.11.2026");

    // Test validation
    std::cout << "Validate: " << contract.validate() << std::endl;

    // Test signing
    std::cout << std::endl << "===== CONTRACT SIGNING =====" << std::endl;

    std::cout << "Initially signed: " << contract.is_signed() << std::endl;
    std::cout << "Sign without date: " << contract.sign("") << std::endl;
    std::cout << "Sign: " << contract.sign("30.11.2026") << std::endl;
    std::cout << "Signed status: " << contract.is_signed() << std::endl;
    std::cout << "Signed at: " << contract.get_signed_at() << std::endl;
    std::cout << "Sign again: " << contract.sign("01.12.2026") << std::endl;

    // Test invalid contracts
    std::cout << std::endl << "===== INVALID CONTRACTS =====" << std::endl;

    Contract invalid_id(0, loan, "30.11.2026");
    Contract empty_date(2, loan, "");

    ConsumerLoan invalid_loan(3, 3, 1, -50000, 24, 12,
    "Electronics", 2);
    Contract invalid_contract(3, invalid_loan, "30.11.2026");

    std::cout << "Invalid ID: " << invalid_id.validate() << std::endl;
    std::cout << "Empty date: " << empty_date.validate() << std::endl;
    std::cout << "Invalid loan: " << invalid_contract.validate() << std::endl;

    std::cout << "Sign invalid contract: " << invalid_contract.sign("30.11.2026") << std::endl;

    // Test car loan contract
    std::cout << std::endl << "===== CAR LOAN CONTRACT =====" << std::endl;

    CarLoan car_loan(4, 4, 1, 24, 12, "Toyota Camry", 500000, 100000, 2);
    Contract car_contract(4, car_loan, "30.11.2026");

    std::cout << "Car type: " << (car_contract.get_loan_type() == LoanType::CAR) << std::endl;
    std::cout << "Amount: " << car_contract.get_amount() << std::endl;
    std::cout << "Commission: " << car_contract.get_commission() << std::endl;
    std::cout << "Validate: " << car_contract.validate() << std::endl;
    std::cout << "Sign: " << car_contract.sign("30.11.2026") << std::endl;
}

void test_bank() {
    std::cout << "===== BANK TEST =====" << std::endl;
    std::cout << std::boolalpha;
    std::cout << std::fixed << std::setprecision(2);

    Bank bank("Credit Bank", 1000000);

    std::cout << "Bank name: " << bank.get_name() << std::endl;
    std::cout << "Initial funds: " << bank.get_available_funds() << std::endl;
    std::cout << std::endl << "===== CLIENT REGISTRATION =====" << std::endl;

    int client_id = bank.add_client("John Smith", 30, "0991234567",30000, 10000);

    std::cout << "Client ID: " << client_id << std::endl;
    std::cout << "Client count: " << bank.get_clients().size() << std::endl;

    std::cout << std::endl << "===== APPLICATION =====" << std::endl;
    int application_id = bank.submit_application(client_id, 50000, 12, LoanType::CONSUMER,"02.12.2026");

    std::cout << "Application ID: " << application_id << std::endl;
    std::cout << "Queue size: " << bank.get_pending_application_count() << std::endl;
    std::cout << "Next application: " << bank.get_next_application_id() << std::endl;

    // Verify application
    std::cout << "Verify: " << bank.verify_application(application_id) << std::endl;

    // Process application
    std::cout << std::endl << "===== SCORING =====" << std::endl;
    std::cout << "Process: " << bank.process_consumer_application(24, "Electronics", 2) << std::endl;
    std::cout << "Queue size: " << bank.get_pending_application_count() << std::endl;

    const LoanApplication& application = bank.get_applications().back();

    std::cout << "Scoring score: " << application.get_scoring_score() << std::endl;
    std::cout << "Approved: " << (application.get_status() == ApplicationStatus::APPROVED) << std::endl;
    std::cout << "Loan count: " << bank.get_loans().size() << std::endl;

    if (bank.get_loans().empty()) {
        return;
    }

    int loan_id = bank.get_loans().back()->get_id();

    // Prepare contract
    std::cout << std::endl << "===== CONTRACT =====" << std::endl;
    std::cout << "Prepare: " << bank.prepare_contract(application_id, "02.12.2026") << std::endl;
    std::cout << "Contract count: " << bank.get_contracts().size() << std::endl;

    if (bank.get_contracts().empty()) {
        return;
    }

    int contract_id = bank.get_contracts().back().get_id();

    std::cout << "Issue before signing: " << bank.issue_loan(loan_id, "02.12.2026") << std::endl;
    std::cout << "Sign: " << bank.sign_contract(contract_id, "02.12.2026") << std::endl;

    // Issue loan
    std::cout << std::endl << "===== LOAN ISSUING =====" << std::endl;
    std::cout << "Issue: " << bank.issue_loan(loan_id, "02.12.2026") << std::endl;
    std::cout << "Issue again: " << bank.issue_loan(loan_id, "02.12.2026") << std::endl;

    const Loan& loan = *bank.get_loans().back();

    std::cout << "Loan active: " << (loan.get_status() == LoanStatus::ACTIVE) << std::endl;
    std::cout << "Monthly payment: " << loan.calculate_monthly_payment() << std::endl;
    std::cout << "Payment count: " << loan.get_payment_schedule().get_payment_count() << std::endl;
    std::cout << "Remaining debt: " << loan.get_remaining_debt() << std::endl;

    // Complete application
    std::cout << std::endl << "===== APPLICATION COMPLETION =====" << std::endl;
    std::cout << "Complete: " << bank.complete_application(application_id) << std::endl;
    std::cout << "Completed status: " << (application.get_status() == ApplicationStatus::COMPLETED) << std::endl;
    std::cout << "Remaining bank funds: " << bank.get_available_funds() << std::endl;

    // Deposit funds
    std::cout << "Deposit: " << bank.deposit_funds(100000) << std::endl;
    std::cout << "Updated bank funds: " << bank.get_available_funds() << std::endl;
}

void test_bank_rejection() {
    std::cout << std::endl << "===== BANK REJECTION TEST =====" << std::endl;
    std::cout << std::boolalpha;

    Bank bank("Credit Bank", 1000000);
    int client_id = bank.add_client("Low income client", 30, "0991234567",10000, 8000);
    int application_id = bank.submit_application(client_id,50000,12,LoanType::CONSUMER,"02.12.2026");

    std::cout << "Verify: " << bank.verify_application(application_id) << std::endl;
    std::cout << "Process: " << bank.process_consumer_application(24, "Electronics", 2) << std::endl;

    const LoanApplication& application = bank.get_applications().back();

    std::cout << "Rejected: " << (application.get_status() == ApplicationStatus::REJECTED) << std::endl;
    std::cout << "Rejection reason: " << application.get_rejection_reason() << std::endl;
    std::cout << "Loan count: " << bank.get_loans().size() << std::endl;
    std::cout << "Prepare rejected contract: " << bank.prepare_contract(application_id, "02.12.2026") << std::endl;
    std::cout << "Queue size: " << bank.get_pending_application_count() << std::endl;
    std::cout << "Bank funds: " << bank.get_available_funds() << std::endl;
}

int main() {
    // test_client();
    // test_loan_application();
    // test_payment_schedule();
    // test_loan();
    // test_consumer_loan();
    // test_car_loan();
    // test_scoring();
    // test_contract();
    test_bank();
    test_bank_rejection();

    return 0;
}