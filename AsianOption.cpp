#include "AsianOption.h"
#include <iostream>
#include <vector>
#include <string>

AsianOption::AsianOption(std::vector<double> TimeSteps) :Option(TimeSteps.back()) {
	this->TimeSteps = TimeSteps;
}
std::vector<double> AsianOption::getTimeSteps() {
	return TimeSteps;
}

double AsianOption::payoffPath(std::vector<double> path) const {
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