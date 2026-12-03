#include "../include/Bank.h"

#include <cmath>
#include <utility>
#include <stdexcept>

#include "../include/CarLoan.h"
#include "../include/ConsumerLoan.h"

Bank::Bank(const std::string& name, double available_funds) : name(name), available_funds(available_funds) {
    if (name.empty() or available_funds < 0) {
        throw std::invalid_argument("Invalid bank data");
    }
}

const std::string& Bank::get_name() const {
    return name;
}

double Bank::get_available_funds() const {
    return available_funds;
}

const std::vector<Client>& Bank::get_clients() const {
    return clients;
}

const std::vector<LoanApplication>& Bank::get_applications() const {
    return applications;
}

const std::vector<std::unique_ptr<Loan>>& Bank::get_loans() const {
    return loans;
}

const std::vector<Contract>& Bank::get_contracts() const {
    return contracts;
}

int Bank::get_pending_application_count() const {
    return static_cast<int>(application_queue.size());
}

int Bank::get_next_application_id() const {
    if (application_queue.empty()) {
        return -1;
    }

    return application_queue.front();
}

Client* Bank::find_client(int id) {
    for (Client& client : clients) {
        if (client.get_id() == id) {
            return &client;
        }
    }

    return nullptr;
}

LoanApplication* Bank::find_application(int id) {
    for (LoanApplication& application : applications) {
        if (application.get_id() == id) {
            return &application;
        }
    }

    return nullptr;
}

Loan* Bank::find_loan(int id) {
    for (const auto& loan : loans) {
        if (loan->get_id() == id) {
            return loan.get();
        }
    }

    return nullptr;
}

Loan* Bank::find_loan_by_application(int application_id) {
    for (const auto& loan : loans) {
        if (loan->get_application_id() == application_id) {
            return loan.get();
        }
    }

    return nullptr;
}

Contract* Bank::find_contract(int id) {
    for (Contract& contract : contracts) {
        if (contract.get_id() == id) {
            return &contract;
        }
    }

    return nullptr;
}

Contract* Bank::find_contract_by_application(int application_id) {
    for (Contract& contract : contracts) {
        if (contract.get_application_id() == application_id) {
            return &contract;
        }
    }

    return nullptr;
}

int Bank::add_client(const std::string& name, int age, const std::string& phone, double monthly_income,
                     double monthly_expenses) {

    Client client(next_client_id, name, age, phone, monthly_income, monthly_expenses);

    if (!client.validate()) {
        return -1;
    }
    clients.push_back(client);

    return next_client_id++;
}

int Bank::submit_application(
    int client_id, double amount, int term,
    LoanType loan_type, const std::string& date) {

    Client* client = find_client(client_id);

    if (client == nullptr or !client->validate()) {
        return -1;
    }
    if (loan_type != LoanType::CONSUMER and loan_type != LoanType::CAR) {
        return -1;
    }

    LoanApplication application(next_application_id, client_id, amount, term, loan_type, date);

    if (!application.validate()) {
        return -1;
    }

    applications.push_back(application);
    application_queue.push(next_application_id);

    return next_application_id++;
}

bool Bank::verify_application(int application_id) {
    LoanApplication* application = find_application(application_id);

    if (application == nullptr or !application->validate()
        or application->get_status() != ApplicationStatus::SUBMITTED) {
        return false;
    }

    Client* client = find_client(
        application->get_client_id()
    );

    if (client == nullptr or !client->validate()) {
        return false;
    }

    return application->mark_verified();
}

bool Bank::evaluate_application(LoanApplication& application, std::unique_ptr<Loan> loan) {
    if (loan == nullptr or !loan->validate() or application.get_status() != ApplicationStatus::VERIFIED or
        loan->get_application_id() != application.get_id() or loan->get_client_id() != application.get_client_id() or
        loan->get_loan_type() != application.get_loan_type() or loan->get_term() != application.get_term() or
        std::abs(loan->get_amount() - application.get_amount()) > 0.001) {
        return false;
    }

    Client* client = find_client(application.get_client_id());
    if (client == nullptr) {
        return false;
    }

    double monthly_payment = loan->calculate_monthly_payment();

    if (!scoring.evaluate(*client, application, monthly_payment)) {
        return false;
    }

    if (!scoring.can_approve(*client, monthly_payment)) {
        if (!application.reject("Credit scoring failed")) {
            return false;
        }
        return true;
    }

    if (loan->get_amount() > available_funds) {
        if (!application.reject("Insufficient bank funds")) {
            return false;
        }
        return true;
    }

    if (!application.approve()) {
        return false;
    }

    loans.push_back(std::move(loan));
    next_loan_id++;

    return true;
}

