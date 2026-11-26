#include "MyArray.h"
#include <iostream>
#include <algorithm>
using namespace std;

MyArray::MyArray() : p(nullptr), N(0) {}
MyArray::MyArray(int n, int value) : p(nullptr), N(0) {
    if (n<0) { cout << "Error: negative size; use empty array\n"; return; }
    if (n>0) { p=new int[n]; N=n; fill(p,p+N,value); }
}
MyArray::MyArray(const MyArray& other)
    : p(other.N ? new int[other.N] : nullptr), N(other.N) {
    for (int i=0;i<N;++i) p[i]=other.p[i];
}
MyArray& MyArray::operator=(const MyArray& other) {
    if (this==&other) return *this;
    int* q=other.N ? new int[other.N] : nullptr;
    for (int i=0;i<other.N;++i) q[i]=other.p[i];
    delete[] p; p=q; N=other.N;
    return *this;
}
MyArray::~MyArray() { delete[] p; p=nullptr; N=0; }
int MyArray::size() const { return N; }
int MyArray::get(int index) const {
    if (index<0 || index>=N) {
        cout << "Error: index out of range; get returns 0\n"; return 0;
    }
    return p[index];
}
void MyArray::set(int index, int value) {
    if (index<0 || index>=N) {
        cout << "Error: index out of range; set ignored\n"; return;
    }
    p[index]=value;
}
void MyArray::display() const {
    cout << '{';
    for (int i=0;i<N;++i) { if (i) cout << ", "; cout << p[i]; }
    cout << '}';
}
MyArray MyArray::merge(const MyArray& other) const {
    MyArray result(N+other.N);
    for (int i=0;i<N;++i) result.p[i]=p[i];
    for (int i=0;i<other.N;++i) result.p[N+i]=other.p[i];
    return result;
}
MyArray MyArray::calculate(const MyArray& other, char op) const {
    int n=min(N,other.N);
    if (N!=other.N)
        cout << "Warning: different sizes (" << N << " vs "
             << other.N << "), use the shorter one\n";
    MyArray result(n);
    for (int i=0;i<n;++i) {
        int a=p[i], b=other.p[i];
        if (op=='+') result.p[i]=a+b;
        else if (op=='-') result.p[i]=a-b;
        else if (op=='*') result.p[i]=a*b;
        else if (b==0) {
            cout << "Warning: division by zero at index " << i
                 << "; result set to 0\n";
            result.p[i]=0;
        } else result.p[i]=a/b;
    }
    return result;
}
MyArray MyArray::add(const MyArray& o) const { return calculate(o,'+'); }
MyArray MyArray::subtract(const MyArray& o) const {
    return calculate(o,'-');
}
MyArray MyArray::multiply(const MyArray& o) const {
    return calculate(o,'*');
}
MyArray MyArray::divide(const MyArray& o) const {
    return calculate(o,'/');
}
