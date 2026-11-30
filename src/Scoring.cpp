#include "../include/Scoring.h"
#include <cmath>
#include <limits>

int Scoring::get_min_score() const {
    return min_score;
}

int Scoring::get_max_score() const {
    return max_score;
}

double Scoring::get_max_debt_ratio() const {
    return max_debt_ratio;
}

int Scoring::calculate_age_score(int age) const {
    if (age < 18) {
        return 0;
    }
    if (age <= 24) {
        return 10;
    }
    if (age <= 60) {
        return 20;
    }
    if (age <= 70) {
        return 10;
    }

    return 5;
}

int Scoring::calculate_income_score(double monthly_income) const {
    if (monthly_income < 10000) {
        return 0;
    }
    if (monthly_income < 20000) {
        return 10;
    }
    if (monthly_income < 30000) {
        return 20;
    }

    return 30;
}

double Scoring::calculate_debt_ratio(const Client& client, double monthly_payment) const {
    double available_income = client.get_available_income();

    if (available_income <= 0 or monthly_payment <= 0) {
        return std::numeric_limits<double>::infinity();
    }

    return monthly_payment / available_income;
}

int Scoring::calculate_debt_score(double debt_ratio) const {
    if (debt_ratio <= 0.2) {
        return 50;
    }
    if (debt_ratio <= 0.3) {
        return 40;
    }
    if (debt_ratio <= 0.4) {
        return 30;
    }
    if (debt_ratio <= max_debt_ratio) {
        return 20;
    }

    return 0;
}

int Scoring::calculate_score(const Client& client, double monthly_payment) const {

    if (!client.validate() or monthly_payment <= 0) {
        return 0;
    }

    int score = 0;
    score += calculate_age_score(client.get_age());
    score += calculate_income_score(client.get_monthly_income());

    double debt_ratio = calculate_debt_ratio(client, monthly_payment);
    score += calculate_debt_score(debt_ratio);

    return score;
}

bool Scoring::can_approve(const Client& client, double monthly_payment) const {
    if (!client.validate() or monthly_payment <= 0) {
        return false;
    }

    double debt_ratio = calculate_debt_ratio(client, monthly_payment);
    int score = calculate_score(client, monthly_payment);

    return score >= min_score and debt_ratio <= max_debt_ratio;
}

bool Scoring::evaluate(const Client& client, LoanApplication& application, double monthly_payment) const {
    if (!client.validate() or !application.validate() or monthly_payment <= 0) {
        return false;
    }
    if (client.get_id() != application.get_client_id()) {
        return false;
    }
    if (application.get_status() != ApplicationStatus::VERIFIED) {
        return false;
    }
    int score = calculate_score(client, monthly_payment);

    return application.mark_scored(score);
}
