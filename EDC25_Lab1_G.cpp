#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
#include <set>

//Proyecto realizado por Edwin Tuñón, Amilkar niño y Peter Herrera

using namespace std;

int main() {
    int tam;
    vector<char> vectorS(5, ' '); // máximo 5 vocales
    string palabra;
    int p = 0;

    cout << "Introduce el tamano del vector T: ";
    cin >> tam;

    vector<string> vectorT(tam);
    vector<string> vectorX(tam); // subconjunto 1
    vector<string> vectorC(tam); // subconjunto 2

    for (int i = 0; i < tam; ++i) {
        cout << "Introduce la palabra " << i + 1 << ": ";
        cin >> vectorT[i];
    }

    // -------------------------- PASO 1 --------------------------
    cout << "Indique la palabra para extraer las vocales: ";
    cin >> palabra;

    transform(palabra.begin(), palabra.end(), palabra.begin(), ::tolower);

    for (int i = 0; i < palabra.size(); i++) {
        char letra = palabra.at(i);
        if (letra == 'a' || letra == 'e' || letra == 'i' || letra == 'o' || letra == 'u') {
            bool repetida = false;
            for (int j = 0; j < vectorS.size(); j++) {
                if (vectorS[j] == letra) {
                    repetida = true;
                    break;
                }
            }
            if (!repetida && p < vectorS.size()) {
                vectorS[p] = letra;
                p++;
            }
        }
    }

    for (int i = 0; i < vectorT.size(); i++) {
        string pal = vectorT[i];
        int c = 0;
        for (int j = 0; j < pal.size(); j++) {
            char letra = tolower(pal.at(j));
            for (int k = 0; k < vectorS.size(); k++) {
                if (letra == vectorS[k]) {
                    c++;
                    break;
                }
            }
        }
        if (c == p) {
            vectorX[i] = pal;
        }
    }

    // -------------------------- PASO 2 --------------------------

    int x;
    cout << "Cuantas consonantes quieres ingresar?: ";
    cin >> x;
    vector<char> vectorM(x);
    for (int i = 0; i < x; ++i) {
        cout << "Introduce consonante #" << i + 1 << ": ";
        cin >> vectorM[i];
        vectorM[i] = tolower(vectorM[i]);
    }

	  for (int i = 0; i < vectorT.size(); ++i) {
        string pal = vectorT[i];
        for (int j = 0; j < vectorM.size(); j++) {
            char cons = vectorM[j];
            if (pal.find(cons) != string::npos || pal.find(toupper(cons)) != string::npos) {
                vectorC[i] = pal;
                break; 
            }
        }
    }

    // -------------------------- PASO 3 --------------------------

    set<string> conjuntoX;
    for (int i = 0; i < vectorX.size(); i++) {
        if (vectorX[i] != "") {
            conjuntoX.insert(vectorX[i]);
        }
    }

    set<string> conjuntoC;
    for (int i = 0; i < vectorC.size(); i++) {
        if (vectorC[i] != "") {
            conjuntoC.insert(vectorC[i]);
        }
    }

    // union
    set<string> unionSet = conjuntoX;
    for (set<string>::iterator it = conjuntoC.begin(); it != conjuntoC.end(); ++it) {
        unionSet.insert(*it);
    }

    // intersección
    set<string> interseccionSet;
    for (set<string>::iterator it = conjuntoX.begin(); it != conjuntoX.end(); ++it) {
        if (conjuntoC.find(*it) != conjuntoC.end()) {
            interseccionSet.insert(*it);
        }
    }

    // diferencia simetrica
    set<string> diferenciaSim;
    for (set<string>::iterator it = unionSet.begin(); it != unionSet.end(); ++it) {
        bool enX = conjuntoX.find(*it) != conjuntoX.end();
        bool enC = conjuntoC.find(*it) != conjuntoC.end();
        if (!(enX && enC)) {
            diferenciaSim.insert(*it);
        }
    }

    // Complementos respecto a T
    set<string> conjuntoT;
    for (int i = 0; i < vectorT.size(); i++) {
        conjuntoT.insert(vectorT[i]);
    }

    set<string> complementoX;
    for (set<string>::iterator it = conjuntoT.begin(); it != conjuntoT.end(); ++it) {
        if (conjuntoX.find(*it) == conjuntoX.end()) {
            complementoX.insert(*it);
        }
    }

    set<string> complementoC;
    for (set<string>::iterator it = conjuntoT.begin(); it != conjuntoT.end(); ++it) {
        if (conjuntoC.find(*it) == conjuntoC.end()) {
            complementoC.insert(*it);
        }
    }

    cout << "\nSubconjunto X (vocales): ";
    for (set<string>::iterator it = conjuntoX.begin(); it != conjuntoX.end(); ++it) cout << *it << " ";

    cout << "\nSubconjunto C (consonantes): ";
    for (set<string>::iterator it = conjuntoC.begin(); it != conjuntoC.end(); ++it) cout << *it << " ";

    cout << "\n\nUnion (X U C): ";
    for (set<string>::iterator it = unionSet.begin(); it != unionSet.end(); ++it) cout << *it << " ";

    cout << "\nInterseccion (X n C): ";
    for (set<string>::iterator it = interseccionSet.begin(); it != interseccionSet.end(); ++it) cout << *it << " ";

    cout << "\nDiferencia Simetrica (X / C): ";
    for (set<string>::iterator it = diferenciaSim.begin(); it != diferenciaSim.end(); ++it) cout << *it << " ";

    cout << "\nComplemento de X (T - X): ";
    for (set<string>::iterator it = complementoX.begin(); it != complementoX.end(); ++it) cout << *it << " ";

    cout << "\nComplemento de C (T - C): ";
    for (set<string>::iterator it = complementoC.begin(); it != complementoC.end(); ++it) cout << *it << " ";

    cout << endl;
    system("PAUSE");
    return 0;
}
