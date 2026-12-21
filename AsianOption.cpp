#include "AsianOption.h"
#include <vector>
#include <stdexcept>

static double checkTimeSteps(const std::vector<double>& TimeSteps)
{
	if (TimeSteps.empty()) {
		throw std::invalid_argument("TimeSteps cannot be empty");
	}

	double previous_time = 0.0;

	for (int i = 0; i < TimeSteps.size(); i++) {
		if (TimeSteps[i] < previous_time) {
			throw std::invalid_argument("Invalid observation dates");
		}
		previous_time = TimeSteps[i];
	}

	return TimeSteps.back();
}

AsianOption::AsianOption(std::vector<double> TimeSteps) :Option(checkTimeSteps(TimeSteps)) {
	this->TimeSteps = TimeSteps;
}

std::vector<double> AsianOption::getTimeSteps() const {
	return TimeSteps;
}

double AsianOption::payoffPath(std::vector<double> path) const {
	if (path.empty()) {
		throw std::invalid_argument("Path cannot be empty");
	}

	double sum = 0;
	int n = path.size();
	for (int i = 0; i < n; i++) {
		sum += path[i];
	}
	double moyenne = sum / n;
	return payoff(moyenne);
}

bool AsianOption::isAsianOption() const {
	return true;
}