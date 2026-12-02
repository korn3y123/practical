#include "../include/Menu.h"

#include <iostream>
#include <iomanip>
#include <sstream>
#include <stdexcept>

Menu::Menu(Bank& bank) : bank(bank) {}

int Menu::read_int(const std::string& message) const {
    while (true) {
        std::string input = read_string(message);
        std::istringstream stream(input);

        int value;
        char extra;

        if (stream >> value and !(stream >> extra)) {
            return value;
        }

        std::cout << "Invalid input. Enter an integer." << std::endl;
    }
}

double Menu::read_double(const std::string& message) const {
    while (true) {
        std::string input = read_string(message);
        std::istringstream stream(input);

        double value;
        char extra;

        if (stream >> value and !(stream >> extra)) {
            return value;
        }

        std::cout << "Invalid input. Enter a number." << std::endl;
    }
}

std::string Menu::read_string(const std::string& message) const {
    std::string value;

    std::cout << message;

    if (!std::getline(std::cin, value)) {
        throw std::runtime_error("Input closed");
    }

    return value;
}

std::string Menu::loan_type_to_string(LoanType type) const {
    switch (type) {
        case LoanType::CONSUMER:
            return "CONSUMER";

        case LoanType::CAR:
            return "CAR";

        default:
            return "UNKNOWN";
    }
}

std::string Menu::loan_status_to_string(LoanStatus status) const {
    switch (status) {
        case LoanStatus::PENDING:
            return "PENDING";

        case LoanStatus::ACTIVE:
            return "ACTIVE";

        case LoanStatus::REPAID:
            return "REPAID";

        default:
            return "UNKNOWN";
    }
}

std::string Menu::application_status_to_string(ApplicationStatus status) const {
    switch (status) {
        case ApplicationStatus::SUBMITTED:
            return "SUBMITTED";

        case ApplicationStatus::VERIFIED:
            return "VERIFIED";

        case ApplicationStatus::SCORED:
            return "SCORED";

        case ApplicationStatus::APPROVED:
            return "APPROVED";

        case ApplicationStatus::REJECTED:
            return "REJECTED";

        case ApplicationStatus::CONTRACT_PREPARED:
            return "CONTRACT PREPARED";

        case ApplicationStatus::CONTRACT_SIGNED:
            return "CONTRACT SIGNED";

        case ApplicationStatus::FUNDS_ISSUED:
            return "FUNDS ISSUED";

        case ApplicationStatus::COMPLETED:
            return "COMPLETED";

        case ApplicationStatus::CANCELLED:
            return "CANCELLED";

        default:
            return "UNKNOWN";
    }
}

void Menu::show_menu() const {
    std::cout << std::endl << "========== " << bank.get_name() << " ==========" << std::endl;
    std::cout << "1. Register client" << std::endl;
    std::cout << "2. Show clients" << std::endl;
    std::cout << "3. Submit loan application" << std::endl;
    std::cout << "4. Show applications" << std::endl;
    std::cout << "5. Process next application" << std::endl;
    std::cout << "6. Prepare contract" << std::endl;
    std::cout << "7. Sign contract" << std::endl;
    std::cout << "8. Show contracts" << std::endl;
    std::cout << "9. Issue loan" << std::endl;
    std::cout << "10. Complete application" << std::endl;
    std::cout << "11. Show loans" << std::endl;
    std::cout << "12. Show payment schedule" << std::endl;
    std::cout << "13. Show bank information" << std::endl;
    std::cout << "14. Deposit funds" << std::endl;
    std::cout << "0. Exit" << std::endl;
    std::cout << "====================================" << std::endl;
}

void Menu::register_client() {
    std::cout << std::endl << "===== CLIENT REGISTRATION =====" << std::endl;

    std::string name = read_string("Name: ");
    int age = read_int("Age: ");
    std::string phone = read_string("Phone: ");

    double monthly_income = read_double("Monthly income: ");

    double monthly_expenses = read_double("Monthly expenses: ");

    int client_id = bank.add_client(name, age, phone, monthly_income, monthly_expenses);

    if (client_id == -1) {
        std::cout << "Client registration failed." << std::endl;
        return;
    }

    std::cout << "Client registered successfully." << std::endl;
    std::cout << "Client ID: " << client_id << std::endl;
}

