#include "EuropeanDigitalCallOption.h"

EuropeanDigitalCallOption::EuropeanDigitalCallOption(double expiry, double strike)
	: EuropeanDigitalOption(expiry, strike)
{
}

optionType EuropeanDigitalCallOption::getOptionType() const
{
	return Call;
}

double EuropeanDigitalCallOption::payoff(double z) const
{
	return (z >= getStrike()) ? 1.0 : 0.0;
}