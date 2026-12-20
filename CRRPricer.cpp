#include "CRRPricer.h"
#include <cmath>
#include <stdexcept>

using namespace std;

// Partie II : U, D, R donnes directement
CRRPricer::CRRPricer(Option* option, int depth, double asset_price, double up, double down, double interest_rate)
	: _option(option), _depth(depth), _asset_price(asset_price), _up(up), _down(down), _interest_rate(interest_rate), _computed(false)
{
	init();
}

// Partie IV : U, D, R calcules a partir de r et sigma, avec h = T / N
CRRPricer::CRRPricer(Option* option, int depth, double asset_price, double r, double volatility)
	: _option(option), _depth(depth), _asset_price(asset_price), _computed(false)
{
	if (option == nullptr)
		throw invalid_argument("Option cannot be null");
	if (depth <= 0)
		throw invalid_argument("Depth must be positive");

	double h = option->getExpiry() / depth;
	double drift = (r + 0.5 * volatility * volatility) * h;
	_up = exp(drift + volatility * sqrt(h)) - 1.0;     // U = e^((r + s^2/2)h + s sqrt(h)) - 1
	_down = exp(drift - volatility * sqrt(h)) - 1.0;   // D = e^((r + s^2/2)h - s sqrt(h)) - 1
	_interest_rate = exp(r * h) - 1.0;                 // R = e^(rh) - 1
	init();
}

void CRRPricer::init()
{
	// Here we check for the basic conditions 
	if (_option == nullptr)
		throw invalid_argument("Option cannot be null");
	if (_option->isAsianOption())
		throw invalid_argument("CRRPricer cannot price Asian options");
	if (_depth < 0)
		throw invalid_argument("Depth must be nonnegative");
	if (_asset_price <= 0)
		throw invalid_argument("Asset price must be positive");
	if (_down <= -1.0)
		throw invalid_argument("Down factor D must be greater than -1");

	// Condition to see if there is arbitrage: D < R < U 
	if (!(_down < _interest_rate && _interest_rate < _up))
		throw invalid_argument("Arbitrage detected: the condition D < R < U is not satisfied");

	_q = (_interest_rate - _down) / (_up - _down);

	_tree.setDepth(_depth);
	_exercise.setDepth(_depth);
}

double CRRPricer::stockPrice(int n, int i) const
{
	return _asset_price * pow(1.0 + _up, i) * pow(1.0 + _down, n - i);
}

void CRRPricer::compute()
{
	bool american = _option->isAmericanOption();

	// Payoffs at maturity: H(N, i) = h(S(N, i))
	for (int i = 0; i <= _depth; ++i)
	{
		_tree.setNode(_depth, i, _option->payoff(stockPrice(_depth, i)));
		_exercise.setNode(_depth, i, true);   // a maturite, exercer = valeur intrinseque
	}

	// Backward induction: H(n, i) = (q H(n+1, i+1) + (1-q) H(n+1, i)) / (1+R)
	for (int n = _depth - 1; n >= 0; --n)
	{
		for (int i = 0; i <= n; ++i)
		{
			double continuation = (_q * _tree.getNode(n + 1, i + 1) + (1.0 - _q) * _tree.getNode(n + 1, i))
				/ (1.0 + _interest_rate);

			if (american)
			{
				// Americaine : max(valeur de continuation, valeur intrinseque)
				double intrinsic = _option->payoff(stockPrice(n, i));
				bool exercise = (intrinsic >= continuation);
				_exercise.setNode(n, i, exercise);
				_tree.setNode(n, i, exercise ? intrinsic : continuation);
			}
			else
			{
				_exercise.setNode(n, i, false);
				_tree.setNode(n, i, continuation);
			}
		}
	}
	_computed = true;
}

double CRRPricer::get(int n, int i)
{
	if (n < 0 || n > _depth || i < 0 || i > n)
		throw out_of_range("Invalid node (n, i): need 0 <= n <= N and 0 <= i <= n");

	if (!_computed)
		compute();
	return _tree.getNode(n, i);
}

bool CRRPricer::getExercise(int n, int i)
{
	if (n < 0 || n > _depth || i < 0 || i > n)
		throw out_of_range("Invalid node (n, i): need 0 <= n <= N and 0 <= i <= n");

	if (!_computed)
		compute();
	return _exercise.getNode(n, i);
}

double CRRPricer::operator()(bool closed_form)
{
	// La formule fermee ne marche que pour les europeennes :
	// pour une americaine, on utilise toujours la procedure CRR
	if (!closed_form || _option->isAmericanOption())
	{
		if (!_computed)
			compute();
		return _tree.getNode(0, 0);
	}

	// H(0,0) = 1/(1+R)^N * sum_i N!/(i!(N-i)!) q^i (1-q)^(N-i) h(S(N,i))
	// The binomial coefficient is computed via lgamma to avoid overflow.
	double sum = 0.0;
	for (int i = 0; i <= _depth; ++i)
	{
		double logCoeff = lgamma(_depth + 1.0) - lgamma(i + 1.0) - lgamma(_depth - i + 1.0);
		double weight = exp(logCoeff + i * log(_q) + (_depth - i) * log(1.0 - _q));
		sum += weight * _option->payoff(stockPrice(_depth, i));
	}
	return sum / pow(1.0 + _interest_rate, _depth);
}