#include "EuropeanDigitalOption.h"
#include <stdexcept>

using namespace std;

EuropeanDigitalOption::EuropeanDigitalOption(double expiry, double strike)
	: Option(expiry), _strike(strike)
{
	if (expiry < 0 || strike < 0)
		throw invalid_argument("Expiry and strike must be nonnegative");
}

double EuropeanDigitalOption::getStrike() const
{
	return _strike;
}
