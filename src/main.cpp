#include "Matrix.hpp"
#include "fr.hpp"
#include <iostream>

// template Vector<3>;

entier principale(vide)
{
    Vector<3> a;
    Vector<3> b((int[]) { 1, 2, 3 });

    // affiche("len: %lu\n", len(a));

    std::cout << "a: " << a << std::endl;
    std::cout << "b: " << b << std::endl;

    Vector<3> c = add(a, b);
    std::cout << "c: " << c << std::endl;

    Vector<3> d((int[]) { 3, 2, 1 });
    Vector<3> e = sub(c, d);
    std::cout << "e: " << e << std::endl;

    // Vector<3> b;
    // Vector<4> c;
    // Vector<4> d;

    // Matrix<3, 4> g;
    // Matrix<4, 3> h;
}
