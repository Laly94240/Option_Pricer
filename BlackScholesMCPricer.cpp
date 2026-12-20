#include "BlackScholesMCPricer.h"
#include "AsianOption.h"
#include "MT.h"
#include <cmath>
#include <stdexcept>
#include <limits>

BlackScholesMCPricer::BlackScholesMCPricer(Option* option, double initial_price, double interest_rate, double volatility)
	: _option(option), _initial_price(initial_price), _interest_rate(interest_rate),
	  _volatility(volatility), _nbPaths(0), _estimate(0.0), _sumSquares(0.0)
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
	if (nb_paths <= 0)
		throw std::invalid_argument("nb_paths must be positive");

	// Dates d'observation : t1..tm pour une asiatique, seulement T sinon (m = 1)
	std::vector<double> times;
	if (_option->isAsianOption())
		times = static_cast<AsianOption*>(_option)->getTimeSteps();
	else
		times.push_back(_option->getExpiry());

	double r = _interest_rate, sigma = _volatility;
	double discount = std::exp(-r * _option->getExpiry());
	double sumNew = 0.0;
	std::vector<double> path(times.size());

	for (int p = 0; p < nb_paths; ++p)
	{
		double S = _initial_price;
		double previous = 0.0;
		for (size_t k = 0; k < times.size(); ++k)
		{
			double dt = times[k] - previous;
			S *= std::exp((r - 0.5 * sigma * sigma) * dt + sigma * std::sqrt(dt) * MT::rand_norm());
			path[k] = S;
			previous = times[k];
		}
		double x = discount * _option->payoffPath(path);
		sumNew += x;
		_sumSquares += x * x;
	}

	// Mise a jour de la moyenne, sans stocker aucune trajectoire
	_estimate = (_estimate * _nbPaths + sumNew) / (_nbPaths + nb_paths);
	_nbPaths += nb_paths;
}

double BlackScholesMCPricer::operator()() const
{
	if (_nbPaths == 0)
		throw std::logic_error("No path generated yet: call generate() first");
	return _estimate;
}
std::vector<double> BlackScholesMCPricer::confidenceInterval() const
{
	// Moins de 100 trajectoires : l'approximation normale n'est pas fiable
	// (par exemple, si les 10 premiers payoffs valent tous 0, l'ecart-type vaut 0
	// et l'intervalle serait de largeur nulle). On renvoie un intervalle infini.
	if (_nbPaths < 100)
	{
		double inf = std::numeric_limits<double>::infinity();
		return { -inf, inf };
	}
	double n = _nbPaths;
	double variance = (_sumSquares - n * _estimate * _estimate) / (n - 1.0);
	double halfWidth = 1.96 * std::sqrt(variance / n);
	return { _estimate - halfWidth, _estimate + halfWidth };
}