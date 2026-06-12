#include <iostream>
#include <limits>
#include "Bst.h"
#include "clearScreen.h"

using namespace std;

void pause() {
    cout << "\nPremi INVIO per continuare...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

int main() {
    Bst bst;
    int choice, val, n;

    while (true) {
        clearScreen();

        cout << "=== BST MENU ===\n"
             << "1. Inserisci\n"
             << "2. Cerca\n"
             << "3. Cancella\n"
             << "4. Inorder\n"
             << "5. Preorder\n"
             << "6. Postorder\n"
             << "7. Altezza\n"
             << "0. Esci\n"
             << "> ";

        cin >> choice;
        clearScreen();

        switch (choice) {

            case 1:
                cout << "Quanti valori? ";
                cin >> n;

                for (int i = 0; i < n; i++) {
                    cout << "Valore: ";
                    cin >> val;
                    bst.insert(val);
                }

                pause();
                break;

            case 2:
                cout << "Valore: ";
                cin >> val;

                cout << (bst.find(val) ? "TROVATO\n" : "NON TROVATO\n");

                pause();
                break;

            case 3:
                cout << "Valore: ";
                cin >> val;

                cout << (bst.erase(val) ? "CANCELLATO\n" : "NON TROVATO\n");

                pause();
                break;

            case 4:
                bst.inorder();
                pause();
                break;

            case 5:
                bst.preorder();
                pause();
                break;

            case 6:
                bst.postorder();
                pause();
                break;

            case 7:
                cout << "Altezza: " << bst.height() << "\n";
                pause();
                break;

            case 0:
                return 0;
        }
    }
}