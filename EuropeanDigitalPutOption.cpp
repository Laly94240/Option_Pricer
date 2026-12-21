#include "EuropeanDigitalPutOption.h"

EuropeanDigitalPutOption::EuropeanDigitalPutOption(double expiry, double strike) : EuropeanDigitalOption(expiry, strike) {}

optionType EuropeanDigitalPutOption::GetOptionType() const
{
	return optionType::put;
}

double EuropeanDigitalPutOption::payoff(double spotPrice) const
{
	return (spotPrice <= getStrike()) ? 1.0 : 0.0; // en gros si c inf ca retourne 1 sinon 0 mais c écrit mieux
}