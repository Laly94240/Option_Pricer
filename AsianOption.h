#pragma once
#include "Option.h"
#include <vector>

class AsianOption : public Option
{
public:
	AsianOption(std::vector<double> timeSteps);
	std::vector<double> getTimeSteps() const;
	double payoffPath(std::vector<double> path) override;
	bool isAsianOption() override;
private:
	std::vector<double> _timeSteps;
};