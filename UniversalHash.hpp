#ifndef UNIVERSALHASH_HPP
#define UNIVERSALHASH_HPP

class UniversalHash
{
private:
    long long rand_a, rand_b, p, m;
public:
    UniversalHash(long long m);
    long long hash(long long x) const;

    void printState() const;
};

#endif // !UNIVERSALHASH_HPP