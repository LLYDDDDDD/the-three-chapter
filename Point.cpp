#include <iostream>
#include <iomanip>
#include <cmath>
#include <algorithm>
#include <cassert>
using namespace std;

class Point {
    double x, y, z;
public:
    Point(double x=0, double y=0, double z=0) : x(x), y(y), z(z) {}
    void Init(double x, double y, double z) {
        this->x=x; this->y=y; this->z=z;
    }
    double getX() const { return x; }
    double getY() const { return y; }
    double getZ() const { return z; }
    void setX(double x) { this->x=x; }
    void setY(double y) { this->y=y; }
    void setZ(double z) { this->z=z; }
    void display() const {
        cout << fixed << setprecision(2)
             << '(' << x << ", " << y << ", " << z << ')';
    }
    double distanceTo(const Point& other) const {
        double dx=this->x-other.x, dy=this->y-other.y;
        double dz=this->z-other.z;
        return sqrt(dx*dx+dy*dy+dz*dz);
    }
    friend double euclideanDistance(const Point&, const Point&);
    friend double manhattanDistance(const Point&, const Point&);
    friend double chebyshevDistance(const Point&, const Point&);
    friend Point midpoint(const Point&, const Point&);
};
double euclideanDistance(const Point& a, const Point& b) {
    double dx=a.x-b.x, dy=a.y-b.y, dz=a.z-b.z;
    return sqrt(dx*dx+dy*dy+dz*dz);
}
double manhattanDistance(const Point& a, const Point& b) {
    return fabs(a.x-b.x)+fabs(a.y-b.y)+fabs(a.z-b.z);
}
double chebyshevDistance(const Point& a, const Point& b) {
    return max({fabs(a.x-b.x),fabs(a.y-b.y),fabs(a.z-b.z)});
}
Point midpoint(const Point& a, const Point& b) {
    return Point((a.x+b.x)/2,(a.y+b.y)/2,(a.z+b.z)/2);
}
int main() {
    Point a, b(3,4,12);
    cout << "A = "; a.display(); cout << "\nB = "; b.display();
    cout << "\nEuclidean distance: " << euclideanDistance(a,b)
         << "\nManhattan distance: " << manhattanDistance(a,b)
         << "\nChebyshev distance: " << chebyshevDistance(a,b)
         << "\nMidpoint: "; midpoint(a,b).display();
    cout << "\nMember distanceTo: " << a.distanceTo(b) << '\n';
    assert(euclideanDistance(a,b)==13 && a.distanceTo(b)==13);
    assert(manhattanDistance(a,b)==19 && chebyshevDistance(a,b)==12);
    Point m=midpoint(a,b); assert(m.getX()==1.5 && m.getZ()==6);
    Point c(-1,-2,-3), d(1,2,3);
    assert(fabs(euclideanDistance(c,d)-sqrt(56.0))<1e-9);
    assert(manhattanDistance(c,d)==12 && chebyshevDistance(c,d)==6);
    assert(midpoint(c,d).getY()==0 && euclideanDistance(c,c)==0);
    c.Init(1,2,3); c.setX(4); c.setY(5); c.setZ(6);
    assert(c.getX()==4 && c.getY()==5 && c.getZ()==6);
    cout << "Point friend, member and boundary checks: PASS\n";
}
