#include "main.h"
#include "CallOption.h"
#include "PutOption.h"
#include "EuropeanDigitalCallOption.h"
#include "EuropeanDigitalPutOption.h"
#include "BlackScholesPricer.h"
#include "CRRPricer.h"
#include "BinaryTree.h"
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>

using namespace std;

// Affiche la valeur, l'attendu et OK/KO selon la tolerance
static void check(const string& name, double value, double expected, double tol = 1e-3)
{
    bool ok = fabs(value - expected) <= tol;
    cout << name << " : " << value << " (attendu : ~" << expected << ") -> " << (ok ? "OK" : "KO") << endl;
}

// Parametres CRR calibres pour converger vers Black-Scholes : h = T/N
static void crrParams(double r, double sigma, double T, int N, double& U, double& D, double& R)
{
    double h = T / N;
    R = exp(r * h) - 1.0;
    U = exp(r * h + sigma * sqrt(h)) - 1.0;
    D = exp(r * h - sigma * sqrt(h)) - 1.0;
}

int main()
{
    double S = 100.0;
    double K = 100.0;
    double T = 1.0;
    double r = 0.05;
    double sigma = 0.2;

    CallOption call(T, K);
    PutOption put(T, K);
    EuropeanDigitalCallOption dCall(T, K);
    EuropeanDigitalPutOption dPut(T, K);

    BlackScholesPricer callPricer(&call, S, r, sigma);
    BlackScholesPricer putPricer(&put, S, r, sigma);
    BlackScholesPricer dCallPricer(&dCall, S, r, sigma);
    BlackScholesPricer dPutPricer(&dPut, S, r, sigma);

    // === 1. Black-Scholes : options vanilles ===
    cout << "=== Black-Scholes vanilles ===" << endl;
    check("Call Price", callPricer(), 10.4506);
    check("Call Delta", callPricer.delta(), 0.6368);
    check("Put Price ", putPricer(), 5.5735);
    check("Put Delta ", putPricer.delta(), -0.3632);
    check("Parite C - P", callPricer() - putPricer(), S - K * exp(-r * T)); // ~4.8771

    // === 2. Black-Scholes : options digitales ===
    cout << "\n=== Black-Scholes digitales ===" << endl;
    check("Digital Call Price", dCallPricer(), 0.5323);
    check("Digital Call Delta", dCallPricer.delta(), 0.01876, 1e-4);
    check("Digital Put Price ", dPutPricer(), 0.4189);
    check("Digital Put Delta ", dPutPricer.delta(), -0.01876, 1e-4);
    check("Digital Call + Put (= e^{-rT})", dCallPricer() + dPutPricer(), exp(-r * T));
    check("Delta digital call + put (= 0)", dCallPricer.delta() + dPutPricer.delta(), 0.0, 1e-12);

    // Payoffs digitaux (le test sur le strike est inclusif des deux cotes)
    cout << "\n=== Payoffs digitaux (K = 100) ===" << endl;
    cout << "dCall.payoff(99)  = " << dCall.payoff(99.0) << " (attendu 0)" << endl;
    cout << "dCall.payoff(100) = " << dCall.payoff(100.0) << " (attendu 1)" << endl;
    cout << "dPut.payoff(100)  = " << dPut.payoff(100.0) << " (attendu 1)" << endl;
    cout << "dPut.payoff(101)  = " << dPut.payoff(101.0) << " (attendu 0)" << endl;

    // === 3. BinaryTree : affichage (a comparer avec la figure du sujet) ===
    cout << "\n=== BinaryTree<int> N = 3 ===" << endl;
    BinaryTree<int> tree;
    tree.setDepth(3);
    for (int n = 0; n <= 3; ++n)
        for (int i = 0; i <= n; ++i)
            tree.setNode(n, i, 10 * n + i);
    tree.display();
    check("getNode(2, 1)", tree.getNode(2, 1), 21, 0);

    // === 4. CRR : options vanilles, N = 15 ===
    int N = 15;
    double U, D, R;
    crrParams(r, sigma, T, N, U, D, R);

    CRRPricer crrCall(&call, N, S, U, D, R);
    CRRPricer crrPut(&put, N, S, U, D, R);

    cout << "\n=== CRR vanilles (N = " << N << ") ===" << endl;
    cout << "Call CRR (arbre)        : " << crrCall() << endl;
    cout << "Call CRR (formule close): " << crrCall(true) << endl;
    cout << "Put  CRR (arbre)        : " << crrPut() << endl;
    cout << "Put  CRR (formule close): " << crrPut(true) << endl;
    check("Arbre = formule close (call)", crrCall(), crrCall(true), 1e-8);
    check("Arbre = formule close (put) ", crrPut(), crrPut(true), 1e-8);
    cout << "H(1,1) call             : " << crrCall.get(1, 1) << endl;
    cout << "H(0,0) = operator()     : " << crrCall.get(0, 0) << endl;

    // === 5. CRR : options digitales ===
    CRRPricer crrDCall(&dCall, N, S, U, D, R);
    CRRPricer crrDPut(&dPut, N, S, U, D, R);
    cout << "\n=== CRR digitales (N = " << N << ") ===" << endl;
    cout << "Digital Call CRR (arbre / close) : " << crrDCall() << " / " << crrDCall(true) << " (BS : " << dCallPricer() << ")" << endl;
    cout << "Digital Put  CRR (arbre / close) : " << crrDPut() << " / " << crrDPut(true) << " (BS : " << dPutPricer() << ")" << endl;

    // === 6. Convergence de CRR vers Black-Scholes (necessite le BinaryTree corrige) ===
    cout << "\n=== Convergence CRR -> Black-Scholes (call vanille) ===" << endl;
    int Ns[] = { 15, 50, 100, 200 };
    for (int n : Ns)
    {
        double Un, Dn, Rn;
        crrParams(r, sigma, T, n, Un, Dn, Rn);
        CRRPricer p(&call, n, S, Un, Dn, Rn);
        cout << "N = " << n << " : arbre " << p() << " | close " << p(true)
            << " | BS " << callPricer() << " | ecart " << fabs(p() - callPricer()) << endl;
    }

    // === 7. Exceptions ===
    cout << "\n=== Exceptions ===" << endl;
    try { CallOption bad(-1.0, K); cout << "KO : pas d'exception (expiry < 0)" << endl; }
    catch (const invalid_argument& e) { cout << "OK : " << e.what() << endl; }

    try { EuropeanDigitalCallOption bad(T, -5.0); cout << "KO : pas d'exception (strike < 0)" << endl; }
    catch (const invalid_argument& e) { cout << "OK : " << e.what() << endl; }

    try { CRRPricer bad(&call, 3, S, 0.01, -0.02, 0.05); cout << "KO : pas d'exception (R > U)" << endl; }
    catch (const invalid_argument& e) { cout << "OK : " << e.what() << endl; }

    try { crrCall.get(20, 0); cout << "KO : pas d'exception (n > N)" << endl; }
    catch (const out_of_range& e) { cout << "OK : " << e.what() << endl; }

    return 0;
}