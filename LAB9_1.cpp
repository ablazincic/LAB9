#include <iostream>
#include <vector>

using namespace std;

/*
a) Napišite klasu Niz s jednom generičkim parametrom koja se može instancirati na sljedeći način:
   vector<int> v1 = {1, 2, 3};
   vector<int> v2 = {11, 0, 13};
   Niz<int> p1(v1);
   Niz<int> p2(v2);

b) Klasa Niz treba imati metodu "manje_od" s jednim parametrom tip const Niz& koja uspoređuje svoj niz
   s nizom u parametru i vraća 1 ako su svi elementi vektora ovog objekta manji od svakog elementa
   vektora parametra, inače vraća 0.

c) Upotrebom predložaka napišite nečlanski operator < tako da taj operator vraća rezultat metode "manje_od".

d) Upotrebom predložaka napišite operator >= koji vraća 1 samo ako operator < vraća 0 za zadane parametre.

e) Napišite klasu Niz2 koja radi kao klasa Niz, s tim da je operator < definiran kao članska funkcija.
*/


// a) i b)
template <typename T>
class Niz
{
public:
    vector<T> vNiz;

    Niz(vector<T> vNiz)
    {
        this->vNiz = vNiz;
    }

    int manje_od(const Niz& n) const
    {
        for (int i = 0; i < vNiz.size(); i++)
        {
            for (int j = 0; j < n.vNiz.size(); j++)
            {
                if (!(vNiz[i] < n.vNiz[j]))
                {
                    return 0;
                }
            }
        }

        return 1;
    }
};


// c) necl. operator <
template <typename T>
int operator<(const Niz<T>& n1, const Niz<T>& n2)
{
    return n1.manje_od(n2);
}


// d) operator >= preko operatora <
template <typename T>
int operator>=(const Niz<T>& n1, const Niz<T>& n2)
{
    if (n1 < n2)
    {
        return 0;
    }

    return 1;
}


// e) operator < kao clanska funkcija
template <typename T>
class Niz2
{
public:
    vector<T> vNiz;

    Niz2(vector<T> vNiz)
    {
        this->vNiz = vNiz;
    }

    int manje_od(const Niz2& n) const
    {
        for (int i = 0; i < vNiz.size(); i++)
        {
            for (int j = 0; j < n.vNiz.size(); j++)
            {
                if (!(vNiz[i] < n.vNiz[j]))
                {
                    return 0;
                }
            }
        }

        return 1;
    }

    int operator<(const Niz2& n) const
    {
        return manje_od(n);
    }
};


int main()
{
    vector<int> v1 = { 1, 2, 3 };
    vector<int> v2 = { 11, 0, 13 };
    vector<int> v3 = { 5, 6, 7 };

    Niz<int> p1(v1);
    Niz<int> p2(v2);
    Niz<int> p3(v3);

    cout << (p1 < p2) << endl;  // operator <    -> 0 (2 nije manje od 0)
    cout << (p1 < p3) << endl;  //               -> 1
    cout << (p1 >= p2) << "\n"; // operator >=   -> 1
    cout << (p1 >= p3) << "\n"; //               -> 0

    Niz2<int> n1(v1);
    Niz2<int> n2(v2);
    Niz2<int> n3(v3);

    cout << (n1 < n2) << "\n";  // clanski operator < -> 0
    cout << (n1 < n3) << "\n";  //                    -> 1

    return 0;
}