void Menu::show_clients() const {
    const auto& clients = bank.get_clients();

    if (clients.empty()) {
        std::cout << "No registered clients." << std::endl;
        return;
    }

    std::cout << std::endl << "===== CLIENTS =====" << std::endl;

    for (const Client& client : clients) {
        std::cout << "ID: " << client.get_id() << std::endl;
        std::cout << "Name: " << client.get_name() << std::endl;
        std::cout << "Age: " << client.get_age() << std::endl;
        std::cout << "Phone: " << client.get_phone() << std::endl;
        std::cout << "Monthly income: " << client.get_monthly_income() << std::endl;
        std::cout << "Monthly expenses: " << client.get_monthly_expenses() << std::endl;
        std::cout << "Available income: " << client.get_available_income() << std::endl;
        std::cout << "-----------------------------" << std::endl;
    }
}

void Menu::submit_application() {
    std::cout << std::endl << "===== NEW APPLICATION =====" << std::endl;

    int client_id = read_int("Client ID: ");
    double amount = read_double("Loan amount: ");
    int term = read_int("Term (months): ");

    std::cout << std::endl << "1. Consumer loan" << std::endl << "2. Car loan" << std::endl;

    int choice = read_int("Loan type: ");

    LoanType loan_type;

    switch (choice) {
        case 1:
            loan_type = LoanType::CONSUMER;
            break;

        case 2:
            loan_type = LoanType::CAR;
            break;

        default:
            std::cout << "Invalid loan type." << std::endl;
            return;
    }

    std::string date = read_string("Date (DD.MM.YYYY): ");

    int application_id = bank.submit_application(client_id, amount, term, loan_type, date);

    if (application_id == -1) {
        std::cout << "Application submission failed." << std::endl;
        return;
    }

    std::cout << "Application submitted successfully." << std::endl;
    std::cout << "Application ID: " << application_id << std::endl;
}

void Menu::show_applications() const {
    const auto& applications = bank.get_applications();

    if (applications.empty()) {
        std::cout << "No applications." << std::endl;
        return;
    }

    std::cout << std::endl << "===== APPLICATIONS =====" << std::endl;

    for (const LoanApplication& application : applications) {
        std::cout << "ID: " << application.get_id() << std::endl;
        std::cout << "Client ID: " << application.get_client_id() << std::endl;
        std::cout << "Amount: " << application.get_amount() << std::endl;
        std::cout << "Term: " << application.get_term() << " months" << std::endl;
        std::cout << "Type: " << loan_type_to_string(application.get_loan_type()) << std::endl;
        std::cout << "Created at: " << application.get_created_at() << std::endl;
        std::cout << "Status: " << application_status_to_string(application.get_status()) << std::endl;
        std::cout << "Scoring score: " << application.get_scoring_score() << std::endl;

        if (application.get_status() == ApplicationStatus::REJECTED) {
            std::cout << "Rejection reason: " << application.get_rejection_reason() << std::endl;
        }

        std::cout << "-----------------------------" << std::endl;
    }
}

void Menu::process_application() {
    int application_id = bank.get_next_application_id();

    if (application_id == -1) {
        std::cout << "Application queue is empty." << std::endl;
        return;
    }

    const LoanApplication* application = nullptr;

    for (const LoanApplication& item : bank.get_applications()) {
        if (item.get_id() == application_id) {
            application = &item;
            break;
        }
    }

    if (application == nullptr) {
        std::cout << "Application not found." << std::endl;
        return;
    }

    std::cout << std::endl << "===== APPLICATION PROCESSING =====" << std::endl;
    std::cout << "Application ID: " << application_id << std::endl;
    std::cout << "Client ID: " << application->get_client_id() << std::endl;
    std::cout << "Amount: " << application->get_amount() << std::endl;
    std::cout << "Term: " << application->get_term() << " months" << std::endl;
    std::cout << "Loan type: " << loan_type_to_string(application->get_loan_type()) << std::endl;

    // Verify application
    if (application->get_status() == ApplicationStatus::SUBMITTED) {
        if (!bank.verify_application(application_id)) {
            std::cout << "Application verification failed." << std::endl;
            return;
        }
    }

    if (application->get_status() != ApplicationStatus::VERIFIED) {
        std::cout << "Invalid application status." << std::endl;
        return;
    }

    double interest_rate = read_double("Annual interest rate (%): ");

    double commission_rate = read_double("Commission rate (%): ");

    bool result = false;

    if (application->get_loan_type() == LoanType::CONSUMER) {
        std::string purpose = read_string("Loan purpose: ");

        result = bank.process_consumer_application(interest_rate, purpose, commission_rate);
    }

    else if (application->get_loan_type() == LoanType::CAR) {
        std::string car_model = read_string("Car model: ");

        double car_price = read_double("Car price: ");

        double down_payment = read_double("Down payment: ");

        result = bank.process_car_application(interest_rate, car_model, car_price, down_payment, commission_rate);
    }

    if (!result) {
        std::cout << "Application processing failed." << std::endl;
        return;
    }

    std::cout << "Scoring score: " << application->get_scoring_score() << std::endl;
    std::cout << "Application status: " << application_status_to_string(application->get_status()) << std::endl;

    if (application->get_status() == ApplicationStatus::APPROVED) {
        std::cout << "Application approved." << std::endl;
    }

    else if (application->get_status() == ApplicationStatus::REJECTED) {
        std::cout << "Application rejected." << std::endl;
        std::cout << "Reason: " << application->get_rejection_reason() << std::endl;
    }
}

