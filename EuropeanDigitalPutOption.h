#pragma once
#include "EuropeanDigitalOption.h"

class EuropeanDigitalPutOption : public EuropeanDigitalOption
{
public:
	EuropeanDigitalPutOption(double expiry, double strike);
	optionType getOptionType() const override;
	double payoff(double z) const override;
};