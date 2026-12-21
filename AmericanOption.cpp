#include "AmericanOption.h"
#include <stdexcept>

AmericanOption::AmericanOption(double expiry, double strike)
	: Option(expiry), _strike(strike)
{
	if (expiry < 0 || strike < 0)
		throw std::invalid_argument("Expiry and strike must be nonnegative");
}

bool AmericanOption::isAmericanOption() const
{
	return true;
}

double AmericanOption::getStrike() const
{
	return _strike;
}
