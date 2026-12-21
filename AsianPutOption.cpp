#include "AsianPutOption.h"
#include <vector>

AsianPutOption::AsianPutOption(std::vector<double> path, double strike) :AsianOption(path) {
	this->strike = strike;
}

double AsianPutOption::payoff(double z) const {
	if (strike - z > 0) {
		return strike - z;
	}
	return 0;
}