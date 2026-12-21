#include "EuropeanDigitalCallOption.h"

EuropeanDigitalCallOption::EuropeanDigitalCallOption(double expiry, double strike): EuropeanDigitalOption(expiry, strike) {}

optionType EuropeanDigitalCallOption::GetOptionType() const
{
	return optionType::call;
}

double EuropeanDigitalCallOption::payoff(double spotPrice) const
{
	return (spotPrice >= getStrike()) ? 1.0 : 0.0; // en gros si c sup ca retourne 1 sinon 0 mais c écrit mieux
}