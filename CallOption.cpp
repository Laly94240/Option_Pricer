#include "CallOption.h"
#include <algorithm>

CallOption::CallOption(double expiry, double strike) : EuropeanVanillaOption(expiry, strike) {}

optionType CallOption::GetOptionType() const
{
	return optionType::call;
}

double CallOption::payoff(double spotPrice) const
{
	return std::max(spotPrice - getStrike(), 0.0);
}