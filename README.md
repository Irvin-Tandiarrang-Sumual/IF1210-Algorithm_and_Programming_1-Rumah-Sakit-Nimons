# Rumah Sakit Nimons - Sistem Manajemen Rumah Sakit

Sistem manajemen rumah sakit yang komprehensif dengan fitur autentikasi, manajemen pasien, pengelolaan antrian, serta diagnosis dan pengobatan penyakit.

---

## 📋 Daftar Isi
- [Deskripsi](#deskripsi)
- [Struktur Folder](#-struktur-folder)
- [Spesifikasi Sistem](#-spesifikasi-sistem)
- [Fitur yang Diimplementasikan](#-fitur-yang-diimplementasikan)
- [Petunjuk Instalasi & Cara Menjalankan](#-petunjuk-instalasi--cara-menjalankan)
- [Kontributor](#-kontributor)
- [Teknologi & Bahasa Pemrograman](#-teknologi--bahasa-pemrograman)

---

## 📖 Deskripsi

Rumah Sakit Nimons adalah aplikasi sistem manajemen rumah sakit berbasis terminal yang dibangun menggunakan bahasa C. Sistem ini mengimplementasikan berbagai konsep dalam Algoritma dan Pemrograman, seperti:
- **Abstract Data Type (ADT)**: ADT Sederhana, List, Linked List, Set, Queue, Stack, Matrix, Map
- **Manajemen Data**: File I/O, Struktur Data Dinamis
- **Algorithm**: Input Validation, Searching, Sorting

---

## 📁 Struktur Folder

```
IF1210---Algorithm-and-Programming-1---Rumah-Sakit-Nimons/
│
├── src/
│   ├── c/                          # Implementasi source code
│   │   ├── ADT_linked_list_queue.c # Linked List & Queue
│   │   ├── ADT_list_dinamik.c      # Dynamic List
│   │   ├── ADT_map_dokter_queue.c  # Hash Map untuk Dokter & Queue
│   │   ├── ADT_map_penyakit_handler.c
│   │   ├── ADT_matrix_denah.c      # Matrix untuk Denah Rumah Sakit
│   │   ├── ADT_obat.c              # Manajemen Obat
│   │   ├── ADT_pengobatan.c        # Data Pengobatan
│   │   ├── ADT_penyakit.c          # Data Penyakit
│   │   ├── ADT_stack_perut.c       # Stack untuk Antrian
│   │   ├── ADT_string.c            # String Processing
│   │   ├── ADT_user_algorithm.c    # Algoritma User
│   │   ├── ADT_user.c              # Manajemen User
│   │   ├── ASCII_image.c           # Display ASCII Art
│   │   ├── MAIN_antrean.c          # Menu Antrian
│   │   ├── MAIN_auth.c             # Autentikasi Login/Register
│   │   ├── MAIN_denah.c            # Display Denah
│   │   ├── MAIN_end.c              # Menu Akhir
│   │   ├── MAIN_menu.c             # Menu Utama
│   │   ├── MAIN_minum.c            # Menu Minum Obat
│   │   ├── MAIN_pengobatan.c       # Menu Pengobatan
│   │   ├── MAIN_user.c             # Menu User Management
│   │   ├── UTIL_display.c          # Utility Display
│   │   ├── UTIL_file_handler.c     # File I/O Handler
│   │   ├── UTIL_validator.c        # Input Validation
│   │   └── main.c                  # Entry Point
│   │
│   ├── header/                     # Header Files (.h)
│   │   ├── ADT_*.h                 # ADT Headers
│   │   ├── MAIN_*.h                # Main Menu Headers
│   │   ├── UTIL_*.h                # Utility Headers
│   │   ├── struct.h                # Struktur Data Global
│   │   ├── boolean.h               # Boolean Type Definition
│   │   ├── rumah_sakit_nimons.h    # Main Header File
│   │   └── output/                 # Output files (generated)
│   │
│   ├── file/                       # Data Files
│   │   └── datafile/
│   │       ├── config.txt          # Konfigurasi Sistem
│   │       ├── user.csv            # Data User
│   │       ├── penyakit.csv        # Data Penyakit
│   │       ├── obat.csv            # Data Obat
│   │       └── obat_penyakit.csv   # Relasi Obat-Penyakit
│   │
│   └── main.c                      # Main Entry Point
│
├── build/                          # Build Directory (generated)
│   └── final_program               # Executable (setelah compile)
│
├── makefile                        # Build Configuration
├── README.md                       # Documentation (This File)
└── doc/
    └── IF1210_LaporanTB_*.pdf     # Project Report
```

---

## 📄 Spesifikasi Sistem

Spesifikasi lengkap sistem dapat dilihat di link berikut:

🔗 **[Spesifikasi Sistem Rumah Sakit Nimons](https://docs.google.com/document/d/1rBkHIlNWIrlvH-hodqMFcGcVvMPRYlddjCkFWQuAfuw/edit?pli=1&tab=t.0)**

---

## ✨ Fitur yang Diimplementasikan

| ID | Fitur | Status |
|:--:|:------|:------:|
| F00 | Rencana Implementasi | ✅ |
| F01 | Login | ✅ |
| F02 | Register Pasien | ✅ |
| F03 | Logout | ✅ |
| F04 | Lupa Password | ✅ |
| F05 | Menu & Help | ✅ |
| F06 | Denah Rumah Sakit | ✅ |
| F07 | Lihat User | ✅ |
| F08 | Cari User | ✅ |
| F09 | Lihat Antrian | ✅ |
| F10 | Tambah Dokter | ✅ |
| F11 | Diagnosis | ✅ |
| F12 | Ngobatin | ✅ |
| F13 | Aku boleh pulang ga dok? | ✅ |
| F14 | Dokter Check-Up | ✅ |
| F15 | Antrian Sayai | ✅ |
| F16 | Minum Obat | ✅ |
| F17 | Minum Penawar | ✅ |
| F18 | Exit | ✅ |
| D01 | Denah Rumah Sakit | ✅ |
| D02 | Lihat Antrian | ✅ |
| D03 | Load Data | ✅ |
| D04 | Save Data | ✅ |

**Status Implementasi: 100% Selesai** ✅

---

## 🚀 Petunjuk Instalasi & Cara Menjalankan

### Prerequisites
- **Compiler**: GCC (GNU C Compiler)
- **Build Tool**: Make
- **OS**: Linux/Unix/MacOS/Windows (with MinGW/WSL for Windows)

Untuk Windows, Anda bisa menggunakan:
- **MinGW**: https://www.mingw-w64.org/
- **WSL (Windows Subsystem for Linux)**: Recommended untuk pengalaman Linux di Windows

### Cara Menjalankan

#### 1. **Compile menggunakan Make**

Buka terminal/command prompt di folder project root, kemudian jalankan:

```bash
make clean
make
```

**Penjelasan:**
- `make clean` → Menghapus build sebelumnya
- `make` → Mengcompile semua file C menjadi executable

#### 2. **Menjalankan Program**

Setelah compile berhasil, jalankan program dengan:

**Linux/MacOS:**
```bash
./build/final_program
```

**Windows (Command Prompt):**
```bash
.\build\final_program
```

**Windows (PowerShell):**
```powershell
./build/final_program
```

#### 3. **Membersihkan Build (Opsional)**

Untuk menghapus file hasil compile:

```bash
make clean
```

### Struktur Makefile

File `makefile` menggunakan:
- **Target Compile**: Mencari semua file `.c` di `src/` dan subdirektorinya
- **Header Path**: Include directories dari `src/header`
- **Output**: `build/final_program` (executable)
- **Dependency Tracking**: Automatic dengan `.d` files

---

## 👥 Kontributor

Proyek ini adalah hasil karya tim untuk tugas besar mata kuliah **IF1210 - Algoritma dan Pemrograman 1** di **Institut Teknologi Bandung (ITB)**.

**Anggota Tim:**
| NIM | Nama |
|:--:|:------|
| 13524030 | Irvin Tandiarrang Sumual |
| 13524076 | Fayyaz Akmal Lauda |
| 13524084 | Dzaki Ahmad Al Hussainy |
| 13524090 | Nashiruddin Akram |
| 13524094 | Ishaq Irfan Farizal |
| 13524120 | Jonathan Alveraldo Bangun |

---

## 💻 Teknologi & Bahasa Pemrograman

### Bahasa & Tools
- **Bahasa**: C (C11 Standard)
- **Compiler**: GCC
- **Build System**: GNU Make
- **Version Control**: Git
- **Data Format**: CSV (Comma-Separated Values), TXT (Plain Text)

---
