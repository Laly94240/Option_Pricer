#include "AsianCallOption.h"
#include "AsianOption.h"
#include <vector>

AsianCallOption::AsianCallOption(std::vector<double> path, double strike) :AsianOption(path) {
	this->strike = strike;
}

double AsianCallOption:: payoff(double z) const {
	if (z-strike > 0) {
		return z-strike;
	}
	return 0;
}