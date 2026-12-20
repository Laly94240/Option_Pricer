#pragma once
#include "EuropeanDigitalOption.h"

class EuropeanDigitalCallOption : public EuropeanDigitalOption
{
public:
	EuropeanDigitalCallOption(double expiry, double strike);
	optionType getOptionType() const override;
	double payoff(double z) const override;
};