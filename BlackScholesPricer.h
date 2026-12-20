#pragma once
#include "EuropeanVanillaOption.h"
#include "EuropeanDigitalOption.h"

class BlackScholesPricer
{
private:
	double _expiry;
	double _strike;
	optionType _type;
	bool _isDigital;
	double _asset_price;
	double _interest_rate;
	double _volatility;

	double normalCDF(double x) const;
	double normalPDF(double x) const;
	double d1() const;
	double d2() const;

public:
	BlackScholesPricer(EuropeanVanillaOption* option, double asset_price, double interest_rate, double volatility);
	BlackScholesPricer(EuropeanDigitalOption* option, double asset_price, double interest_rate, double volatility);
	double operator()();
	double delta();
};