void Menu::prepare_contract() {
    std::cout << std::endl << "===== CONTRACT PREPARATION =====" << std::endl;

    int application_id = read_int("Application ID: ");

    std::string date = read_string("Date (DD.MM.YYYY): ");

    if (!bank.prepare_contract(application_id, date)) {
        std::cout << "Contract preparation failed." << std::endl;
        return;
    }

    std::cout << "Contract prepared successfully." << std::endl;
    std::cout << "Contract ID: " << bank.get_contracts().back().get_id() << std::endl;
}

void Menu::sign_contract() {
    std::cout << std::endl << "===== CONTRACT SIGNING =====" << std::endl;

    int contract_id = read_int("Contract ID: ");

    std::string date = read_string("Date (DD.MM.YYYY): ");

    if (bank.sign_contract(contract_id, date)) {
        std::cout << "Contract signed successfully." << std::endl;
    } else {
        std::cout << "Contract signing failed." << std::endl;
    }
}

void Menu::show_contracts() const {
    const auto& contracts = bank.get_contracts();

    if (contracts.empty()) {
        std::cout << "No contracts." << std::endl;
        return;
    }

    std::cout << std::endl << "===== CONTRACTS =====" << std::endl;

    for (const Contract& contract : contracts) {
        std::cout << "ID: " << contract.get_id() << std::endl;
        std::cout << "Application ID: " << contract.get_application_id() << std::endl;
        std::cout << "Loan ID: " << contract.get_loan_id() << std::endl;
        std::cout << "Client ID: " << contract.get_client_id() << std::endl;
        std::cout << "Loan type: " << loan_type_to_string(contract.get_loan_type()) << std::endl;
        std::cout << "Amount: " << contract.get_amount() << std::endl;
        std::cout << "Interest rate: " << contract.get_interest_rate() << "%" << std::endl;
        std::cout << "Term: " << contract.get_term() << " months" << std::endl;
        std::cout << "Commission: " << contract.get_commission() << std::endl;
        std::cout << "Monthly payment: " << contract.get_monthly_payment() << std::endl;
        std::cout << "Total payment: " << contract.get_total_payment() << std::endl;
        std::cout << "Overpayment: " << contract.calculate_overpayment() << std::endl;
        std::cout << "Created at: " << contract.get_created_at() << std::endl;
        std::cout << "Signed: " << (contract.is_signed() ? "YES" : "NO") << std::endl;

        if (contract.is_signed()) {
            std::cout << "Signed at: " << contract.get_signed_at() << std::endl;
        }

        std::cout << "-----------------------------" << std::endl;
    }
}

void Menu::issue_loan() {
    std::cout << std::endl << "===== LOAN ISSUING =====" << std::endl;

    int loan_id = read_int("Loan ID: ");

    std::string date = read_string("Date (DD.MM.YYYY): ");

    if (bank.issue_loan(loan_id, date)) {
        std::cout << "Loan issued successfully." << std::endl;
    } else {
        std::cout << "Loan issuing failed." << std::endl;
    }
}

void Menu::complete_application() {
    std::cout << std::endl << "===== APPLICATION COMPLETION =====" << std::endl;

    int application_id = read_int("Application ID: ");

    if (bank.complete_application(application_id)) {
        std::cout << "Application completed successfully." << std::endl;
    } else {
        std::cout << "Application completion failed." << std::endl;
    }
}

