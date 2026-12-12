// =====================================================
//  damage.h - perhitungan scaling damage (hanya int dan char)
//  (koefisien adalah aproksimasi, bukan data resmi game)
//
//  bonus = base x gradeCoef(persen) x statCurve(permil) / 100000
//  total = base + jumlah semua bonus
// =====================================================
#ifndef DAMAGE_H
#define DAMAGE_H

#include "weapon.h"

struct CharStats {
    int str, dex, intl, fai, arc;
};

inline void resetStats(CharStats& c, int value) {
    c.str = c.dex = c.intl = c.fai = c.arc = value;
}

inline int getStatValue(const CharStats& c, const string& stat) {
    if (stat == "Str") return c.str;
    if (stat == "Dex") return c.dex;
    if (stat == "Int") return c.intl;
    if (stat == "Fai") return c.fai;
    if (stat == "Arc") return c.arc;
    return 0;
}

inline int setStatValue(CharStats& c, const string& stat, int value) {
    if (stat == "Str") c.str = value;
    else if (stat == "Dex") c.dex = value;
    else if (stat == "Int") c.intl = value;
    else if (stat == "Fai") c.fai = value;
    else if (stat == "Arc") c.arc = value;
    else return 0;
    return 1;
}

inline void showStats(const CharStats& c) {
    cout << "Str " << c.str << " | Dex " << c.dex << " | Int " << c.intl
         << " | Fai " << c.fai << " | Arc " << c.arc << "\n";
}

// Grade -> koefisien dalam PERSEN (140 berarti 1.40)
inline int gradeCoef(char grade) {
    switch (grade) {
        case 'S': return 140;
        case 'A': return 110;
        case 'B': return 80;
        case 'C': return 55;
        case 'D': return 35;
        case 'E': return 15;
        default:  return 0;
    }
}

// Kurva stat dengan soft cap, hasil dalam PERMIL (0 - 1000)
inline int statCurve(int value) {
    if (value <= 0)  return 0;
    if (value > 99)  value = 99;
    if (value <= 20) return 25 * value;                         // 0 - 500
    if (value <= 60) return 500 + 10 * (value - 20);            // 500 - 900
    return 900 + 100 * (value - 60) / 39;                       // 900 - 1000
}

// Bonus damage dari satu scaling
inline int calcBonus(int base, char grade, int statValue) {
    return base * gradeCoef(grade) * statCurve(statValue) / 100000;
}

// Total damage: telusuri list anak (Scaling) milik senjata
inline int calcDamage(const Weapon* w, const CharStats& c) {
    int total = w->baseDamage;
    const Scaling* s = w->scalingHead;
    while (s != nullptr) {
        total += calcBonus(w->baseDamage, s->grade, getStatValue(c, s->stat));
        s = s->next;
    }
    return total;
}

inline void showDamage(const Weapon* w, const CharStats& c) {
    cout << w->name << " (Base " << w->baseDamage << ")\n";
    const Scaling* s = w->scalingHead;
    while (s != nullptr) {
        int value = getStatValue(c, s->stat);
        cout << "  " << s->stat << " " << value << " (" << s->grade << ")"
             << " -> +" << calcBonus(w->baseDamage, s->grade, value) << "\n";
        s = s->next;
    }
    cout << "  TOTAL: " << calcDamage(w, c) << "\n";
}

#endif
