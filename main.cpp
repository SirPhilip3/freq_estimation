#include <iostream>
#include "MisraGries.hpp"
#include "CountMin.hpp"
#include "CountSketch.hpp"

int main() {
    // MisraGries mg(0.4);
    // printf("k = %d\n", mg.getK());
    // printf("Inserting elements: 1, 2, 3, 1, 2, 3\n");
    // mg.insert(17);
    // mg.insert(5);
    // mg.insert(17);
    // mg.insert(81);
    // mg.insert(5);
    // mg.insert(17);
    // printf("Estimate for 17: %d\n", mg.estimate(17));
    // printf("Estimate for 5: %d\n", mg.estimate(5));
    // printf("Estimate for 81: %d\n", mg.estimate(81));
    // printf("Estimate for 42: %d\n", mg.estimate(42));
    // return 0;

    CountMin cm(0.01, 0.01);
    printf("t = %d, s = %d\n", cm.getT(), cm.getS());
    cm.printTable();
    printf("Inserting elements: 17, 5, 17, 81, 5, 17\n");
    cm.insert(17);
    cm.insert(5);
    cm.insert(17);
    cm.insert(81);
    cm.insert(5);
    cm.insert(17);
    cm.printTable();
    printf("Estimate for 17: %d\n", cm.estimate(17));
    printf("Estimate for 5: %d\n", cm.estimate(5));
    printf("Estimate for 81: %d\n", cm.estimate(81));
    printf("Estimate for 42: %d\n", cm.estimate(42));
    
    printf("\n\n");
    
    CountSketch cs;
    printf("Inserting elements: 17, 5, 17, 81, 5, 17\n");
    cs.insert(17);
    cs.insert(5);
    cs.insert(17); 
    cs.insert(81);
    cs.insert(5);
    cs.insert(17);
    printf("Estimate for 17: %d\n", cs.estimate(17));
    printf("Estimate for 5: %d\n", cs.estimate(5));
    printf("Estimate for 81: %d\n", cs.estimate(81));
    printf("Estimate for 42: %d\n", cs.estimate(42));

    
    return 0;
}