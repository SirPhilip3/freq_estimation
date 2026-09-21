#include <random>

class UniversalHash
{
private:
    std::uint64_t rand_a, rand_b, p, m;
public:
    UniversalHash(long long m);
    long long hash(long long x) const;

    void printState() const;
};

UniversalHash::UniversalHash(long long m): m(m) {
    p = 2305843009213693951LL; //? uguale ogni volta , dovrebbe essere > than the number of elements to be hashed, prime number
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1, p-1);
    rand_a = dis(gen);
    rand_b = dis(gen);

};

long long UniversalHash::hash(long long x) const {
    return ((rand_a * x + rand_b) % p) % m;
}

void UniversalHash::printState() const {
    printf("Universal Hash Function State: a = %lld, b = %lld, p = %lld, m = %lld\n", rand_a, rand_b, p, m);
}



