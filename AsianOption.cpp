#include "AsianOption.h"

AsianOption::AsianOption(std::vector<double> timeSteps)
	: Option(timeSteps.empty() ? 0.0 : timeSteps.back()), _timeSteps(timeSteps)
{
}

std::vector<double> AsianOption::getTimeSteps() const
{
	return _timeSteps;
}

double AsianOption::payoffPath(std::vector<double> path)
{
	double sum = 0.0;
	for (double s : path)
		sum += s;
	return payoff(sum / path.size());   // payoff de la moyenne
}

bool AsianOption::isAsianOption()
{
	return true;
}