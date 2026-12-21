#include "AmericanPutOption.h"

AmericanPutOption::AmericanPutOption(double expiry, double strike)
	: AmericanOption(expiry, strike)
{
}

double AmericanPutOption::payoff(double z) const
{
	return getStrike() > z ? getStrike() - z : 0.0;
}
