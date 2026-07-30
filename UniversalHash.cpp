#include <random>

class UniversalHash
{
private:
    int rand_a, rand_b, p, m;
public:
    UniversalHash(int m);
    int hash(int x) const;
};

UniversalHash::UniversalHash(int m): m(m) {
    std::random_device rd;
    std::mt19937 gen(rd());
    printf("m = %d\n", m);
    std::uniform_int_distribution<> dis(1, m-1);
    rand_a = dis(gen);
    rand_b = dis(gen);
    p = 2147483647; //? uguale ogni volta , dovrebbe essere > than the number of elements to be hashed, prime number
};

int UniversalHash::hash(int x) const {
    return ((rand_a * x + rand_b) % p) % m;
}



