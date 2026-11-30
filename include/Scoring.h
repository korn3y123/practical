#ifndef SCORING_H
#define SCORING_H

#include "Client.h"
#include "LoanApplication.h"

class Scoring {
private:
    int min_score = 60;
    int max_score = 100;
    double max_debt_ratio = 0.5;

    int calculate_age_score(int age) const;
    int calculate_income_score(double monthly_income) const;
    int calculate_debt_score(double debt_ratio) const;

public:
    Scoring() = default;

    int get_min_score() const;
    int get_max_score() const;
    double get_max_debt_ratio() const;

    double calculate_debt_ratio(const Client& client, double monthly_payment) const;
    int calculate_score(const Client& client, double monthly_payment) const;
    bool can_approve(const Client& client, double monthly_payment) const;
    bool evaluate(const Client& client, LoanApplication& application, double monthly_payment) const;
};

#endif // SCORING_H