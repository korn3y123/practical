#ifndef BANK_H
#define BANK_H

#include <string>
#include <vector>
#include <queue>
#include <memory>

#include "Client.h"
#include "LoanApplication.h"
#include "Scoring.h"
#include "Contract.h"

class Bank {
private:
    std::string name;
    double available_funds;

    std::vector<Client> clients;
    std::vector<LoanApplication> applications;
    std::vector<std::unique_ptr<Loan>> loans;
    std::vector<Contract> contracts;
    std::queue<int> application_queue;

    Scoring scoring;

    int next_client_id = 1;
    int next_application_id = 1;
    int next_loan_id = 1;
    int next_contract_id = 1;

    Client* find_client(int id);
    LoanApplication* find_application(int id);
    Loan* find_loan(int id);
    Loan* find_loan_by_application(int application_id);
    Contract* find_contract(int id);
    Contract* find_contract_by_application(int application_id);

    bool evaluate_application(LoanApplication& application, std::unique_ptr<Loan> loan);

public:
    Bank(const std::string& name, double available_funds);

    const std::string& get_name() const;
    double get_available_funds() const;
    const std::vector<Client>& get_clients() const;
    const std::vector<LoanApplication>& get_applications() const;
    const std::vector<std::unique_ptr<Loan>>& get_loans() const;
    const std::vector<Contract>& get_contracts() const;

    int get_pending_application_count() const;
    int get_next_application_id() const;

    int add_client(const std::string& name, int age, const std::string& phone, double monthly_income,
                   double monthly_expenses);

    int submit_application(int client_id, double amount, int term, LoanType loan_type, const std::string& date);
    bool verify_application(int application_id);

    bool process_consumer_application(double interest_rate, const std::string& purpose, double commission_rate);
    bool process_car_application(double interest_rate, const std::string& car_model, double car_price,
                                 double down_payment, double commission_rate);

    bool prepare_contract(int application_id, const std::string& date);
    bool sign_contract(int contract_id, const std::string& date);

    bool issue_loan(int loan_id, const std::string& date);
    bool complete_application(int application_id);

    bool deposit_funds(double amount);
};

#endif // BANK_H