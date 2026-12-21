#include "AmericanCallOption.h"

AmericanCallOption::AmericanCallOption(double expiry, double strike)
	: AmericanOption(expiry, strike)
{
}

double AmericanCallOption::payoff(double z) const
{
    if (z - getStrike() > 0) {
        return z - getStrike();
    }
    return 0;
}