#ifndef HELPERS_H
#define HELPERS_H

#include "struct.h"

// Loader from a file
void load_user();
void load_penyakit();
void load_obat();
void load_obat_penyakit();
void load_config();

void binarysearch_pasien();
void mergesort_pasien();
void to_lower();

// Registrasi
boolean validasi_syntax_password(String password); // syntax
boolean validasi_syntax_username(String username); // syntax
void create_pasien(pasien pasien, String username, String password);

// Lupa password
String run_length_encoding(String username);
void own_fscanf();
void own_strtok();
void own_sscanf();

void saving_to_csv(manager manager, dokter arr_dokter[], pasien arr_pasien[]);

#endif