bool Bank::process_consumer_application(
    double interest_rate,
    const std::string& purpose,
    double commission_rate) {

    if (application_queue.empty()) {
        return false;
    }

    LoanApplication* application = find_application(
        application_queue.front()
    );

    if (application == nullptr or
        application->get_status() != ApplicationStatus::VERIFIED or
        application->get_loan_type() != LoanType::CONSUMER) {
        return false;
        }

    auto loan = std::make_unique<ConsumerLoan>(
        next_loan_id,
        application->get_id(),
        application->get_client_id(),
        application->get_amount(),
        interest_rate,
        application->get_term(),
        purpose,
        commission_rate
    );

    if (!evaluate_application(*application, std::move(loan))) {
        return false;
    }
    application_queue.pop();

    return true;
}

bool Bank::process_car_application(
    double interest_rate,
    const std::string& car_model,
    double car_price, double down_payment,
    double commission_rate) {

    if (application_queue.empty()) {
        return false;
    }

    LoanApplication* application = find_application(
        application_queue.front()
    );

    if (application == nullptr or application->get_status() != ApplicationStatus::VERIFIED
        or application->get_loan_type() != LoanType::CAR) {
        return false;
    }

    auto loan = std::make_unique<CarLoan>(
        next_loan_id,
        application->get_id(),
        application->get_client_id(),
        interest_rate,
        application->get_term(),
        car_model,
        car_price,
        down_payment,
        commission_rate
    );

    if (!evaluate_application(*application, std::move(loan))) {
        return false;
    }
    application_queue.pop();

    return true;
}

bool Bank::prepare_contract(int application_id, const std::string& date) {
    LoanApplication* application = find_application(application_id);

    if (application == nullptr or application->get_status() != ApplicationStatus::APPROVED) {
        return false;
    }

    Loan* loan = find_loan_by_application(application_id);

    if (loan == nullptr or !loan->validate() or loan->get_status() != LoanStatus::PENDING) {
        return false;
    }
    if (find_contract_by_application(application_id) != nullptr) {
        return false;
    }

    Contract contract(next_contract_id, *loan, date);

    if (!contract.validate()) {
        return false;
    }
    if (!application->mark_contract_prepared()) {
        return false;
    }

    contracts.push_back(contract);
    next_contract_id++;

    return true;
}

bool Bank::sign_contract(
    int contract_id, const std::string& date) {
    Contract* contract = find_contract(contract_id);

    if (contract == nullptr or contract->is_signed()) {
        return false;
    }

    LoanApplication* application = find_application(contract->get_application_id());

    if (application == nullptr or application->get_status() != ApplicationStatus::CONTRACT_PREPARED) {
        return false;
    }
    if (!contract->sign(date)) {
        return false;
    }

    return application->mark_contract_signed();
}

bool Bank::issue_loan(int loan_id, const std::string& date) {
    Loan* loan = find_loan(loan_id);

    if (loan == nullptr or !loan->validate() or loan->get_status() != LoanStatus::PENDING) {
        return false;
    }

    LoanApplication* application = find_application(loan->get_application_id());

    if (application == nullptr or application->get_status() != ApplicationStatus::CONTRACT_SIGNED) {
        return false;
    }

    Contract* contract = find_contract_by_application(application->get_id());

    if (contract == nullptr or !contract->is_signed() or contract->get_loan_id() != loan_id) {
        return false;
    }
    if (available_funds < loan->get_amount()) {
        return false;
    }

    PaymentSchedule temporary_schedule;

    if (!temporary_schedule.generate(loan->get_amount(), loan->get_interest_rate(), loan->get_term(),
        loan->calculate_monthly_payment(),date)) {
        return false;
    }

    double total_payment = std::round((temporary_schedule.get_total_payment() + loan->calculate_commission()) * 100) / 100;

    if (std::abs(total_payment - contract->get_total_payment()) > 0.001) {
        return false;
    }
    if (!loan->issue(date)) {
        return false;
    }
    if (!loan->generate_payment_schedule()) {
        return false;
    }
    if (!application->mark_funds_issued()) {
        return false;
    }

    available_funds -= loan->get_amount();

    return true;
}

bool Bank::complete_application(int application_id) {
    LoanApplication* application = find_application(application_id);

    if (application == nullptr or application->get_status() != ApplicationStatus::FUNDS_ISSUED) {
        return false;
    }

    Loan* loan = find_loan_by_application(application_id);
    if (loan == nullptr or loan->get_status() != LoanStatus::ACTIVE or !loan->get_payment_schedule().is_generated()) {
        return false;
    }

    return application->complete();
}

bool Bank::deposit_funds(double amount) {
    if (amount <= 0) {
        return false;
    }

    available_funds += amount;

    return true;
}