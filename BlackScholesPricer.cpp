#include "BlackScholesPricer.h"
#include <cmath>
#include <stdexcept>

using namespace std;

// Constructeur pour les options vanille (call / put)
BlackScholesPricer::BlackScholesPricer(EuropeanVanillaOption* option, double asset_price, double interest_rate, double volatility)
	: _asset_price(asset_price), _interest_rate(interest_rate), _volatility(volatility)
{
	if (option == nullptr || asset_price < 0 || volatility < 0)
		throw invalid_argument("Option cannot be null, and asset price and volatility must be non negative");
	_strike = option->_strike;          // acces grace a friend
	_expiry = option->getExpiry();
	_type = option->getOptionType();
	_isDigital = false;
}

// Constructeur pour les options digitales
BlackScholesPricer::BlackScholesPricer(EuropeanDigitalOption* option, double asset_price, double interest_rate, double volatility)
	: _asset_price(asset_price), _interest_rate(interest_rate), _volatility(volatility)
{
	if (option == nullptr || asset_price < 0 || volatility < 0)
		throw invalid_argument("Option cannot be null, and asset price and volatility must be non negative");
	_strike = option->_strike;
	_expiry = option->getExpiry();
	_type = option->getOptionType();
	_isDigital = true;
}

double BlackScholesPricer::normalCDF(double x) const
{
	return 0.5 * erfc(-x / sqrt(2.0));
}

double BlackScholesPricer::normalPDF(double x) const
{
	const double pi = 3.14159265358979323846;
	return exp(-0.5 * x * x) / sqrt(2.0 * pi);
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
		if (_type == Call)
			return discount * normalCDF(d2());       // e^(-rT) N(d2)
		return discount * normalCDF(-d2());          // e^(-rT) N(-d2)
	}

	if (_type == Call)
		return _asset_price * normalCDF(d1()) - _strike * discount * normalCDF(d2());
	return _strike * discount * normalCDF(-d2()) - _asset_price * normalCDF(-d1());
}

double BlackScholesPricer::delta()
{
	if (_isDigital)
	{
		double d = exp(-_interest_rate * _expiry) * normalPDF(d2()) / (_asset_price * _volatility * sqrt(_expiry));
		if (_type == Call)
			return d;
		return -d;
	}

	if (_type == Call)
		return normalCDF(d1());
	return normalCDF(d1()) - 1.0;
}