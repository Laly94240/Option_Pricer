#include "EuropeanDigitalPutOption.h"

EuropeanDigitalPutOption::EuropeanDigitalPutOption(double expiry, double strike)
	: EuropeanDigitalOption(expiry, strike)
{
}

optionType EuropeanDigitalPutOption::getOptionType() const
{
	return Put;
}

double EuropeanDigitalPutOption::payoff(double z) const
{
	return (z <= getStrike()) ? 1.0 : 0.0;
}