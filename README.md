# Sistem Kendali PID pada Papan Penyeimbang Bola

Tugas Besar mata kuliah **Sistem Kendali dan Mekanika**.

Alat ini mengatur kemiringan lintasan dengan motor servo agar bola tenis meja bergerak ke posisi target (setpoint) dan bertahan di sana. Posisi bola dibaca sensor ultrasonik, lalu dikoreksi dengan kendali PID.

## Tujuan

- Merancang dan membangun sistem penyeimbang bola dengan kendali PID.
- Mengatur posisi bola agar tetap berada di titik yang diinginkan.
- Menganalisis kemampuan sistem mengoreksi posisi bola secara otomatis.

## Komponen

| Komponen | Fungsi |
|---|---|
| Arduino Nano | Menjalankan algoritme PID |
| Sensor ultrasonik HC-SR04 | Membaca posisi bola |
| Motor servo (kelas SG90) | Memiringkan lintasan |
| Bola tenis meja (Ø 4 cm) | Objek yang dikendalikan |
| Lintasan 30 cm dan rangka | Jalur bola dan penyangga |

## Cara Kerja

```
Setpoint ──► (error) ──► PID ──► Servo ──► Lintasan + Bola ──┐
              ▲                                              │
              └──────────── Sensor ultrasonik ◄──────────────┘
```

- **Setpoint (SP):** posisi target bola.
- **Process variable (PV):** posisi bola yang terbaca sensor.
- **Error:** `e(t) = SP − PV`
- **Control variable (CV):** sudut/sinyal PWM untuk servo.

Persamaan pengendali:

```
u(t) = Kp·e(t) + Ki·∫e(τ)dτ + Kd·de(t)/dt
```

## Tuning Parameter

Tuning dilakukan secara manual (trial-and-error) sambil mengamati Serial Plotter:

1. Set `Ki = 0` dan `Kd = 0`, lalu naikkan `Kp` sampai respons cukup cepat.
2. Naikkan `Kd` untuk meredam osilasi dan overshoot.
3. Naikkan `Ki` sedikit demi sedikit untuk menghilangkan steady-state error.
4. Ulangi sampai rise time singkat, overshoot kecil, dan error minimal.

Metode Ziegler–Nichols dapat dipakai sebagai titik awal.

## Cara Menjalankan

1. Clone repositori ini.
2. Buka file program (`.ino`) di Arduino IDE.
3. Pilih board **Arduino Nano** dan port yang sesuai.
4. Upload program.
5. Buka **Serial Plotter** untuk melihat setpoint dan posisi bola.

## Pengembangan Lanjutan

- Menggunakan metode tuning adaptif atau auto-tuning.
- Menguji dengan jenis aktuator lain.

## Anggota Kelompok dan NIM

- Elsya Nur Aulya (`101032400001`)
- Tania Sani Priyono (`101032400201`)
- Muhammad Fakhril Miqdad Sajidin (`101032400112`)
- Hafizh Riziq Hirawan (`101032400166`)

## Referensi

1. K. Ogata, *Modern Control Engineering*, 5th ed. Prentice Hall, 2010.
2. N. S. Nise, *Control Systems Engineering*, 7th ed. Wiley, 2015.
3. K. J. Åström and T. Hägglund, *PID Controllers: Theory, Design, and Tuning*, 2nd ed. ISA, 1995.
4. J. G. Ziegler and N. B. Nichols, "Optimum settings for automatic controllers," *Trans. ASME*, vol. 64, pp. 759–768, 1942.
