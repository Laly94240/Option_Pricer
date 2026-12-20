#include "AsianCallOption.h"
#include "AsianOption.h"
#include <vector>

AsianCallOption::AsianCallOption(double strike, std::vector<double> path) :AsianOption(path) {
	this->strike = strike;
}

double AsianCallOption:: payoff(double z) const {
	if (z-strike > 0) {
		return z-strike;
	}
	return 0;
}