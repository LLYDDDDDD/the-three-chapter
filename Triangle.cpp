#include <iostream>
#include <iomanip>
#include <cmath>
#include <algorithm>
#include <cassert>
using namespace std;

class Triangle {
    double a, b, c;
    static bool positive(double x) { return isfinite(x) && x > 0; }
public:
    Triangle(double a=1, double b=1, double c=1)
        : a(1), b(1), c(1) { Init(a,b,c); }
    void Init(double a, double b, double c) {
        if (!positive(a) || !positive(b) || !positive(c)) {
            cout << "Error: sides must be positive; unchanged\n";
            return;
        }
        this->a=a; this->b=b; this->c=c;
    }
    double getSideA() const { return a; }
    double getSideB() const { return b; }
    double getSideC() const { return c; }
    void setSideA(double v) {
        if (positive(v)) a=v; else cout << "Error: side A rejected\n";
    }
    void setSideB(double v) {
        if (positive(v)) b=v; else cout << "Error: side B rejected\n";
    }
    void setSideC(double v) {
        if (positive(v)) c=v; else cout << "Error: side C rejected\n";
    }
    bool isTriangle() const {
        return positive(a) && positive(b) && positive(c)
            && a+b>c && a+c>b && b+c>a;
    }
    double perimeter() const { return a+b+c; }
    double area() const {
        if (!isTriangle()) {
            cout << "Error: cannot form a triangle\n"; return 0;
        }
        double p=perimeter()/2;
        return sqrt(max(0.0,p*(p-a)*(p-b)*(p-c)));
    }
    int typeTriangle() const {
        if (!isTriangle()) return 0;
        double s[]={a,b,c}; sort(s,s+3);
        double delta=s[0]*s[0]+s[1]*s[1]-s[2]*s[2];
        double scale=max(s[0]*s[0]+s[1]*s[1],s[2]*s[2]);
        if (fabs(delta)<=1e-6*scale) return 1;
        return delta>0 ? 2 : 3;
    }
    void display() const {
        cout << fixed << setprecision(2)
             << "Sides: " << a << ' ' << b << ' ' << c << '\n';
        if (!isTriangle()) {
            cout << "Error: cannot form a triangle\n"; return;
        }
        const char* names[]={"invalid","right","acute","obtuse"};
        cout << "Perimeter: " << perimeter() << "  Area: " << area()
             << "  Type: " << names[typeTriangle()] << '\n';
    }
};

int main() {
    Triangle r(3,4,5), a(3,3,3), o(2,3,4), bad(1,2,5);
    r.display(); a.display(); o.display(); bad.display();
    assert(fabs(r.area()-6)<1e-9 && r.perimeter()==12);
    assert(r.typeTriangle()==1 && a.typeTriangle()==2);
    assert(o.typeTriangle()==3 && bad.typeTriangle()==0);
    assert(bad.area()==0 && !Triangle(1,2,3).isTriangle());
    r.setSideA(-1); assert(r.getSideA()==3);
    r.setSideB(4); r.setSideC(5);
    r.Init(0,4,5); assert(r.getSideA()==3);
    assert(Triangle().typeTriangle()==2);
    assert(Triangle(0.003,0.004,0.005).typeTriangle()==1);
    cout << "Triangle type and invalid input checks: PASS\n";
}
