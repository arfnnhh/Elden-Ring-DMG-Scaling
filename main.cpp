// =====================================================
//  Elden Ring Weapon Scaling 
//
//  Struktur data:
//    - Singly Linked List : daftar senjata          (LINIER)
//    - Multi Linked List  : senjata -> scaling      (NONLINIER)
//  Tipe data:
//    - Primitif     : int, char
//    - Non-primitif : struct, string
// =====================================================
#include "menu.h"

int main() {
    AppState app;
    initApp(app);
    seedData(app);

    int choice = -1;
    while (choice != 0) {
        printMenu();
        choice = readInt("Pilih: ");
        if (!cin) break;               

        switch (choice) {
            case 1:  handleAddWeapon(app);              break;
            case 2:  handleAddScaling(app);             break;
            case 3:  handleDeleteScaling(app);          break;
            case 4:  handleDeleteWeapon(app);           break;
            case 5:  displayAll(app.list);              break;
            case 6:  handleSetStat(app);                break;
            case 7:  showStats(app.stats);              break;
            case 8:  handleCalc(app);                   break;
            case 9:  handleCalcAll(app);                break;
            case 0:  cout << "Sampai jumpa.\n";         break;
            default: cout << "Pilihan tidak valid.\n";  break;
        }
    }

    closeApp(app);
    return 0;
}
