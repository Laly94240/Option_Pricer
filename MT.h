#pragma once
#include <random>

// Singleton : le seul std::mt19937 de tout le programme est dans MT
class MT
{
public:
    static double rand_unif(); // tirage de U([0, 1])
    static double rand_norm(); // tirage de N(0, 1)

private:
    MT();                                // constructeur prive : personne ne peut creer un MT
    MT(const MT&) = delete;              // pas de copie
    MT& operator=(const MT&) = delete;   // pas d affectation

    static MT& getInstance();            // renvoie l instance unique

    std::mt19937 _generator;
};