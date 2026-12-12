//  weapon.h
//  Singly Linked List (daftar senjata)   -> LINIER
//  Multi Linked List  (senjata -> scaling) -> NONLINIER
//
//  Tipe primitif     : int, char
//  Tipe non-primitif : struct, string
//  Status fungsi: 1 = berhasil, 0 = gagal
#ifndef WEAPON_H
#define WEAPON_H

#include "util.h"

// ---------- LIST ANAK: scaling milik satu senjata ----------
struct Scaling {
    string   stat;     // "Str", "Dex", "Int", "Fai", "Arc"
    char     grade;    // 'S','A','B','C','D','E'
    Scaling* next;
};

// ---------- LIST INDUK: daftar senjata ----------
struct Weapon {
    string   name;
    int      baseDamage;
    Scaling* scalingHead;   // penghubung ke list anak (inilah "multi")
    Weapon*  next;
};

struct WeaponList {
    Weapon* head;
};

inline void initList(WeaponList& L) {
    L.head = nullptr;
}

inline Weapon* findWeapon(const WeaponList& L, const string& name) {
    Weapon* cur = L.head;
    while (cur != nullptr) {
        if (sameText(cur->name, name)) return cur;
        cur = cur->next;
    }
    return nullptr;
}


inline int insertWeapon(WeaponList& L, const string& name, int baseDamage) {
    if (findWeapon(L, name) != nullptr) return 0;

    Weapon* w = new Weapon;
    w->name = name;
    w->baseDamage = baseDamage;
    w->scalingHead = nullptr;
    w->next = nullptr;

    if (L.head == nullptr) {
        L.head = w;
    } else {
        Weapon* cur = L.head;
        while (cur->next != nullptr) cur = cur->next;
        cur->next = w;
    }
    return 1;
}

// Tambah scaling ke senjata. Jika stat sudah ada, grade diperbarui.
// 0 jika senjata tidak ditemukan.
inline int addScaling(WeaponList& L, const string& weaponName,
                      const string& stat, char grade) {
    Weapon* w = findWeapon(L, weaponName);
    if (w == nullptr) return 0;

    Scaling* cur = w->scalingHead;
    Scaling* last = nullptr;
    while (cur != nullptr) {
        if (cur->stat == stat) {        // stat sudah ada -> update
            cur->grade = grade;
            return 1;
        }
        last = cur;
        cur = cur->next;
    }

    Scaling* s = new Scaling;
    s->stat = stat;
    s->grade = grade;
    s->next = nullptr;
    if (last == nullptr) w->scalingHead = s;
    else last->next = s;
    return 1;
}

// Hapus satu scaling. 0 jika senjata/stat tidak ditemukan.
inline int deleteScaling(WeaponList& L, const string& weaponName,
                         const string& stat) {
    Weapon* w = findWeapon(L, weaponName);
    if (w == nullptr) return 0;

    Scaling* cur = w->scalingHead;
    Scaling* prev = nullptr;
    while (cur != nullptr && cur->stat != stat) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == nullptr) return 0;

    if (prev != nullptr) prev->next = cur->next;
    else w->scalingHead = cur->next;
    delete cur;
    return 1;
}

// Hapus senjata beserta SEMUA scaling-nya (anak dulu, baru induk).
inline int deleteWeapon(WeaponList& L, const string& name) {
    Weapon* cur = L.head;
    Weapon* prev = nullptr;
    while (cur != nullptr && !sameText(cur->name, name)) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == nullptr) return 0;

    // 1) hapus semua node anak
    Scaling* s = cur->scalingHead;
    while (s != nullptr) {
        Scaling* d = s;
        s = s->next;
        delete d;
    }
    // 2) lepas node induk dari list
    if (prev != nullptr) prev->next = cur->next;
    else L.head = cur->next;
    delete cur;
    return 1;
}

// Tampilkan semua senjata beserta scaling-nya
inline void displayAll(const WeaponList& L) {
    if (L.head == nullptr) {
        cout << "(daftar senjata kosong)\n";
        return;
    }
    Weapon* w = L.head;
    int no = 1;
    while (w != nullptr) {
        cout << no++ << ". " << w->name << " | Base: " << w->baseDamage << "\n";
        cout << "   Scaling: ";
        Scaling* s = w->scalingHead;
        if (s == nullptr) cout << "-";
        while (s != nullptr) {
            cout << s->stat << " " << s->grade;
            if (s->next != nullptr) cout << ", ";
            s = s->next;
        }
        cout << "\n";
        w = w->next;
    }
}

// Bebaskan seluruh memori
inline void clearAll(WeaponList& L) {
    while (L.head != nullptr) deleteWeapon(L, L.head->name);
}

#endif
