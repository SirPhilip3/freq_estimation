#ifndef UNIVERSALHASH_HPP
#define UNIVERSALHASH_HPP

class UniversalHash
{
private:
    int rand_a, rand_b, p, m;
public:
    UniversalHash(int m);
    int hash(int x) const;

    void printState() const;
};

#endif // !UNIVERSALHASH_HPP