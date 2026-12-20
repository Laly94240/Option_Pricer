#include "BlackScholesPricer.h"
#include <cmath>
#include <stdexcept>

using namespace std;
BlackScholesPricer::BlackScholesPricer(EuropeanVanillaOption* option, double asset_price, double interest_rate, double volatility)
	: _asset_price(asset_price), _interest_rate(interest_rate), _volatility(volatility), _isDigital(false)
{
	if (option == nullptr || asset_price < 0 || volatility < 0)
		throw invalid_argument("Option cannot be null, and asset price and volatility must be non negative");

	_expiry = option->getExpiry();
	_strike = option->_strike;
	_type = option->getOptionType();
}

BlackScholesPricer::BlackScholesPricer(EuropeanDigitalOption* option, double asset_price, double interest_rate, double volatility)
	: _asset_price(asset_price), _interest_rate(interest_rate), _volatility(volatility), _isDigital(true)
{
	if (option == nullptr || asset_price < 0 || volatility < 0)
		throw invalid_argument("Option cannot be null, and asset price and volatility must be non negative");

	_expiry = option->getExpiry();
	_strike = option->_strike;
	_type = option->getOptionType();
}

double BlackScholesPricer::normalCDF(double x) const
{
	return 0.5 * erfc(-x / sqrt(2.0));
}

double BlackScholesPricer::normalPDF(double x) const
{
	return exp(-0.5 * x * x) / sqrt(2.0 * acos(-1.0));
}

double BlackScholesPricer::d1() const
{
	return (log(_asset_price / _strike) + (_interest_rate + 0.5 * _volatility * _volatility) * _expiry)
		/ (_volatility * sqrt(_expiry));
}

double BlackScholesPricer::d2() const
{
	return d1() - _volatility * sqrt(_expiry);
}

double BlackScholesPricer::operator()()
{
	double discount = exp(-_interest_rate * _expiry);

	if (_isDigital)
	{
		// formule de base du call digital :  e^{-rT} N(d2) ; Put digital : e^{-rT} N(-d2)
		return (_type == Call) ? discount * normalCDF(d2()) : discount * normalCDF(-d2());
	}

	if (_type == Call)
		return _asset_price * normalCDF(d1()) - _strike * discount * normalCDF(d2());
	return _strike * discount * normalCDF(-d2()) - _asset_price * normalCDF(-d1());
}

double BlackScholesPricer::delta()
{
	if (_isDigital)
	{
		// dC/dS = e^{-rT} phi(d2) / (S sigma sqrt(T))    formule de base pour le put digital à l'opposé
		double value = exp(-_interest_rate * _expiry) * normalPDF(d2())
			/ (_asset_price * _volatility * sqrt(_expiry));
		return (_type == Call) ? value : -value;
	}

	return (_type == Call) ? normalCDF(d1()) : normalCDF(d1()) - 1.0;
}
