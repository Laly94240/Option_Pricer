#include "BlackScholesMCPricer.h"
#include "AsianOption.h"
#include "MT.h"
#include <cmath>
#include <stdexcept>
#include <limits>
#include <vector>

BlackScholesMCPricer::BlackScholesMCPricer(Option* option, double initial_price, double interest_rate, double volatility)
	: _option(option), _initial_price(initial_price), _interest_rate(interest_rate),
	_volatility(volatility), _nbPaths(0), _sum(0.0), _sumSquares(0.0)
{
	if (option == nullptr)
		throw std::invalid_argument("Option cannot be null");
}

int BlackScholesMCPricer::getNbPaths() const
{
	return _nbPaths;
}

void BlackScholesMCPricer::generate(int nb_paths)
{
	if (nb_paths <= 0) {
		throw std::invalid_argument("Number of paths must be positive");
	}
	std::vector<double> date;

	if (_option->isAsianOption()) {
		AsianOption* asian = static_cast<AsianOption*>(_option);
		date = asian->getTimeSteps();
	}
	else {
		date.push_back(_option->getExpiry());
	}
	for (int i = 0; i < nb_paths; i++) {
		double S = _initial_price;
		double previous_time = 0.0;
		std::vector<double> price_simu;
		for (int j = 0; j < date.size(); j++) {
			double dt = date[j] - previous_time;
			double Z = MT::rand_norm();
			double drift = (_interest_rate - std::pow(_volatility, 2) / 2) * dt;
			double diffusion = _volatility * std::sqrt(dt) * Z;
			S = S * std::exp(drift + diffusion);
			price_simu.push_back(S);
			previous_time = date[j];
		}
		double payoff = _option->payoffPath(price_simu);
		double X = std::exp(-_interest_rate * _option->getExpiry()) * payoff;
		_sum += X;
		_sumSquares += X * X;
	}
	_nbPaths += nb_paths;
}

double BlackScholesMCPricer::operator()() const
{
	if (_nbPaths == 0)
		throw std::logic_error("No path generated yet: call generate() first");

	return _sum / _nbPaths;
}

std::vector<double> BlackScholesMCPricer::confidenceInterval() const
{
	if (_nbPaths < 2) {
		throw std::logic_error("Not enough paths");
	}

	double mean = _sum / _nbPaths;
	double variance = (_sumSquares - std::pow(_sum, 2) / _nbPaths) / (_nbPaths - 1);

	if (variance < 0) {
		variance = 0;
	}

	double margin = 1.96 * std::sqrt(variance / _nbPaths);

	return { mean - margin, mean + margin };
}