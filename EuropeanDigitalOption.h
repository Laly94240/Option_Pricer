#pragma once
#include "Option.h"
#include "EuropeanVanillaOption.h"   // pour l'enum optionType

class EuropeanDigitalOption : public Option
{
	friend class BlackScholesPricer;

public:
	EuropeanDigitalOption(double expiry, double strike);
	virtual optionType getOptionType() const = 0;

protected:
	double getStrike() const;

private:
	double _strike;
};