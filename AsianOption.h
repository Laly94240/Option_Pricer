#pragma once
#include "Option.h"
#include <vector>

class AsianOption : public Option {
public:
	AsianOption(std::vector<double> TimeSteps);
	std::vector<double> getTimeSteps();
	double payoffPath(std::vector<double> path) const override;
	bool isAsianOption() const override;
private:
	std::vector<double> TimeSteps;
};