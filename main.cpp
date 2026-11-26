#include "MyArray.h"
#include <iostream>
#include <cassert>
using namespace std;
void show(const char* label, const MyArray& a) {
    cout << label; a.display(); cout << '\n';
}
int main() {
    MyArray A(3), B(3);
    int av[]={6,8,9}, bv[]={3,2,4};
    for (int i=0;i<3;++i) { A.set(i,av[i]); B.set(i,bv[i]); }
    show("A = ",A); show("B = ",B);
    show("A merge B = ",A.merge(B));
    show("A + B = ",A.add(B)); show("A - B = ",A.subtract(B));
    show("A * B = ",A.multiply(B)); show("A / B = ",A.divide(B));
    MyArray C=A; C.set(0,99);
    show("Copy C after C[0]=99: ",C); show("Original A: ",A);
    assert(A.get(0)==6 && C.get(0)==99);
    MyArray D(2); D.set(0,4); D.set(1,5);
    MyArray E(3); E.set(0,1); E.set(1,2); E.set(2,3);
    MyArray sum=E.add(D); show("{1,2,3} + {4,5} = ",sum);
    assert(sum.size()==2 && sum.get(0)==5 && sum.get(1)==7);
    B.set(1,0); MyArray q=A.divide(B); show("A / {3,0,4} = ",q);
    assert(q.get(0)==2 && q.get(1)==0 && q.get(2)==2);
    A.set(-1,7); A.set(3,7); assert(A.get(0)==6 && A.get(3)==0);
    MyArray empty; show("Empty = ",empty);
    assert(empty.size()==0 && empty.merge(A).size()==3);
    MyArray F; F=A; F.set(1,77); assert(A.get(1)==8);
    F=F; assert(F.get(1)==77);
    MyArray negative(-1); assert(negative.size()==0);
    assert(A.add(B).get(0)==9 && A.subtract(B).get(0)==3);
    assert(A.multiply(B).get(2)==36 && A.merge(B).get(3)==3);
    cout << "MyArray copy, bounds and operation checks: PASS\n";
}
