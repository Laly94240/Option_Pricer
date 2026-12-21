#include "AmericanPutOption.h"

AmericanPutOption::AmericanPutOption(double expiry, double strike)
	: AmericanOption(expiry, strike)
{
}

double AmericanPutOption::payoff(double z) const
{
    if (getStrike() - z > 0) {
        return getStrike() - z;
    }
    return 0;
}
