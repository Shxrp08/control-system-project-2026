# Sistem Kendali PID pada Papan Penyeimbang Bola (2D / Jungkat-Jungkit)

Repositori proyek tugas besar mata kuliah **Sistem Kendali dan Mekanika** (CLO 3) untuk merancang, mengimplementasikan, dan mengevaluasi sistem penyeimbang bola berbasis *feedback loop* pada lintasan jungkat-jungkit (1-DOF *seesaw*), bukan bidang datar terbuka.

## Anggota Kelompok
- Elsya Nur Aulya (`101032400001`)
- Tania Sani Priyono (`101032400201`)
- Muhammad Fakhril Miqdad Sajidin (`101032400112`)
- Hafizh Riziq Hirawan (`101032400166`)

## Gambaran Sistem & Arsitektur
- **Mikrokontroler:** Arduino Nano[cite: 1]
- **Sensor Jarak:** HC-SR04 (`TRIG` di `D2`, `ECHO` di `D3`)[cite: 1]
- **Aktuator:** Motor servo (`D9`, rentang pulsa `600–2400 µs`, sudut kerja `30°–180°` dengan EMA filter `ALPHA = 0.35`)[cite: 1]
- **Setpoint Acuan:** `20.0 cm` dari sensor (batas aman minimum `3.0 cm`)[cite: 1]
- **Strategi Kendali:** Loop tertutup (*closed-loop*) dengan pendekatan PID (*trial-and-error* / pembanding Ziegler–Nichols). *Catatan: kode firmware saat ini masih menggunakan pemetaan proporsional terfilter EMA (`targetDeg` + `filteredServoDeg`) sehingga komponen I dan D penuh perlu ditambahkan agar selaras dengan bab PID di laporan.*

## Rumus Dasar PID
$$u(t) = K_p e(t) + K_i \int_0^t e(\tau)\,d\tau + K_d \frac{de(t)}{dt}$$
