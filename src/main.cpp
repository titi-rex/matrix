#include "Matrix.hpp"
#include "fr.hpp"
#include <iostream>
#include <vector>

void test_cosinus(void)
{
    printf("\nTest Cosinus:\n");
    auto test2 = [](float x1, float x2, float y1, float y2)
    {
        auto u = Vector<2, float>((float[]) { x1, x2 });
        auto v = Vector<2, float>((float[]) { y1, y2 });
        printf("%f\n", angle_cos(u, v));
    };

    test2(1, 0, 0, 1);     // 0.0
    test2(-1, 1, 1, -1);   // -1.0
    test2(2, 1, 4, 2);     // 1.0

    auto u = Vector<3, float>((float[]) { 1., 2., 3. });
    auto v = Vector<3, float>((float[]) { 4., 5., 6. });
    printf("%f\n", angle_cos(u, v));
    // 0.974631846
}

void test_norm(void)
{
    printf("\nTest Norm:\n");
    Vector<3> n1((int[]) { 0, 0, 0 });
    printf("%f, %f, %f\n", norm_1(n1), norm(n1), norm_inf(n1));   // 0.0, 0.0, 0.0
    Vector<3> n2((int[]) { 1, 2, 3 });
    printf("%f, %f, %f\n", norm_1(n2), norm(n2), norm_inf(n2));   // 6.0, 3.74165738, 3.0
    Vector<2> n3((int[]) { -1, -2 });
    printf("%f, %f, %f\n", norm_1(n3), norm(n3), norm_inf(n3));   // 3.0, 2.236067977, 2.0
}

int main(void)
{
    test_norm();
    test_cosinus();
}

void vrac(void)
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

    Vector<2, float> lp = lerp(l1, l2, 0.3);
    std::cout << "lp: " << lp << std::endl;

    Vector<2> d1((int[]) { -1, 6 });
    Vector<2> d2((int[]) { 3, 2 });

    auto dt = dot(d1, d2);
    std::cout << "dot: " << dt << std::endl;
}
