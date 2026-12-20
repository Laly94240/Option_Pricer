#pragma once
#include <cmath>
#include "EuropeanVanillaOption.h"
#include "EuropeanDigitalOption.h"

class BlackScholesPricer
{
private:
	// Donnees recuperees de l'option dans le constructeur
	double _strike;
	double _expiry;
	optionType _type;
	bool _isDigital;

	double _asset_price;
	double _interest_rate;
	double _volatility;

	double normalCDF(double x) const;   // N(x)
	double normalPDF(double x) const;   // densite de la loi normale
	double d1() const;
	double d2() const;

public:
	BlackScholesPricer(EuropeanVanillaOption* option, double asset_price, double interest_rate, double volatility);
	BlackScholesPricer(EuropeanDigitalOption* option, double asset_price, double interest_rate, double volatility);
	double operator()();
	double delta();
};