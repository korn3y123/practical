#ifndef MENU_H
#define MENU_H

#include <string>
#include "Bank.h"

class Menu {
private:
    Bank& bank;

    void show_menu() const;

    int read_int(const std::string& message) const;
    double read_double(const std::string& message) const;
    std::string read_string(const std::string& message) const;

    std::string loan_type_to_string(LoanType type) const;
    std::string loan_status_to_string(LoanStatus status) const;
    std::string application_status_to_string(ApplicationStatus status) const;

    void register_client();
    void show_clients() const;

    void submit_application();
    void show_applications() const;
    void process_application();

    void prepare_contract();
    void sign_contract();
    void show_contracts() const;

    void issue_loan();
    void complete_application();
    void show_loans() const;
    void show_payment_schedule() const;

    void show_bank_information() const;
    void deposit_funds();

public:
    Menu(Bank& bank);

    void run();
};

#endif // MENU_H