void Menu::show_loans() const {
    const auto& loans = bank.get_loans();

    if (loans.empty()) {
        std::cout << "No loans." << std::endl;
        return;
    }

    std::cout << std::endl << "===== LOANS =====" << std::endl;

    for (const auto& loan : loans) {
        std::cout << "ID: " << loan->get_id() << std::endl;
        std::cout << "Application ID: " << loan->get_application_id() << std::endl;
        std::cout << "Client ID: " << loan->get_client_id() << std::endl;
        std::cout << "Type: " << loan_type_to_string(loan->get_loan_type()) << std::endl;
        std::cout << "Amount: " << loan->get_amount() << std::endl;
        std::cout << "Interest rate: " << loan->get_interest_rate() << "%" << std::endl;
        std::cout << "Term: " << loan->get_term() << " months" << std::endl;
        std::cout << "Commission: " << loan->calculate_commission() << std::endl;
        std::cout << "Monthly payment: " << loan->calculate_monthly_payment() << std::endl;
        std::cout << "Total payment: " << loan->calculate_total_payment() << std::endl;
        std::cout << "Overpayment: " << loan->calculate_overpayment() << std::endl;
        std::cout << "Remaining debt: " << loan->get_remaining_debt() << std::endl;
        std::cout << "Status: " << loan_status_to_string(loan->get_status()) << std::endl;
        std::cout << "Issued at: " << loan->get_issued_at() << std::endl;
        std::cout << "-----------------------------" << std::endl;
    }
}

void Menu::show_payment_schedule() const {
    int loan_id = read_int("Loan ID: ");
    const Loan* loan = nullptr;

    for (const auto& item : bank.get_loans()) {
        if (item->get_id() == loan_id) {
            loan = item.get();
            break;
        }
    }

    if (loan == nullptr) {
        std::cout << "Loan not found." << std::endl;
        return;
    }

    const PaymentSchedule& schedule = loan->get_payment_schedule();

    if (!schedule.is_generated()) {
        std::cout << "Payment schedule is not generated. Issue the loan first." << std::endl;
        return;
    }

    std::cout << std::endl << "===== PAYMENT SCHEDULE =====" << std::endl;
    std::cout << "Number | Date | Payment | Principal | Interest | Remaining debt" << std::endl;

    for (const Payment& payment : schedule.get_payments()) {
        std::cout << payment.number << " | " << payment.date << " | " << payment.amount << " | " << payment.principal << " | " << payment.interest
                  << " | " << payment.remaining_debt << std::endl;
    }

    std::cout << "Payment count: " << schedule.get_payment_count() << std::endl;
    std::cout << "Total payment: " << schedule.get_total_payment() << std::endl;
    std::cout << "Total interest: " << schedule.get_total_interest() << std::endl;
}

void Menu::show_bank_information() const {
    std::cout << std::endl << "===== BANK INFORMATION =====" << std::endl;
    std::cout << "Name: " << bank.get_name() << std::endl;
    std::cout << "Available funds: " << bank.get_available_funds() << std::endl;
    std::cout << "Clients: " << bank.get_clients().size() << std::endl;
    std::cout << "Applications: " << bank.get_applications().size() << std::endl;
    std::cout << "Pending applications: " << bank.get_pending_application_count() << std::endl;
    std::cout << "Contracts: " << bank.get_contracts().size() << std::endl;
    std::cout << "Loans: " << bank.get_loans().size() << std::endl;
}

void Menu::deposit_funds() {
    double amount = read_double("Deposit amount: ");

    if (bank.deposit_funds(amount)) {
        std::cout << "Funds deposited successfully." << std::endl;
        std::cout << "Available funds: " << bank.get_available_funds() << std::endl;
    } else {
        std::cout << "Deposit failed." << std::endl;
    }
}

void Menu::run() {
    std::cout << std::fixed << std::setprecision(2);

    while (true) {
        try {
            show_menu();
            int choice = read_int("Select option: ");

            switch (choice) {
                case 1:
                    register_client();
                    break;
                case 2:
                    show_clients();
                    break;
                case 3:
                    submit_application();
                    break;
                case 4:
                    show_applications();
                    break;
                case 5:
                    process_application();
                    break;
                case 6:
                    prepare_contract();
                    break;
                case 7:
                    sign_contract();
                    break;
                case 8:
                    show_contracts();
                    break;
                case 9:
                    issue_loan();
                    break;
                case 10:
                    complete_application();
                    break;
                case 11:
                    show_loans();
                    break;
                case 12:
                    show_payment_schedule();
                    break;
                case 13:
                    show_bank_information();
                    break;
                case 14:
                    deposit_funds();
                    break;
                case 0:
                    std::cout << "Goodbye!" << std::endl;
                    return;
                default:
                    std::cout << "Invalid option." << std::endl;
            }
        } catch (const std::exception& error) {
            if (std::cin.eof()) {
                std::cout << std::endl << "Input closed." << std::endl;
                return;
            }
            if (!std::cin) {
                throw;
            }
            std::cout << "Error: " << error.what() << std::endl;
        }
    }
}
