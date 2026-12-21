#include "BlackScholesPricer.h"
#include <cmath>
#include <stdexcept>

BlackScholesPricer::BlackScholesPricer(EuropeanVanillaOption* option, double asset_price, double interest_rate, double volatility)
	: _isDigital(false), _asset_price(asset_price), _interest_rate(interest_rate), _volatility(volatility)
{
	if (option == nullptr || asset_price < 0 || volatility < 0) {
		throw std::invalid_argument("Option cannot be null, and asset price and volatility must be non negative");
	}

	_expiry = option->getExpiry();
	_strike = option->_strike;
	_type = option->GetOptionType();
}

BlackScholesPricer::BlackScholesPricer(EuropeanDigitalOption* option, double asset_price, double interest_rate, double volatility)
	: _isDigital(true), _asset_price(asset_price), _interest_rate(interest_rate), _volatility(volatility)
{
	if (option == nullptr || asset_price < 0 || volatility < 0) {
		throw std::invalid_argument("Option cannot be null, and asset price and volatility must be non negative");
	}

	_expiry = option->getExpiry();
	_strike = option->_strike;
	_type = option->GetOptionType();
}

double BlackScholesPricer::normalCDF(double x) const
{
	return 0.5 * std::erfc(-x / std::sqrt(2.0));
}

double BlackScholesPricer::normalPDF(double x) const
{
	return std::exp(-0.5 * x * x) / std::sqrt(2.0 * std::acos(-1.0));
}

double BlackScholesPricer::d1() const
{
	return (std::log(_asset_price / _strike) + (_interest_rate + 0.5 * _volatility * _volatility) * _expiry)
		/ (_volatility * std::sqrt(_expiry));
}

double BlackScholesPricer::d2() const
{
	return d1() - _volatility * std::sqrt(_expiry);
}

double BlackScholesPricer::operator()()
{
	double discount = std::exp(-_interest_rate * _expiry);
	double discountedStrike = _strike * discount;

	// Special cases
	if (_expiry == 0 || _volatility == 0 || _asset_price == 0 || _strike == 0) {

		if (_isDigital) {
			if (_type == optionType::call && _asset_price >= discountedStrike) {
				return discount;
			}
			if (_type == optionType::put && _asset_price <= discountedStrike) {
				return discount;
			}
			return 0;
		}

		if (_type == optionType::call && _asset_price > discountedStrike) {
			return _asset_price - discountedStrike;
		}
		if (_type == optionType::put && discountedStrike > _asset_price) {
			return discountedStrike - _asset_price;
		}
		return 0;
	}

	// formule de base du call digital : e^{-rT} N(d2)
	// Put digital : e^{-rT} N(-d2)
	if (_isDigital) {
		if (_type == optionType::call) {
			return discount * normalCDF(d2());
		}
		return discount * normalCDF(-d2());
	}

	if (_type == optionType::call) {
		return _asset_price * normalCDF(d1()) - discountedStrike * normalCDF(d2());
	}
	return discountedStrike * normalCDF(-d2()) - _asset_price * normalCDF(-d1());
}

double BlackScholesPricer::delta()
{
	double discount = std::exp(-_interest_rate * _expiry);
	double discountedStrike = _strike * discount;

	// Special cases
	if (_strike == 0) {
		if (_isDigital) {
			if (_asset_price == 0 && _type == optionType::put) {
				throw std::logic_error("Delta is undefined");
			}
			return 0;
		}
		if (_type == optionType::call) {
			return 1;
		}
		return 0;
	}

	if (_asset_price == 0) {
		if (_isDigital || _type == optionType::call) {
			return 0;
		}
		return -1;
	}

	if (_expiry == 0 || _volatility == 0) {
		if (_asset_price == discountedStrike) {
			throw std::logic_error("Delta is undefined");
		}

		if (_isDigital) {
			return 0;
		}

		if (_type == optionType::call && _asset_price > discountedStrike) {
			return 1;
		}
		if (_type == optionType::put && _asset_price < discountedStrike) {
			return -1;
		}
		return 0;
	}

	// dC/dS = e^{-rT} phi(d2) / (S sigma sqrt(T))
	// formule de base pour le put digital à l'opposé
	if (_isDigital) {
		double value = discount * normalPDF(d2())
			/ (_asset_price * _volatility * std::sqrt(_expiry));

		if (_type == optionType::call) {
			return value;
		}
		return -value;
	}

	if (_type == optionType::call) {
		return normalCDF(d1());
	}
	return normalCDF(d1()) - 1.0;
}