// =====================================================
//  menu.h - antarmuka console
// =====================================================
#ifndef MENU_H
#define MENU_H

#include "damage.h"

struct AppState {
    WeaponList list;
    CharStats  stats;
};

inline void initApp(AppState& a) {
    initList(a.list);
    resetStats(a.stats, 10);
}

inline void closeApp(AppState& a) {
    clearAll(a.list);
}

// Data contoh (angka hanya untuk demo)
inline void seedData(AppState& a) {
    insertWeapon(a.list, "Uchigatana", 115);
    insertWeapon(a.list, "Moonveil", 120);
    insertWeapon(a.list, "Rivers of Blood", 105);
    insertWeapon(a.list, "Claymore", 130);

    addScaling(a.list, "Uchigatana", "Str", 'D');
    addScaling(a.list, "Uchigatana", "Dex", 'C');
    addScaling(a.list, "Moonveil", "Str", 'E');
    addScaling(a.list, "Moonveil", "Int", 'B');
    addScaling(a.list, "Rivers of Blood", "Dex", 'D');
    addScaling(a.list, "Rivers of Blood", "Arc", 'C');
    addScaling(a.list, "Claymore", "Str", 'D');
    addScaling(a.list, "Claymore", "Dex", 'D');
}

inline void printMenu() {
    cout << "\n===== ELDEN RING WEAPON SCALING =====\n"
         << "1. Tambah senjata\n"
         << "2. Tambah / ubah scaling senjata\n"
         << "3. Hapus scaling senjata\n"
         << "4. Hapus senjata\n"
         << "5. Lihat semua senjata\n"
         << "6. Ubah stat karakter\n"
         << "7. Lihat stat karakter\n"
         << "8. Hitung damage satu senjata\n"
         << "9. Hitung damage semua senjata\n"
         << "0. Keluar\n";
}

inline void handleAddWeapon(AppState& a) {
    string name = readLine("Nama senjata: ");
    if (name.empty()) { cout << "Nama tidak boleh kosong.\n"; return; }
    int base = readInt("Base damage (1-9999): ");
    if (base < 1 || base > 9999) { cout << "Base damage tidak valid.\n"; return; }

    if (insertWeapon(a.list, name, base)) cout << "Senjata ditambahkan.\n";
    else cout << "Senjata dengan nama itu sudah ada.\n";
}

inline void handleAddScaling(AppState& a) {
    string name = readLine("Nama senjata: ");
    string stat = normalizeStat(readLine("Stat (Str/Dex/Int/Fai/Arc): "));
    if (stat.empty()) { cout << "Stat tidak valid.\n"; return; }
    char grade = normalizeGrade(readLine("Grade (S/A/B/C/D/E): "));
    if (grade == '\0') { cout << "Grade tidak valid.\n"; return; }

    if (addScaling(a.list, name, stat, grade)) cout << "Scaling disimpan.\n";
    else cout << "Senjata tidak ditemukan.\n";
}

inline void handleDeleteScaling(AppState& a) {
    string name = readLine("Nama senjata: ");
    string stat = normalizeStat(readLine("Stat yang dihapus: "));
    if (stat.empty()) { cout << "Stat tidak valid.\n"; return; }
    if (deleteScaling(a.list, name, stat)) cout << "Scaling dihapus.\n";
    else cout << "Senjata atau stat tidak ditemukan.\n";
}

inline void handleDeleteWeapon(AppState& a) {
    string name = readLine("Nama senjata: ");
    if (deleteWeapon(a.list, name)) cout << "Senjata dihapus.\n";
    else cout << "Senjata tidak ditemukan.\n";
}

inline void handleSetStat(AppState& a) {
    string stat = normalizeStat(readLine("Stat (Str/Dex/Int/Fai/Arc): "));
    if (stat.empty()) { cout << "Stat tidak valid.\n"; return; }
    int v = readInt("Nilai baru (1-99): ");
    if (v < 1 || v > 99) { cout << "Nilai harus 1-99.\n"; return; }
    setStatValue(a.stats, stat, v);
    cout << "Stat diubah.\n";
}

inline void handleCalc(AppState& a) {
    string name = readLine("Nama senjata: ");
    Weapon* w = findWeapon(a.list, name);
    if (w == nullptr) { cout << "Senjata tidak ditemukan.\n"; return; }
    cout << "Stat: ";
    showStats(a.stats);
    showDamage(w, a.stats);
}

inline void handleCalcAll(AppState& a) {
    if (a.list.head == nullptr) { cout << "(daftar senjata kosong)\n"; return; }
    cout << "Stat: ";
    showStats(a.stats);
    Weapon* w = a.list.head;
    while (w != nullptr) {
        cout << "  " << w->name << ": " << calcDamage(w, a.stats) << "\n";
        w = w->next;
    }
}

#endif
