#ifndef KWISEINDEPENDENTHASH_CPP
#define KWISEINDEPENDENTHASH_CPP

#include <vector>

class KWiseIndependentHashFamily
{
private:
    std::vector<long> polynomialCoefficients;
    int k; // Degree of the polynomial
public:
    KWiseIndependentHashFamily(int k);

    int hash(int x) const;
};

#endif // !KWISEINDEPENDENTHASH_CPP
