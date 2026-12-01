#include "Matrix.hpp"
#include "fr.hpp"
#include <vector>
#include <iostream>

entier principale(vide)
{
    Vector<3> a((int[]) { 1, 2, 3 });
    Vector<3> b((int[]) { 0, 10, -100 });

    std::vector<Vector<3>> u({ a, b });
    std::vector<int>       coefs({ 10, -2 });

    std::cout << "a: " << a << std::endl;
    std::cout << "b: " << b << std::endl;

    // Vector<3> c = linear_combination(&a, (int[]) {3,4});
    Vector<3> c = linear_combination(u, coefs);
    std::cout << "c: " << c << std::endl;


    Vector<2, float> l1((float[]) { 2, 1 });
    Vector<2, float> l2((float[]) { 4, 2 });

    Vector<2, float> lp = lerp( l1, l2, 0.3 );
    std::cout << "lp: " << lp << std::endl;

}
