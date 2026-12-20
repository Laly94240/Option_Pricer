#pragma once
#include "Option.h"
#include "EuropeanVanillaOption.h"

class EuropeanDigitalOption : public Option
{
	friend class BlackScholesPricer;

public:
	EuropeanDigitalOption(double expiry, double strike);
	virtual optionType getOptionType() const = 0;

protected:
	double getStrike() const; // protected : pas de membre public supplementaire

private:
	double _strike;
};

